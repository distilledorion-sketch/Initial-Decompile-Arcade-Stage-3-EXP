#include "cabinet.h"
#include <algorithm>

namespace idas3 {

// ---- Memory -------------------------------------------------------------------------------------------------------------------------------

namespace {
constexpr std::uint32_t kHead=32;
constexpr std::uint32_t kLarge=0x100000;                    // 1 MB

void take_from_list(std::uint32_t piece,HeapMemory& m){     // 0C0204A0
    HeapPiece& p=m.at(piece);
    m.at(p.free_before).free_after=p.free_after;
    m.at(p.free_after).free_before=p.free_before;
}
}   // namespace

void begin_heap(Heap& h,std::uint32_t from,std::uint32_t bytes,HeapMemory& m){
    h.first=(from+31)&~31u;
    h.room=static_cast<std::int32_t>((bytes&~31u)-2*kHead);
    h.last=h.first+static_cast<std::uint32_t>(h.room)+kHead;
    const std::uint32_t piece=h.first+kHead;
    HeapPiece &first=m.at(h.first),&last=m.at(h.last),&all=m.at(piece);
    const auto set=[](HeapPiece& p,std::int32_t size,std::uint32_t before,std::uint32_t after){p.bytes=size;p.free_before=p.before=before;p.free_after=p.after=after;};
    set(first,-32,0,piece);
    set(last,-32,piece,0);
    set(all,h.room-32,h.first,h.last);
    m.clear(piece+kHead,static_cast<std::uint32_t>(all.bytes));                 // 32 bytes in front of the last piece belong to nobody
}

// The first free piece that is large enough. Less than a megabyte is cut from its end and larger ones from its beginning, so that big things like models and
// small ones do not get mixed up. The memory is always cleared.
std::uint32_t allocate(Heap& h,std::uint32_t bytes,HeapMemory& m){
    const std::uint32_t wanted=(bytes+kHead+31)&~31u;
    std::uint32_t piece=h.first?m.at(h.first).free_after:0;
    while(piece&&piece!=h.last&&m.at(piece).bytes<static_cast<std::int32_t>(wanted))piece=m.at(piece).free_after;
    if(!piece||piece==h.last)return 0;
    std::uint32_t size=wanted;
    const std::int32_t have=m.at(piece).bytes;
    if(have<=static_cast<std::int32_t>(wanted+kHead)){size=static_cast<std::uint32_t>(have);take_from_list(piece,m);}
    else if(bytes>=kLarge){
        const std::uint32_t rest=piece+size;
        HeapPiece &p=m.at(piece),&r=m.at(rest);
        r.bytes=have-static_cast<std::int32_t>(size);
        r.free_before=p.free_before;r.free_after=p.free_after;
        r.before=piece;r.after=p.after;
        p.after=rest;m.at(r.after).before=rest;
        m.at(p.free_before).free_after=rest;m.at(p.free_after).free_before=rest;
    }else{
        const std::uint32_t rest=piece;
        HeapPiece& r=m.at(rest);
        r.bytes=have-static_cast<std::int32_t>(size);
        piece+=static_cast<std::uint32_t>(r.bytes);
        HeapPiece& p=m.at(piece);
        p.after=r.after;p.before=rest;
        m.at(p.after).before=piece;r.after=piece;
    }
    HeapPiece& p=m.at(piece);
    p.bytes=-static_cast<std::int32_t>(size);p.free_before=p.free_after=0;
    m.clear(piece+kHead,size-kHead);
    return piece+kHead;
}

// A piece grows together with free neighbours and goes to the front of the list. Releasing it a second time does nothing.
void release(Heap& h,std::uint32_t address,HeapMemory& m){
    if(!address)return;
    std::uint32_t piece=address-kHead;
    HeapPiece& p=m.at(piece);
    if(p.bytes>0)return;
    p.bytes=-p.bytes;
    if(HeapPiece& b=m.at(p.before);b.bytes>0){
        const std::uint32_t before=p.before;
        take_from_list(before,m);
        b.bytes+=p.bytes;b.after=p.after;m.at(p.after).before=before;
        p.before=p.after=0;
        piece=before;
    }
    HeapPiece& now=m.at(piece);
    if(HeapPiece& a=m.at(now.after);a.bytes>0){
        take_from_list(now.after,m);
        now.bytes+=a.bytes;now.after=a.after;m.at(a.after).before=piece;
        a.before=a.after=0;
    }
    HeapPiece& first=m.at(h.first);
    now.free_before=h.first;now.free_after=first.free_after;
    first.free_after=piece;m.at(now.free_after).free_before=piece;
}

std::uint32_t free_bytes(const Heap& h,HeapMemory& m){
    std::uint32_t sum=0;
    for(std::uint32_t piece=m.at(h.first).free_after;piece&&m.at(piece).bytes>0;piece=m.at(piece).free_after)sum+=static_cast<std::uint32_t>(m.at(piece).bytes);
    return sum;
}

// ---- Routines called by the timer -----------------------------------------------------------------------------------------------------------

bool add_routine(TimerList& t,std::uint32_t routine,std::uint32_t argument){
    if(static_cast<std::uint32_t>(t.count)>7||std::count(t.routines,t.routines+8,routine))return false;
    const auto slot=std::find(t.routines,t.routines+8,0u)-t.routines;
    if(slot<8){t.routines[slot]=routine;t.arguments[slot]=argument;++t.count;}
    return true;
}

bool remove_routine(TimerList& t,std::uint32_t routine){    // also true if there is no such routine, unless the list is empty
    if(!t.count)return false;
    const auto slot=std::find(t.routines,t.routines+8,routine)-t.routines;
    if(slot<8){t.routines[slot]=0;--t.count;}
    return true;
}

// Every three milliseconds. The timer is started again only after everything is done, so the rounds never overlap, but their distance is a little longer.
void timer_round(TimerList& t,TimerHelp& help){
    int left=t.count;
    for(int i=0;i<8&&left;++i)if(t.routines[i]){help.call(t.routines[i],t.arguments[i]);--left;}
    help.start(t.timer_ticks);
    ++t.rounds;
}

// ---- The motor of the wheel ------------------------------------------------------------------------------------------------------------------

// Four bytes: command, two values, and the exclusive or of the three. Only the command has the top bit, so the motor always finds the beginning.
void send_to_motor(MotorLine& l,int command,int first,int second){
    const auto put=[&](int byte){l.bytes[l.next]=static_cast<std::uint8_t>(byte);l.next=(l.next+1)%64;++l.waiting;};           // a full queue is not noticed
    command&=127;first&=127;second&=127;
    put(command|128);put(first);put(second);put(command^first^second);
}

int wheel_position(const std::uint8_t (&reply)[3]){return (reply[1]&127)<<7|(reply[2]&127);}
int steer_target(std::uint16_t wheel,int middle){return std::clamp((wheel>>8)+128-middle,80,176);}

// ---- Buttons -------------------------------------------------------------------------------------------------------------------------------

void collect_presses(PressedSince& kept,const PressedNow& now){
    for(int i=0;i<16;++i)kept.all[i]|=now.all.bytes[i];
    for(int b=0;b<16;++b)for(int i=0;i<16;++i)kept.board[b][i]|=now.board[b].bytes[i];
    kept.system|=now.system;
}

bool buttons_lost(std::int32_t& updates,const std::int32_t (&silent)[8]){
    constexpr int kFiveSeconds=300,kOneSecond=60;           // five seconds to start; then no part of the board may be silent for more than one
    return ++updates>kFiveSeconds&&std::any_of(silent,silent+8,[](std::int32_t updates_silent){return updates_silent>kOneSecond;});
}
}   // namespace idas3
