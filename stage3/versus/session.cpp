#include "session.h"

namespace idas3 {
namespace {constexpr int kCandidateUpdates=12,kReadyUpdates=60,kClosingUpdates=12;}

// ---- Who takes part ------------------------------------------------------------------------------------------------------------------

bool Session::is_member(int cabinet)const{
    const std::uint32_t list=host==own?members:host<0?0:received[host]->members();                  // guests rely on the host's list
    return list>>cabinet&1;
}
void Session::add(int cabinet){if(!is_member(cabinet)){members|=1u<<cabinet;++member_count;}}
void Session::join(int wanted,int from){kind=wanted;host=from;members=0;member_count=0;add(own);}
void Session::leave(){join(kNoSession,-1);guest_state=GuestState::None;}

// ---- Host ------------------------------------------------------------------------------------------------------------------------------

void Session::enter(HostState next){
    host_state=next;
    if(next==HostState::Candidate)countdown=kCandidateUpdates;
    if(next==HostState::Ready)countdown=kReadyUpdates;
}

bool Session::open(int wanted){
    bool possible=host_state==HostState::None;
    if(possible){
        start_timer=countdown=-1;
        for(int i=0;i<cabinets;++i){
            if(i==own)continue;
            const HostState other=received[i]->host_state();
            if(received[i]->kind()==wanted&&(other==HostState::Candidate||other==HostState::Inviting)){possible=false;break;}
        }
        if(possible)enter(HostState::Candidate);
    }
    join(wanted,-1);
    if(possible){host=own;members=0;}                       // the count of one stays
    return possible;
}

void Session::admit(){
    for(int i=0;i<cabinets;++i)
        if(!is_member(i)&&received[i]->kind()==kind&&received[i]->guest_state()==GuestState::Joining&&received[i]->host()==own)add(i);
}

void Session::update_host(){
    if(countdown>0)--countdown;
    if(start_timer>0)--start_timer;
    switch(host_state){
    case HostState::Candidate:                              // the cabinet with the lowest number wins
        for(int i=0;i<cabinets;++i){
            if(i==own||received[i]->kind()!=kind)continue;
            const HostState other=received[i]->host_state();
            if(other==HostState::Inviting||(other==HostState::Candidate&&i<own)){
                enter(HostState::None);
                host=i;
                player.hosting(false);
            }
            break;                                          // only the first one with the same kind is looked at
        }
        if(countdown==0){player.hosting(true);enter(HostState::Inviting);}
        break;
    case HostState::Inviting:
        admit();
        break;
    case HostState::Ready:
        if(countdown==0)enter(HostState::Running);
        break;
    case HostState::Closing:
        if(countdown==0)enter(HostState::None);
        break;
    default:break;
    }
}

bool Session::stop_inviting(){
    if(host_state!=HostState::Inviting)return false;
    admit();
    enter(HostState::Ready);
    return true;
}

bool Session::close(){
    if(host_state==HostState::None)return false;
    host_state=HostState::Closing;countdown=kClosingUpdates;
    return true;
}

int unanswered(const Session& s){
    int count=0;
    for(int i=0;i<s.cabinets;++i){
        if(s.is_member(i))continue;
        const MessageHeader& m=*s.received[i];
        if(m.kind()==kNoSession||(m.kind()==s.kind&&m.guest_state()<=GuestState::Asked))++count;
    }
    return count;
}

// ---- Guest -----------------------------------------------------------------------------------------------------------------------------
// The host is a guest of its own session too: it receives its own invitation and joins like everybody else.

void Session::update_guest(){
    switch(guest_state){
    case GuestState::None:
        for(int i=0;i<cabinets;++i){
            const MessageHeader& m=*received[i];
            if(m.host_state()!=HostState::Inviting)continue;
            const int wanted=m.kind();
            if(i==own||wanted==kind){guest_state=GuestState::Joining;join(wanted,i);}
            else if(player.interested(wanted)){guest_state=GuestState::Asked;join(wanted,i);return;}
        }
        break;
    case GuestState::Asked:                                 // the invitation has been withdrawn
        if(received[host]->host_state()!=HostState::Inviting){leave();player.closed();}
        break;
    case GuestState::Joining:
        if(received[host]->host_state()>HostState::Inviting){
            const bool accepted=is_member(own);
            if(accepted){player.joined(true);guest_state=GuestState::Joined;}
            else{leave();player.joined(false);}
        }
        break;
    case GuestState::Joined:
        if(received[host]->host_state()==HostState::None){leave();player.closed();}
        break;
    }
}

bool Session::answer(bool yes){
    if(guest_state!=GuestState::Asked)return false;
    guest_state=yes?GuestState::Joining:GuestState::None;
    return true;
}

int Session::start_timer_left()const{return host<0?start_timer:received[host]->start_timer;}

void Session::update(){
    update_host();
    update_guest();
    outgoing->status=static_cast<std::uint32_t>(host_state)<<28|static_cast<std::uint32_t>(guest_state)<<24|static_cast<std::uint32_t>(kind&15)<<20|
        static_cast<std::uint32_t>(host&15)<<16|(members&0xffff);
    outgoing->countdown=countdown;
    outgoing->start_timer=start_timer;
}
}   // namespace idas3
