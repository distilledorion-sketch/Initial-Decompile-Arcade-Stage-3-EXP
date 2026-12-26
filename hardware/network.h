// The board that links the cabinets, below the messages (versus/cable.h) and the sessions (versus/session.h).
//
// The board has a small processor and 64 KB of memory of its own. The game puts its message into that memory and copies the messages of the others out of
// it, once per update. The board passes them on around the ring of cabinets by itself. The original's names for this layer begin with "ambnw".
#pragma once
#include <cstdint>

namespace idas3 {

// ---- Finding each other -------------------------------------------------------------------------------------------------------------------
// What is written into the board's memory. The same offsets as the board uses.
enum BoardMemory : std::uint32_t {
    kBoardStatus=0,kOwnMessage=0x100,   // then the messages of all cabinets, each `stride` bytes further, see place_of()
    kBoardRole=0x200,kBoardStride=0x204,kBoardProgram=0x208,kBoardVersion=0x20c,kBoardIdentity=0xf000
};
struct FirstWords {std::uint32_t program,version;};        // of a message while the cabinets find each other
struct LinkBoard {
    virtual bool present()=0;           // 0C1E9440  writes a number, reads it back, and loads the board's program from the game's own memory
    virtual void hold(bool stopped)=0;  // 0C1E8A60
    virtual void set_role(int role)=0;  // 0C1E8BC0  0 master, 1 slave
    virtual void set_stride(int bytes)=0;                   // 0C1E8AE0
    virtual void set_identity(std::uint32_t program,std::uint32_t version)=0;   // 0C1E8B40
    virtual std::uint32_t status()=0;   // 0C1E8A40  bit 15: error. else own number in bits 0 to 4, how many cabinets in bits 8 to 12. 0x7fff: not yet
    virtual void read_acknowledge()=0;  // 0C1E8A20  (?) read and thrown away
    virtual void read_identity(std::uint8_t (&words)[16])=0;                    // 0C1E89A0 at kBoardIdentity
    virtual void exchange()=0;          // 0C1E9280  see exchange_messages()
    virtual FirstWords& message(int place)=0;               // 0C1E8FC0  0: the one to send
protected:
    ~LinkBoard()=default;
};
enum class LinkPhase : std::int32_t {Finished=0,Starting=1,Counting=2,Comparing=3};
struct LinkState {                      // 0CB0B2F0
    LinkPhase phase;
    std::int32_t updates;
    std::uint32_t program,version;      // what this cabinet says about itself, in the first two words of its message
};
struct Ring {std::int32_t stride,cabinets,own;};            // 0C379CA0
struct RingIdentity {std::int32_t unknown_0;std::uint32_t unknown_4;};          // 0C379CAC, from the board. Nothing in the game reads it: one place in the whole program holds this address, in the library (0C1E8F18)
void begin_link(LinkState& l,Ring& ring,LinkBoard& board,int role,int bytes,std::uint32_t program,std::uint32_t version);        // 0C1E8CA0
std::uint32_t update_link(LinkState& l,Ring& ring,RingIdentity& identity,LinkBoard& board);         // 0C1E8D20  returns the status; it is over when the phase is Finished
enum LinkError : std::uint32_t {kLinkFailed=0x8000,kOtherProgram=0x2000,kOtherVersion=0x1000};                // and a bit per place from bit 0
bool link_accepted(std::uint32_t status);                   // part of 0C15F760

constexpr int kMessageBytes=3232;
constexpr std::uint32_t kProgram=0x4242502d;                // "BBP-"
constexpr std::uint32_t version_word(int region){return static_cast<std::uint32_t>(region)<<24|0x00050806;}                       // (?) 5.8.6

// ---- Once per update ----------------------------------------------------------------------------------------------------------------------
int place_of(const Ring& ring,int cabinet);                 // 0C1E9360, 0C1E8F80  where the message of a cabinet is, from 1. Place 0 is the one to send
struct BoardCopy {
    virtual void send(std::uint32_t to,int halfwords)=0;    // 0C1E8880  the own message
    virtual void receive(std::uint32_t from,int place,int halfwords)=0;         // 0C1E8940  the other messages, all at once
    virtual std::uint16_t receive_counter()=0;              // 0C1E8940, 0C1E9020  the board's status. A number in it changes with every round of the ring
protected:
    ~BoardCopy()=default;
};
struct RoundCounter {std::int32_t same;std::uint32_t last;};                    // 0CB0B2E0
bool exchange_messages(RoundCounter& r,const Ring& ring,bool enabled,BoardCopy& copy);                        // 0C1E9280  true: the ring stands still

enum class SeatRole : std::int32_t {Alone=0,Master=1,Slave=2,Listener=3};       // 0C31FF1C, SEAT NUMBER in the test menu. The menu offers 0 to 2 only
struct LinkPoll {
    virtual void seal()=0;              // 0C15FBE0, versus/cable.h
    virtual bool stands_still()=0;      // 0C1E9280
    virtual void empty_outgoing()=0;    // 0C15FC40
    virtual void accept()=0;            // 0C15FCC0, versus/cable.h
protected:
    ~LinkPoll()=default;
};
constexpr std::uint32_t kNothingYet=0x80000000;             // in the place of a message's type
bool poll_link(bool linked,SeatRole role,const std::uint32_t* types,int cabinets,LinkPoll& poll);             // 0C15FDC0  false: something is wrong
}   // namespace idas3
