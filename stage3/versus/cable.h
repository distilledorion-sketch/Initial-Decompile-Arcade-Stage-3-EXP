// The cable between two cabinets: messages, damaged messages, the greeting when both are switched on, and noticing that the other one is gone.
#pragma once
#include "session.h"
#include "link.h"

namespace idas3 {

// ---- One message ------------------------------------------------------------------------------------------------------------------------
enum CableMessageType : std::uint32_t {kPlayMessage=0x10000,kGreeting=0x20000,kGreetingSeen=0x20001,kGreetingAnswered=0x20002,kReadyToPlay=0x20003};
struct CableMessage {                   // 3,232 bytes, of which 768 are used
    std::uint32_t type,role;            // role: 1 = master, the cabinet with number 0; 2 = slave
    std::int32_t number;
    std::uint32_t bytes,checksum;
    union{
        struct{MessageHeader header;CabinetState state;} play;
        std::uint8_t data[3212];
    };
};
static_assert(sizeof(CableMessage)==3232);
struct CableStatistics {std::uint32_t damaged,old,unknown_8,good;};             // good: since the last damaged one
std::uint32_t checksum_of(const std::uint8_t* data,int bytes,std::uint32_t start);          // 0C15FBA0
void seal(CableMessage& m,std::uint32_t role);                                  // 0C15FBE0: number it and add the checksum
// A damaged message is thrown away and the game goes on with the last good one. 0C15FCC0
bool receive(CableMessage& kept,CableStatistics& s,const CableMessage& arrived);

// ---- Greeting -------------------------------------------------------------------------------------------------------------------------
// Before the first ordinary message the master and the slaves agree in four steps that everybody hears everybody.
struct Greeting {
    bool master;
    int cabinets,own;
    int stage=0;
    CableMessageType say=kPlayMessage;                      // the type to send from now on
    bool step(const std::uint32_t* heard);                  // part of 0C15F5C0; the type of the last message from each cabinet. True when done
};

// ---- Commands -------------------------------------------------------------------------------------------------------------------------
// Everything in CabinetState is a state and may be missed. A command is an event: it stays in the header, with a new number, until the next.
constexpr std::uint32_t command_word(int number,int code,std::uint32_t cabinets){return static_cast<std::uint32_t>(number&255)|static_cast<std::uint32_t>(code)<<8|cabinets<<16;}
struct CommandReceiver {
    virtual void command(int from,int code,std::uint32_t argument)=0;
protected:
    ~CommandReceiver()=default;
};
void take_commands(std::uint32_t (&last_number)[4],const MessageHeader* const* received,int cabinets,int own,CommandReceiver& receiver);     // part of 0C161FC0

// ---- Same rules on both sides ------------------------------------------------------------------------------------------------------------
struct TestMenu {std::uint32_t word_8,word_12;std::uint8_t changed;};           // two words of the test menu's settings
std::uint32_t share_settings(std::uint32_t old,const TestMenu& menu);           // part of 0C04EAC0
void take_settings(TestMenu& menu,std::uint32_t shared);                        // part of 0C04EC00
constexpr std::uint32_t kFirstStep=step_name("FSTS");
enum class FirstMeeting {PleaseWait,NetworkError,Play};
FirstMeeting first_meeting(TestMenu& menu,CabinetState& mine,const CabinetState& other,const CabinetState& masters,bool master);       // part of 0C04EC00

struct Silence {std::int32_t last_frame,updates;};
bool other_cabinet_lost(Silence& s,const CabinetState& other);                  // part of 0C056D80: no new message for 30 seconds: start the network again
}   // namespace idas3
