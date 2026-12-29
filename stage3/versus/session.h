// How linked cabinets agree on one host and on who takes part. The library calls this a session; its class names are ambssHostCandidate,
// ambssGuestJoin and so on. It could handle more than two cabinets.
//
// A cabinet that wants to start a session becomes a candidate. If no better candidate shows up for 12 updates, it invites the others. Those
// who answer are entered in a list, and when the host closes the list, 60 updates later the session begins.
#pragma once
#include <cstdint>

namespace idas3 {

enum class HostState : std::int32_t {None=0,Candidate=1,Inviting=2,Ready=3,Running=4,Closing=5};
enum class GuestState : std::int32_t {None=0,Asked=1,Joining=2,Joined=3};       // Asked: waiting for the player's decision
enum SessionKind : std::int32_t {kNoSession=0,kAdvertiseSession=1,kGameSession=2};

struct MessageHeader {                  // 24 bytes, in front of the CabinetState
    std::uint32_t number;               // counts messages
    std::uint32_t status;               // host state, guest state, kind, host's number (15 = none), 4 bits each from the top; then 8 unknown_ bits and the members
    std::int32_t countdown,start_timer; // 8
    std::uint32_t command,argument;     // 16   a one-off command, repeated until the next one: number, code, and a bit per cabinet it is meant for
    HostState host_state()const{return static_cast<HostState>(status>>28);}
    GuestState guest_state()const{return static_cast<GuestState>((status>>24)&15);}
    int kind()const{return static_cast<int>((status>>20)&15);}
    int host()const{const int h=static_cast<int>((status>>16)&15);return h==15?-1:h;}
    std::uint32_t members()const{return status&255;}
};
static_assert(sizeof(MessageHeader)==24);

struct SessionPlayer {                  // the game on top of the session
    virtual void hosting(bool accepted)=0;          // false: another cabinet was first
    virtual bool interested(int kind)=0;            // an invitation has arrived
    virtual void joined(bool accepted)=0;
    virtual void closed()=0;
protected:
    ~SessionPlayer()=default;
};

struct Session {
    int cabinets,own;                   // how many are linked, and the number of this one
    const MessageHeader* received[8];   // the last message from every cabinet, including this one
    MessageHeader* outgoing;
    SessionPlayer& player;

    HostState host_state=HostState::None;
    GuestState guest_state=GuestState::None;
    int kind=kNoSession;
    int host=-1;
    std::uint32_t members=0;            // kept by the host, a bit per cabinet
    int member_count=0;
    int countdown=-1,start_timer=-1;    // start_timer: until the host stops waiting for others

    bool open(int wanted);              // 0C163A00, 0C162620. Not while a guest: the original stops for good if its host is unknown then
    bool stop_inviting();               // 0C162B80
    bool close();                       // 0C162380
    bool answer(bool yes);              // 0C163400, after `interested`
    void update();                      // 0C1638A0, once per update
    bool is_member(int cabinet)const;   // 0C163E00
    int start_timer_left()const;        // 0C163B40: the host's
private:
    void enter(HostState next);
    void join(int wanted,int from);
    void leave();
    void add(int cabinet);
    void admit();
    void update_host();
    void update_guest();
};
int unanswered(const Session& s);       // 0C1629E0: cabinets that are linked but not in the session
}   // namespace idas3
