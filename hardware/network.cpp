#include "network.h"

namespace idas3 {

void begin_link(LinkState& l,Ring& ring,LinkBoard& board,int role,int bytes,std::uint32_t program,std::uint32_t version){
    l.phase=LinkPhase::Starting;
    board.hold(true);
    board.set_role(role);
    board.set_stride(bytes);ring.stride=(bytes+31)&0xffe0;
    l.program=program;l.version=version;
    board.set_identity(program,version);
    l.updates=0;
}

// Let the board start, ask it how many cabinets it sees and which one this is, and then exchange nothing but a program number and a version with
// all of them for two seconds. The screen shows CHECKING NETWORK NOW meanwhile. If it fails the game tries again, for ever.
std::uint32_t update_link(LinkState& l,Ring& ring,RingIdentity& identity,LinkBoard& board){
    constexpr int kStartUpdates=3,kTwoSeconds=119;
    if(l.phase==LinkPhase::Finished)l.phase=LinkPhase::Counting;
    if(l.phase==LinkPhase::Starting){
        if(l.updates==1)board.hold(false);
        if(l.updates<=kStartUpdates){++l.updates;return 0;}
        const std::uint32_t status=board.status();
        if(status!=0x7fff)l.phase=status&kLinkFailed?LinkPhase::Finished:LinkPhase::Counting;
        l.updates=0;
        return status;
    }
    std::uint32_t status=board.status();
    board.read_acknowledge();
    if(status&kLinkFailed)l.phase=LinkPhase::Finished;
    else if(status&&l.phase==LinkPhase::Counting){
        std::uint8_t words[16];
        board.read_identity(words);
        ring.own=static_cast<int>(status&31);ring.cabinets=static_cast<int>(status>>8&31);
        identity.unknown_0=words[1];
        identity.unknown_4=words[4]|words[5]<<8|words[6]<<16|static_cast<std::uint32_t>(words[7])<<24;
        l.updates=0;l.phase=LinkPhase::Comparing;
    }else if(status&&l.phase==LinkPhase::Comparing){
        status=board.status();
        board.read_acknowledge();
        board.message(0)={l.program,l.version};
        board.exchange();
        if(l.updates<=kTwoSeconds){++l.updates;return status;}
        status=0;
        for(int place=1;place<ring.cabinets;++place){
            const FirstWords& other=board.message(place);
            if(other.program!=l.program)status|=kLinkFailed|kOtherProgram|1u<<place;
            if(other.version!=l.version)status|=kLinkFailed|kOtherVersion|1u<<place;
        }
        l.phase=LinkPhase::Finished;
    }
    return status;
}

// A cabinet with another version is accepted after all, and so is one with another program if its version differs as well. The country, which is part of the
// version, is compared once more when the first real messages arrive (first_meeting() in versus/cable.cpp). Perhaps that is why (?).
bool link_accepted(std::uint32_t status){return (status&kOtherVersion)||!(status&kLinkFailed);}

int place_of(const Ring& ring,int cabinet){             // in a ring of three, cabinet 1 finds cabinet 0 in place 1, cabinet 2 in place 2 and its own message in place 3
    return cabinet==ring.own?ring.cabinets:static_cast<int>(static_cast<std::uint32_t>(ring.own-cabinet+ring.cabinets)%static_cast<std::uint32_t>(ring.cabinets));
}

bool exchange_messages(RoundCounter& r,const Ring& ring,bool enabled,BoardCopy& copy){
    constexpr std::uint32_t kOwn=0x100;
    constexpr int kPatience=32;                             // about half a second
    if(!enabled)return false;
    const int halfwords=static_cast<int>(static_cast<std::uint32_t>(ring.stride)>>1);
    copy.send(kOwn,halfwords);
    copy.receive(static_cast<std::uint32_t>(ring.stride)+kOwn,1,halfwords*ring.cabinets);
    const std::uint16_t counter=copy.receive_counter();
    if(counter==r.last)return ++r.same>kPatience;
    r.last=counter;r.same=0;
    return false;
}

// The message is emptied after sending, so that only what is written before the next update goes out. If this returns false the messages of the
// last update stay in use, and the screen may say so.
bool poll_link(bool linked,SeatRole role,const std::uint32_t* types,int cabinets,LinkPoll& poll){
    if(!linked)return true;
    const bool speaks=role!=SeatRole::Listener;
    if(speaks)poll.seal();
    if(poll.stands_still())return false;
    for(int i=0;i<cabinets;++i)if(types[i]==kNothingYet)return false;
    if(speaks)poll.empty_outgoing();
    poll.accept();
    return true;
}
}   // namespace idas3
