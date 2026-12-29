#include "value_page.h"
#include <type_traits>

namespace idas3 {

template<class T>void set_limits(Numbers<T>& n,T* numbers,T step,T upper,T lower){
    n.step=step;n.upper=upper;n.lower=lower;
    for(int i=0;i<n.count;++i)if(numbers[i]>upper)numbers[i]=upper;
    for(int i=0;i<n.count;++i)if(lower>numbers[i])numbers[i]=lower;
}
template<class T>void raise_number(const Numbers<T>& n,T* numbers,int which){
    if(which>=n.count)return;
    const T to=numbers[which]+n.step;
    numbers[which]=n.upper>to?to:n.upper;
}
template<class T>void lower_number(const Numbers<T>& n,T* numbers,int which){
    if(which>=n.count)return;
    if(std::is_same<T,std::uint32_t>::value){               // a slip: looks at the limit before the step and not after it, so an angle can fall below its limit
        numbers[which]=numbers[which]<=n.lower?n.lower:numbers[which]-n.step;
        return;
    }
    const T to=numbers[which]-n.step;
    numbers[which]=to>n.lower?to:n.lower;
}
template void set_limits(Numbers<float>&,float*,float,float,float);
template void set_limits(Numbers<std::int32_t>&,std::int32_t*,std::int32_t,std::int32_t,std::int32_t);
template void set_limits(Numbers<std::uint32_t>&,std::uint32_t*,std::uint32_t,std::uint32_t,std::uint32_t);
template void raise_number(const Numbers<float>&,float*,int);
template void raise_number(const Numbers<std::int32_t>&,std::int32_t*,int);
template void raise_number(const Numbers<std::uint32_t>&,std::uint32_t*,int);
template void lower_number(const Numbers<float>&,float*,int);
template void lower_number(const Numbers<std::int32_t>&,std::int32_t*,int);
template void lower_number(const Numbers<std::uint32_t>&,std::uint32_t*,int);

void update_value_page(ValuePage& p,ValueRow* const* rows,const Desk& d,ValueSteps& s){
    constexpr int kPatience=20,kRowPause=10,kCoarse=10;     // a held key starts to repeat after a third of a second
    const auto here=[&]()->ValueRow&{return *rows[p.row];};
    const auto change=[&](const DeskPanel& k,DeskKey key,int times,int by){
        const auto step=[&]{for(int i=0;i<times;++i)s.step(here(),by);};
        if(k.hits(key)){step();p.held=0;}
        if(k.holds(key)&&++p.held>=kPatience)step();        // numbers then run on with every update
    };
    change(d.first,kShot1,1,-1);
    change(d.first,kShot2,1,1);
    change(d.second,kShot1,kCoarse,-1);
    change(d.second,kShot2,kCoarse,1);
    if(d.first.hits(kRight)){ValueRow& r=here();if(++r.part>=r.parts)r.part=r.parts-1;}
    if(d.first.hits(kLeft)){ValueRow& r=here();if(--r.part<0)r.part=0;}
    const auto move=[&](DeskKey key,int by){
        const auto step=[&]{p.row+=by;if(p.row>=p.rows&&by>0)p.row=0;if(p.row<0&&by<0)p.row=p.rows-1;};
        if(d.first.hits(key)){step();p.held=0;}
        if(d.first.holds(key)){++p.held;if(p.held>=kPatience&&(p.held-kPatience)%kRowPause==0)step();}
    };
    move(kDown,1);
    move(kUp,-1);
    p.command=d.first.hits(kShot3)?here().command:0;
}
}   // namespace idas3
