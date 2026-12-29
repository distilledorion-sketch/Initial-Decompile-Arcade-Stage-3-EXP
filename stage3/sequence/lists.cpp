#include "lists.h"

namespace idas3 {
namespace {
template<class T>void link(Address<T> before,Address<T> p,Address<T> after,const ObjectMemory& o){o[p].previous=before;o[p].next=after;o[before].next=p;o[after].previous=p;}
template<class T,class L>Address<T> near_end(L& l,const ObjectMemory& o){return {static_cast<std::uint32_t>(reinterpret_cast<std::uint8_t*>(&l)-o.start)+o.first};}
template<class T>void unlink(T& p,const ObjectMemory& o){
    const Address<T> before=p.previous,after=p.next;
    if(before.at&&after.at){o[before].next=after;o[after].previous=before;}
    p.previous=p.next={0};
}
}

void put_first(ListInMemory& l,Address<Member> p,const ObjectMemory& o){link(near_end<Member>(l,o),p,l.first,o);}
void put_last(ListInMemory& l,Address<Member> p,const ObjectMemory& o){link(l.last,p,{near_end<Member>(l,o).at+16},o);}
void put_behind(Address<Member> before,Address<Member> p,const ObjectMemory& o){link(before,p,o[before].next,o);}
void detach(Member& p,const ObjectMemory& o){unlink(p,o);}

bool add_first(PartsInMemory& l,Address<Part> p,const ObjectMemory& o){
    if(o[p].mark!=kPartMark)return false;
    link(near_end<Part>(l,o),p,l.first,o);
    if(l.on==l.far_end)l.on=l.first;
    return true;
}

void add_last(PartsInMemory& l,Address<Part> p,const ObjectMemory& o){
    if(o[p].mark!=kPartMark)return;
    link(l.last,p,{near_end<Part>(l,o).at+16},o);
    if(l.on==l.far_end)l.on=l.first;
}

void take_out(PartsInMemory& l,Address<Part> p,const ObjectMemory& o){
    if(p==l.on)l.on=o[p].next;
    unlink(o[p],o);
}

void ask_to_end(PartWithParts& p){p.wants_to_end=1;}

bool nothing_behind(const PartWithParts& owner,const Part& p){return p.next==owner.parts.far_end;}

void close_all(PartWithParts& p,const ObjectMemory& o,PartMethods& methods){
    for(Address<Part> i=p.parts.first;i!=p.parts.far_end;i=o[i].next)methods.close(i);
}

void reset_part(Part& p,std::uint32_t methods){p.methods=methods;}
}   // namespace idas3
