// How everything in the program takes its turn. The outermost program, the parts of a play, the pages of a menu and the developers' tests are all lists of parts of which
// one is on (LSeqNode and LSeqList in the original, or a class with both inside). A part has four methods, at Sega: destructor, Init, Exec, Exit.
#pragma once
#include <cstdint>
#include <vector>

namespace idas3 {

enum PartState : std::uint32_t {kFinished=1,kOpened=2};     // a part finishes itself by setting the first bit
struct SequencePart {
    std::int32_t number;                // 16 bytes into the object
    std::uint32_t state;                // 20
    virtual void open()=0;              // method +16
    virtual void step()=0;              // method +24
    virtual void close()=0;             // method +32
protected:
    ~SequencePart()=default;
};
struct PartList {std::vector<SequencePart*> parts;std::int32_t on;};        // -1: nothing is on

void take_turn(PartList& l);            // 0C023480, 0C075D60  once per update
// Both close the part that is on. The new one is opened by the next take_turn. A number that is not in the list changes nothing.
void change_part(PartList& l,int number);                   // 0C023500
constexpr int kNextInOrder=-1;          // any negative number: the part after this one, after the last the first
void change_part_or_go_on(PartList& l,int number);          // 0C0759C0  for the parts of a play. The difference: it can also just go on
}   // namespace idas3
