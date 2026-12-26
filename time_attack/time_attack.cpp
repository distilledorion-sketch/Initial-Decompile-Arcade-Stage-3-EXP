#include "time_attack.h"
#include "../rules/lights.h"
#include <algorithm>
#include <iterator>

namespace idas3 {
namespace {

int slot_of(const RaceSetup& s){return personal_best_slot(s.course,s.direction,s.wet);}

int best_with_car(const CourseRecords& records,std::uint32_t car){return records.by_car[car].time;}

// Only the names, car and gearbox tell drivers apart in the tables; see records/ranking.cpp.
std::uint32_t with_bits(std::uint32_t word,int shift,std::uint32_t mask,std::uint32_t value){return (word&~(mask<<shift))|(value&mask)<<shift;}
}   // namespace

// ---- Screens ------------------------------------------------------------------------------------------------------------------------

AttackScreen next_attack_screen(AttackScreen now,AttackRun& run,RaceSetup& setup,const RaceTimes& times,const std::int32_t* leg_direction,
    bool has_card,bool may_continue){
    const bool all_courses=setup.course==kAllCourses;
    constexpr int kLastLeg=5;                               // Akagi, Akina, Happogahara, Irohazaka
    switch(now){
    case AttackScreen::Result:
        return all_courses?AttackScreen::CourseResult:AttackScreen::Lecture;
    case AttackScreen::CourseResult:{
        const bool over=run.leg==kLastLeg||ran_out_of_time(run.outcome);        // running out of time once ends the attack
        run.legs[run.leg].times=times;
        if(over)return AttackScreen::Check;
        setup.direction=leg_direction[++run.leg];
        return AttackScreen::CourseLoad;
    }
    case AttackScreen::Check:
        if(!ran_out_of_time(run.outcome)&&(run.in_top_ten||run.best_for_car||run.personal_best))
            return has_card?AttackScreen::Register:AttackScreen::NameEntry;     // but see check_records(): never without a card
        return may_continue&&!all_courses?AttackScreen::Continue:AttackScreen::EjectCard;
    case AttackScreen::Password:
        return may_continue&&!all_courses?AttackScreen::Continue:AttackScreen::EjectCard;
    case AttackScreen::Continue:
        return run.again?AttackScreen::Select:AttackScreen::EjectCard;
    case AttackScreen::GameOver:
        return AttackScreen::Leave;
    default:                                                // the rest follow one another
        return static_cast<AttackScreen>(static_cast<int>(now)+1);
    }
}

// ---- Sections -----------------------------------------------------------------------------------------------------------------------

int sections_of(int course){return course==Myogi?3:course==Usui?2:4;}

void compare_sections(SectionComparison& c,const RaceTimes& times,int outcome,const RaceSetup& setup,const PersonalRecords& personal){
    const int sections=sections_of(setup.course),slot=slot_of(setup);
    c.best_total=personal.time[slot];
    int before=0;
    for(int i=0;i<sections;++i){
        if(!c.best_total){c.best_section[i]=0;continue;}
        if(i==sections-1){c.best_section[i]=before?c.best_total-before:0;break;}
        // Usui is timed at three lines but has only one checkpoint, at the second of them.
        const int at=personal.at_line[slot][setup.course==Usui?1:i];
        c.best_section[i]=at-before;
        before=at;
    }

    c.checkpoints=times.checkpoints;
    before=0;
    for(int i=0;i<sections-1;++i){
        if(i>=times.checkpoints){c.section[i]=0;continue;}
        c.section[i]=times.checkpoint[i]-before;
        before=times.checkpoint[i];
    }
    const bool finished=!ran_out_of_time(outcome);
    c.section[sections-1]=finished?times.goal-before:0;
    c.total=finished?times.goal:0;
}

// ---- Records ------------------------------------------------------------------------------------------------------------------------

// Without a card nothing is checked, so nothing can be registered. The screen where a player without a card would enter his name is
// still in the program, but cannot be reached.
void check_records(AttackRun& run,const RaceTimes& times,const RaceSetup& setup,const Player& player,int card_key,bool has_card,
    const CourseRecords& records,const PersonalRecords& personal){
    if(ran_out_of_time(run.outcome))return;
    TimeRecord& e=run.entry;
    e.car=with_bits(e.car,16,1023,static_cast<std::uint32_t>(card_key));
    e.car=with_bits(e.car,26,63,static_cast<std::uint32_t>(setup.player_car));
    e.flags=with_bits(e.flags,0,1,static_cast<std::uint32_t>(player.manual));
    e.flags=with_bits(e.flags,1,1,static_cast<std::uint32_t>(setup.night));
    if(setup.course>8||!has_card)return;
    e.time=times.goal;
    run.place=top_ten_place(records,e.time);
    if(run.place<10)run.in_top_ten=1;
    if(e.time<best_with_car(records,e.car_model()))run.best_for_car=1;
    const int own=personal.time[slot_of(setup)];
    if(own==0||e.time<own)run.personal_best=1;
}

void register_time(Registration& r){
    AttackRun& run=r.run;TimeRecord& e=run.entry;
    if(e.time<r.slowest[r.setup.wet][r.setup.course])r.password_time=e.time;
    const int slot=slot_of(r.setup);
    if(r.has_card&&(r.personal.time[slot]==0||e.time<r.personal.time[slot])){
        r.personal.night[slot]=r.setup.night;
        r.personal.time[slot]=e.time;
        for(int i=0;i<r.times.sections;++i)r.personal.at_line[slot][i]=r.times.section[i];
    }
    if(!run.in_top_ten&&!run.best_for_car)return;

    auto* name=reinterpret_cast<std::uint8_t*>(&e)+offsetof(TimeRecord,name);             // six letters; the sixth is always empty
    for(int i=0;i<6;++i)name[i]=i<r.player.letters?static_cast<std::uint8_t>(r.player.letter[i]):kNoLetter;
    std::int32_t at_line[4];
    for(int i=0;i<4;++i)at_line[i]=i<r.times.sections?r.times.section[i]:-1;
    enter_time(r.records,e,at_line,r.save);
    if(run.place==0){                                       // the ranking screen shows the record holder's car as it looked
        r.records.car_look=static_cast<std::int32_t>(run.look);
        r.save.save(&r.records.car_look,sizeof run.look);
    }
    if(e.time!=r.times.goal)run.place=10;                   // he is in the list already, with a better time
}

// ---- Points ------------------------------------------------------------------------------------------------------------------------

std::uint32_t car_look(const Parts& parts,int colour){
    std::uint32_t look=0;
    const auto put=[&](int shift,std::uint32_t mask,int value){look=with_bits(look,shift,mask,static_cast<std::uint32_t>(value));};
    put(0,7,parts.fitted[FrontSpoiler]);put(3,7,parts.fitted[Mirrors]);put(7,7,parts.fitted[Bonnet]);put(10,7,parts.fitted[SideSkirts]);
    put(13,7,parts.fitted[RearBumper]);put(16,7,parts.fitted[RearWing]);put(19,7,parts.fitted[Muffler]);put(22,7,parts.fitted[Wheels]);
    put(25,7,colour);put(28,3,parts.fitted[Sticker]);put(30,3,parts.fitted[Extra]);
    return look;
}

void attack_points(AttackPoints& p,AttackRun& run,const RaceTimes& times,const RaceSetup& setup,const Player& player,const Parts& parts,
    const CourseRecords& records,const PersonalRecords& personal,const AttackPrizes& prizes){
    const bool finished=!ran_out_of_time(run.outcome);
    run.look=car_look(parts,player.colour);
    const auto& prize=prizes.per_course[setup.course>8?0:setup.course][setup.direction];
    p.for_racing=prize[0];
    p.for_finishing=finished?prize[1]:0;
    p.for_records=0;
    if(finished){
        enum {CourseRecord,CarRecord,PersonalBest};
        if(top_ten_place(records,times.goal)==0)p.for_records+=prizes.per_record[CourseRecord];
        if(times.goal<best_with_car(records,static_cast<std::uint32_t>(setup.player_car)))p.for_records+=prizes.per_record[CarRecord];
        const int own=personal.time[slot_of(setup)];
        if(own==0||times.goal<own)p.for_records+=prizes.per_record[PersonalBest];
    }
    p.earned=p.for_racing+p.for_finishing+p.for_records;
    p.bank=player.points+p.earned;

    if(setup.course<=8){p.fewer_sections=setup.course<2;p.sections=sections_of(setup.course);}
    int before=0;
    for(int i=0;i<p.sections-1;++i){
        if(i>=times.checkpoints){p.section[i]=0;continue;}
        p.section[i]=times.checkpoint[i]-before;
        before=times.checkpoint[i];
    }
    p.section[p.sections-1]=finished?times.goal-before:0;
    p.total=finished?times.goal:0;
}

// ---- Which section times the card keeps --------------------------------------------------------------------------------------------

KeepSections keep_sections(const std::uint8_t (&order)[kSlots],const RaceSetup& setup,const PersonalRecords& personal,int goal_time,int outcome,bool has_card){
    if(!has_card)return KeepSections::Yes;                  // nothing will be written anyway
    const int slot=slot_of(setup),own=personal.time[slot];
    if(own!=0&&std::find(order,order+kSlotsWithSections,slot)!=order+kSlotsWithSections)return KeepSections::Yes;      // it has its place, new best or not
    if(ran_out_of_time(outcome))return KeepSections::No;
    if(own!=0&&goal_time>=own)return KeepSections::No;
    return personal.time[order[kSlotsWithSections-1]]==0?KeepSections::Yes:KeepSections::Ask;       // the eighth place may still be empty
}

KeepSections answer_keep_sections(KeepSections now,int brake,std::uint8_t pressed){
    return now==KeepSections::Ask&&brake>128&&(pressed&kViewButton)?KeepSections::Refused:now;
}

void finish_keep_sections(std::uint8_t (&order)[kSlots],KeepSections answer,const RaceSetup& setup){
    if(answer!=KeepSections::Ask&&answer!=KeepSections::Yes)return;             // no answer means yes
    const int slot=slot_of(setup);
    int at=kSlots-1;
    while(at>0&&order[at]!=slot)--at;
    std::copy_backward(order,order+at,order+at+1);
    order[0]=static_cast<std::uint8_t>(slot);
}
}   // namespace idas3
