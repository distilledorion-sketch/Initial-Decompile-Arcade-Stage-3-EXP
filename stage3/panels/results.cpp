#include "results.h"

namespace idas3 {
namespace {
enum Pictures {
    OfferSign=0,OfferFlash=1,                               // "parts change": the sign with a red rim, and the same words with a blue glow
    LongCourse=2,Circuit=3,                                 // background, one sheet for races and one for time attack
    LongCourseTimeAttack=4,CircuitTimeAttack=5,
    Outcome=9,                                              // 9 won, 10 lost, ... in the order of ResultSheet::outcome
    Ahead=12,Behind=13,Level=14,Point=16,                  // the signs + - and +/-, and the decimal point of the gap
    ClockMarks=15,Dash=17,MinusSign=18,
    Zero=19,OtherZero=29,                                   // two sets of ten digits, white and red
    TotalUnit=39,TotalUnitReached=40,LostUnit=41            // "pts" in white, red and red
};
constexpr float kDigit=0.16f,kLine=0.28f;                   // 16 and 28 pixels
}

// Three thousandths, two seconds and two minutes, with a little room for the marks between them.
void lay_out_times(ResultPanel& p,float x,float y,ResultRows& rows){
    Spot next{p.corner.x+x,p.corner.y+y,p.corner.z};
    for(int i=0;i<7;++i){
        p.digits[i]=next;next.x-=kDigit;
        if(i==2)next.x-=0.09f;
        if(i==4)next.x-=0.08f;
    }
    rows.time(p.time[0],7,p.digits,Zero,ClockMarks);
    rows.no_time(p.no_time[0],6,p.digits,Dash,ClockMarks);
    p.digits[0].y=p.corner.y+y-0.34f;
    for(int section=1;section<=4;++section){
        for(int i=1;i<7;++i)p.digits[i].y=p.digits[0].y;
        rows.time(p.time[section],7,p.digits,Zero,ClockMarks);
        rows.no_time(p.no_time[section],6,p.digits,Dash,ClockMarks);
        p.lost_label=p.digits[0];
        p.digits[0].y-=kLine;
    }
    p.lost_label.y-=0.56f;
    p.section_label={3.1f,y-0.34f,0};
}

void lay_out_points(ResultPanel& p,float x,float y,ResultRows& rows){
    Spot next{p.corner.x+x,p.corner.y+y,p.corner.z};
    for(Spot& d:p.digits){d=next;next.x-=kDigit;}
    for(int row=0;row<4;++row){
        for(Spot& d:p.digits)d.y=p.digits[0].y;
        rows.number(p.points[row],8,p.digits,Zero);
        rows.number(p.points_beyond[row],1,p.digits+8,Zero);
        if(row==3){                                         // only the points of the whole race can be negative
            rows.number(p.lost[0],8,p.digits,OtherZero);
            rows.number(p.lost[1],1,p.digits+8,OtherZero);
        }
        p.digits[0].y-=kLine;
    }
    for(Spot& d:p.digits)d.y=p.corner.y+y-1.18f;
    rows.number(p.points[4],8,p.digits,Zero);
    rows.number(p.reached[0],8,p.digits,OtherZero);
    rows.number(p.points_beyond[4],1,p.digits+8,Zero);
    rows.number(p.reached[1],1,p.digits+8,OtherZero);
    p.blink=p.offer_updates=p.flash_on=p.flash_phase=p.flash_opacity=0;
    p.offer={10,0.02f,0};                                   // far out on the right
    rows.flash(p);
}

void open_times_only(ResultPanel& p,Spot corner,ResultRows& rows){
    p.corner=corner;
    lay_out_times(p,5.05f,-1.96f,rows);
}
void open_time_attack_result(ResultPanel& p,Spot corner,ResultRows& rows){
    p.corner=corner;
    lay_out_times(p,5.05f,-0.99f,rows);
    lay_out_points(p,4.65f,-2.8600001f,rows);
    p.total_label={4.79f,-4.05f,0};
}
void open_race_result(ResultPanel& p,Spot corner,ResultRows& rows){
    p.corner=corner;
    lay_out_times(p,5.05f,-0.99f,rows);
    lay_out_points(p,4.65f,-3.2f,rows);
    Spot next{corner.x+4.87f,corner.y+-2.51f,corner.z};    // the gap: tenths of a metre, a point, and up to six digits
    p.digits[0]=next;next.x=corner.x+4.64f;
    for(int i=1;i<7;++i){p.digits[i]=next;next.x-=kDigit;}
    rows.real_number(p.gap,7,p.digits,Zero,1);
    rows.no_time(p.no_gap,2,p.digits,Dash,-1);
    p.total_label={4.79f,-4.39f,0};
}

void draw_result_times(const ResultSheet& s,std::uint32_t colour,ResultScreenOut& out){
    out.colour(colour);
    for(int i=0;i<=s.sections;++i)if(s.time[i])out.time(i,s.time[i]);else out.no_time(i);
}

namespace {
void draw_long(const std::uint32_t& row,const std::uint32_t& beyond,const SplitDecimal& n,ResultScreenOut& out){
    out.number(row,n.digits,n.low);
    if(n.digits>8)out.number(beyond,n.digits-8,n.high);
}

// Points can be lost against another player. Then the line is drawn in the other colour, with a minus sign in front of its first digit.
void draw_lost_points(const ResultPanel& p,const SplitDecimal& n,ResultScreenOut& out){
    const Spot usual=out.place_of(MinusSign);
    out.put(MinusSign,{1.47f-static_cast<float>(n.digits+1)*0.12f,-1.638f,p.lost_label.z});
    out.show(MinusSign);
    out.put(MinusSign,usual);
    draw_long(p.lost[0],p.lost[1],n,out);
    out.show(LostUnit);
}

void draw_numbers(ResultPanel& p,const ResultSheet& s,ResultScreenOut& out){
    for(int row=0;row<4;++row){
        const SplitDecimal n=split_decimal(static_cast<std::uint32_t>(s.points[row]));
        if(row==3&&s.lost_points==1)draw_lost_points(p,n,out);
        else draw_long(p.points[row],p.points_beyond[row],n,out);
    }
    const SplitDecimal bank=split_decimal(static_cast<std::uint32_t>(s.bank));
    if(s.goal_reached){                                     // two thirds of every half second
        if(++p.blink%30<20){draw_long(p.reached[0],p.reached[1],bank,out);out.show_moved(TotalUnitReached,p.total_label);}
    }else{draw_long(p.points[4],p.points_beyond[4],bank,out);out.show_moved(TotalUnit,p.total_label);}
    Spot label=p.section_label;
    for(int i=1;i<=s.sections;++i){out.show_moved(Zero+i,label);label.y-=kLine;}                 // 1, 2, 3 and 4 in front of the sections
}

// White over the sign: up in eighth of a second, down in most of one, and again.
void update_flash(ResultPanel& p,ResultScreenOut& out){
    if(!p.flash_on)return;
    if(p.flash_phase==0){
        p.flash_opacity+=32;
        if(p.flash_opacity>255){p.flash_phase=1;p.flash_opacity=255;}
    }else if(p.flash_phase==1){
        p.flash_opacity-=5;
        if(p.flash_opacity<0){p.flash_phase=2;p.flash_opacity=0;}
    }else if(p.flash_phase==2)p.flash_on=p.flash_phase=0;
    out.flash((p.flash_colour&0xffffff)|static_cast<std::uint32_t>(p.flash_opacity)<<24);
}

// The sign rushes past once from right to left, comes again after 50 updates, stops in the middle for most of a second and leaves on the left.
void draw_offer(ResultPanel& p,ResultScreenOut& out){
    constexpr float kStep=0.8426667f,kStart=10,kNearlyThere=-0.2f;
    constexpr int kSecondRun=50,kLeaves=110;
    update_flash(p,out);
    if(p.offer_updates<kSecondRun){
        p.offer.x-=kStep;
        out.show_moved(OfferSign,p.offer);
        if(p.offer_updates==kSecondRun-1)p.offer.x=kStart;
    }else{
        if(p.offer.x>kNearlyThere&&p.offer.x<0)p.flash_on=1;
        if(p.offer.x>0||p.offer_updates>kLeaves){p.flash_on=0;p.offer.x-=kStep;}
        out.show_moved(OfferSign,p.offer);
        out.show_moved(OfferFlash,p.offer);
    }
    ++p.offer_updates;
}
}   // namespace

void draw_result_points(ResultPanel& p,const ResultSheet& s,std::uint32_t colour,ResultScreenOut& out){
    draw_result_times(s,colour,out);
    draw_numbers(p,s,out);
    if(s.part_offered)draw_offer(p,out);
}

void draw_time_attack_result(ResultPanel& p,const ResultSheet& s,std::uint32_t colour,ResultScreenOut& out){
    draw_result_points(p,s,colour,out);
    out.show(s.circuit?CircuitTimeAttack:LongCourseTimeAttack);                       // the background can come last: it is farther away
}

void draw_race_result(ResultPanel& p,const ResultSheet& s,std::uint32_t colour,ResultScreenOut& out){
    draw_result_points(p,s,colour,out);
    out.show(s.circuit?Circuit:LongCourse);
    out.show(Outcome+s.outcome);
    if(s.no_gap){out.no_gap();return;}
    const std::uint32_t tenths=packed_decimal(static_cast<std::int32_t>(s.gap*10.0f));
    out.gap(tenths);
    out.show(Point);
    out.show(!tenths?Level:s.gap>0?Ahead:Behind);
}
}   // namespace idas3
