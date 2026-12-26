// How the lists of parts lie in memory. What they do is in turns.h; this is for reading memory, a debugger's window.
//
// Every list in the program is built the same way: two ends that are always there, and the members between them, each with the addresses of its neighbours. An empty list is
// its two ends holding each other. "Is there a next one?" is asked as "is the next one the far end?".
#pragma once
#include "address.h"

namespace idas3 {

struct Member {                         // LN2Cell, 16 bytes at the start of everything that can be in a list
    Address<Member> previous,next;      //  0
    std::uint32_t mark;                 //  8  'CELL', or 'SEQN' for a part
    std::uint32_t methods;              // 12
};
struct ListInMemory {                   // LN2List, 36 bytes: two members that are always there, the near end and the far end
    Address<Member> far_end;            //  0  the near end is the list itself; what lies here is its `previous`, which holds the far end
    Address<Member> first;              //  4  its `next`
    std::uint32_t near_mark,near_methods;                   //  8
    Address<Member> last;               // 16  the far end: its `previous`
    Address<Member> near_end;           // 20  and its `next`, which holds the near end
    std::uint32_t far_mark,far_methods; // 24
    std::uint32_t list_methods;         // 32
};

struct Part {                           // LSeqNode, 24 bytes at the start of everything that takes a turn: a member with a number and a state
    Address<Part> previous,next;        //  0
    std::uint32_t mark;                 //  8  'SEQN', or it is not let into a list of parts
    std::uint32_t methods;              // 12
    std::int32_t number;                // 16
    std::uint32_t state;                // 20  1 finished, 2 opened (PartState in turns.h)
};
constexpr std::uint32_t kPartMark=0x5345514e;               // 'SEQN'

struct PartsInMemory {                  // LSeqList, 44 bytes: such a list for parts, which also knows whose turn it is
    Address<Part> far_end;              //  0
    Address<Part> first;                //  4
    std::uint32_t near_mark,near_methods;                   //  8
    Address<Part> last,near_end;        // 16
    std::uint32_t far_mark,far_methods; // 24
    std::uint32_t list_methods;         // 32
    Address<Part> on;                   // 36  whose turn it is. The far end: nobody's
    std::uint8_t unknown_40[4];
};

struct PartWithParts {                  // ASysSeq, 76 bytes: a part that is itself a list of parts. Screens, modes and races are built on it
    Address<Part> previous,next;        //  0  as in Part
    std::uint32_t mark,methods;         //  8
    std::int32_t number;                // 16
    std::uint32_t state;                // 20
    std::uint32_t news_methods;         // 24  ANetworkNode: it can be told what the other cabinet says
    std::uint8_t wants_to_end;          // 28  0C075CA0 sets it; who made the part looks at it
    std::uint8_t unknown_29[3];
    PartsInMemory parts;                // 32
};
static_assert(sizeof(Member)==16&&sizeof(ListInMemory)==36&&sizeof(Part)==24&&sizeof(PartsInMemory)==44&&sizeof(PartWithParts)==76);

struct ObjectMemory {                   // finds what lies at an address
    std::uint8_t* start;std::uint32_t first;                // the memory, and the address of its first byte
    template<class T>T& operator[](Address<T> a) const {return *reinterpret_cast<T*>(start+(a.at-first));}
};
struct PartMethods {virtual void close(Address<Part> p)=0;protected:~PartMethods()=default;};        // method 3, Exit

// Lists of anything: smoke, sparks, pictures that are drawn, sounds. The list itself is not needed to take something out or to put something behind another member.
void put_first(ListInMemory& l,Address<Member> p,const ObjectMemory& o);           // 0C022360
void put_last(ListInMemory& l,Address<Member> p,const ObjectMemory& o);            // 0C022380
void put_behind(Address<Member> before,Address<Member> p,const ObjectMemory& o);   // 0C0223A0
void detach(Member& p,const ObjectMemory& o);               // 0C0223C0

// Puts a new part in. Refused without the mark. If nobody had a turn, the first part gets it.
bool add_first(PartsInMemory& l,Address<Part> p,const ObjectMemory& o);            // 0C023380
void add_last(PartsInMemory& l,Address<Part> p,const ObjectMemory& o);             // 0C0233E0
void take_out(PartsInMemory& l,Address<Part> p,const ObjectMemory& o);             // 0C023440  if it was its turn, the next one's comes
void ask_to_end(PartWithParts& p);                          // 0C075CA0
bool nothing_behind(const PartWithParts& owner,const Part& p);                     // 0C075DC0  is this the last one of the list?
void close_all(PartWithParts& p,const ObjectMemory& o,PartMethods& methods);       // 0C075A60  closes every part, also those that never had a turn
void reset_part(Part& p,std::uint32_t methods);             // 0C0236E0  the base class's table goes back in when a part is taken apart
}   // namespace idas3
