#include "cable.h"
#include <algorithm>

namespace idas3 {

// ---- One message ------------------------------------------------------------------------------------------------------------------------

std::uint32_t checksum_of(const std::uint8_t* data,int bytes,std::uint32_t start){
    std::uint32_t pairs=0,singles=0;
    for(;bytes>1;bytes-=2,data+=2){pairs+=data[0]|data[1]<<8;singles+=data[0]+data[1];}
    return (pairs<<16|(singles&0xffff))+start;
}

namespace {
std::uint32_t message_checksum(const CableMessage& m){
    return checksum_of(m.data,static_cast<int>(m.bytes),m.type+m.role+static_cast<std::uint32_t>(m.number)+m.bytes);
}
}   // namespace

void seal(CableMessage& m,std::uint32_t role){
    m.role=role;
    ++m.number;
    if(m.bytes)m.checksum=message_checksum(m);
}

bool receive(CableMessage& kept,CableStatistics& s,const CableMessage& arrived){
    if(arrived.number-kept.number<=0){++s.old;return false;}
    if(arrived.type!=kPlayMessage||arrived.bytes==0)return false;
    if(message_checksum(arrived)!=arrived.checksum){++s.damaged;s.good=0;return false;}
    kept=arrived;
    ++s.good;
    return true;
}

// ---- Greeting -------------------------------------------------------------------------------------------------------------------------

bool Greeting::step(const std::uint32_t* heard){
    const auto others=[&](std::uint32_t type){for(int i=0;i<cabinets;++i)if(i!=own&&heard[i]!=type)return false;return true;};
    switch(stage){
    case 0:
        stage=1;say=kGreeting;
        return false;
    case 1:                                                 // the master waits until he hears everybody, himself included
        if(master){if(others(kGreeting)&&heard[own]==kGreeting){stage=2;say=kGreetingSeen;}}
        else if(heard[0]==kGreetingSeen){stage=2;say=kGreetingAnswered;}
        return false;
    case 2:
        if(master){if(others(kGreetingAnswered)){stage=3;say=kReadyToPlay;}}
        else if(heard[0]==kReadyToPlay){stage=3;say=kPlayMessage;}
        return false;
    default:
        if(!master)return true;
        if(!others(kPlayMessage))return false;
        say=kPlayMessage;
        return true;
    }
}

// ---- Commands -------------------------------------------------------------------------------------------------------------------------

void take_commands(std::uint32_t (&last_number)[4],const MessageHeader* const* received,int cabinets,int own,CommandReceiver& receiver){
    for(int i=0;i<cabinets;++i){
        const std::uint32_t command=received[i]->command,number=command&255;
        if(number==last_number[i])continue;
        if(command>>16&1u<<own)receiver.command(i,static_cast<int>((command>>8)&255),received[i]->argument);
        last_number[i]=number;
    }
}

// ---- Same rules on both sides ------------------------------------------------------------------------------------------------------------

namespace {
struct Setting {bool in_word_12;int bit,shared_bit;std::uint32_t mask;};
constexpr Setting kShared[6]={
    {false,0,0,15},                     // difficulty: the time limits
    {true,5,4,1},                       // whether one may continue
    {true,6,5,3},                       // who may be challenged. 0: the player says. 1: always (both questions answer themselves in 3 seconds, VIEW cannot close). 2: never in a game; a new game waits for a second player first (0C050B60, 0C0683C0)
    {true,8,7,15},                      // how often a champion may win: kStreakLimits
    {true,12,11,3},                     // carried across like the others; no routine of the game was found that reads these two bits
    {true,14,13,3},                     // the clock option: 1 or 2 stop the time limit
};
}   // namespace

std::uint32_t share_settings(std::uint32_t old,const TestMenu& menu){
    for(const Setting& s:kShared)old=(old&~(s.mask<<s.shared_bit))|(((s.in_word_12?menu.word_12:menu.word_8)>>s.bit)&s.mask)<<s.shared_bit;
    return old;
}
void take_settings(TestMenu& menu,std::uint32_t shared){
    for(const Setting& s:kShared){
        std::uint32_t& word=s.in_word_12?menu.word_12:menu.word_8;
        word=(word&~(s.mask<<s.bit))|((shared>>s.shared_bit)&s.mask)<<s.bit;
    }
    menu.changed=1;
}

FirstMeeting first_meeting(TestMenu& menu,CabinetState& mine,const CabinetState& other,const CabinetState& masters,bool master){
    mine.step=kFirstStep;
    if(other.step!=kFirstStep)return FirstMeeting::PleaseWait;
    if(other.region!=mine.region)return FirstMeeting::NetworkError;           // for good: only switching off helps
    if(!master)take_settings(menu,masters.settings);
    return FirstMeeting::Play;
}

bool other_cabinet_lost(Silence& s,const CabinetState& other){
    if(other.frames!=s.last_frame){s.last_frame=other.frames;s.updates=0;return false;}
    return ++s.updates>=1800;
}
}   // namespace idas3
