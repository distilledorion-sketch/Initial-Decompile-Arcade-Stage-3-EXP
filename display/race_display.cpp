#include "race_display.h"
#include "../rules/finish.h"
#include <algorithm>
#include <cmath>

namespace idas3 {
namespace {
constexpr int kLongest=599*kSecond;                         // 9'59"000: the most a time difference can show
constexpr int kUpdatesBeforeNames=40,kLastSeconds=5;

constexpr ShownTime section(int i){return static_cast<ShownTime>(static_cast<int>(ShownTime::Section1)+i);}

// The panels on both sides, with every section one below the other. The section you are in counts up.
void draw_full_sections(const RaceDisplay& now,RaceScreen& screen){
    const auto shown=[&](std::uint32_t bit){return (now.show&bit)!=0;};
    if(shown(kShowTimes)){
        screen.times_panel();
        if(shown(kShowSectionsShort))screen.sections_heading(false);
        if(shown(kShowSectionsLong))screen.sections_heading(true);
        for(int i=0;i<4;++i)if(shown(kShowSection1<<i))screen.section_label(i);
        screen.time_left_panel(now.time_limit/kSecond<=kLastSeconds);
        if(shown(kShowSectionsShort))screen.sections_heading_right();
        if(shown(kShowSectionsLong))screen.sections_heading_right();
    }
    for(int i=0;i<4;++i)if(shown(kShowSection1<<i)&&(i==0||now.split[i]>=0))screen.time(section(i),now.split[i]);
}

// The small display has room for one section: the last one that is finished. It appears when the next one has begun.
void draw_last_section(const RaceDisplay& now,RaceDisplayObject& d,RaceScreen& screen){
    if(now.show&kShowTimes)screen.small_panel();
    for(int i=2;i>=0;--i)
        if((now.show&(kShowSection1<<i))&&now.split[i+1]>=0&&d.section_shown[i]<0){
            screen.time(section(i),now.split[i]);
            if(i>0)d.section_shown[i-1]=1;                  // from now on this one instead of the one before it
            screen.section_label(i);
        }
}

void draw_time_left(int time_limit,RaceScreen& screen){
    const int seconds=std::min(time_limit,99*kSecond)/kSecond;                      // the part of a second is not shown, so 0 stands there for a second
    screen.time_left(seconds,seconds<=kLastSeconds);
}

// Four dials: up to 8,000, 9,000, 10,000 and 12,000 revolutions a minute. All sweep 252 degrees.
void draw_tachometer(int dial,float rpm,RaceScreen& screen){
    constexpr float kSweep=4.3982296f;
    const float top=dial==3?12000.0f:static_cast<float>(dial+8)*1000.0f;
    screen.tachometer(dial,kSweep*-rpm/top);
}

void draw_signs(const RaceDisplay& now,int game_mode,RaceScreen& screen){
    const auto asked=[&](Sign s){return (now.show&(1u<<(20+s)))!=0;};
    if(asked(kCheckpointSign))screen.sign(kCheckpointSign);
    else if(asked(kWrongWaySign))screen.sign(kWrongWaySign);
    if(asked(kGoalSign))screen.sign(kGoalSign);
    else for(Sign s:{kLostSign,kWonSign,kTimeUpSign})if(asked(s)){screen.sign(s);screen.events();break;}
    if(game_mode!=kTwoCabinets&&(now.show&kShowTimeLeft))screen.invitation();
}

// The small display stops only the first difference at 9'59"000. The large one means to stop both, but does it for the course record only when you are
// faster, and for your own best only when you are slower, where it looks at the difference to the course record by mistake.
void draw_difference(Compared with,int difference,int shown,RaceScreen& screen){
    screen.difference(with,difference<0?Verdict::Faster:difference>0?Verdict::Slower:Verdict::Same,shown);
}

float follow(Fader& f,float wanted){                        // 0C1AE560
    f.value=((f.wanted_before+wanted)-f.keep*f.value)*f.weight;f.wanted_before=wanted;
    return f.value;
}
float follow(Swing& s,float wanted){                        // 0C1AE6A0
    const float next=(((s.older_wanted+(s.wanted+s.wanted))+wanted)*s.wish_share-s.older_share*s.older_value-s.last_share*s.value)/s.total;
    s.older_wanted=s.wanted;s.wanted=wanted;s.older_value=s.value;s.value=next;
    return next;
}
}   // namespace

StartSignal update_start_signal(RaceDisplayObject& d,int number){
    constexpr float kAway=3.0f;
    StartSignal s{number>=1&&number<=3?number-1:3,1,255};
    ++d.updates;
    // Every number starts at its normal size and grows. GO is at twice that size from the start.
    if(d.updates==60||d.updates==120||d.updates==180){s.size=d.updates==180?2.0f:1.0f;d.zoom.wanted_before=d.zoom.value=s.size;}
    else s.size=follow(d.zoom,2.0f);
    d.signal_size=s.size;
    if(d.updates>210)s.opacity=static_cast<int>((1.0f-static_cast<float>(d.updates-210)/30.0f)*256.0f);         // GO fades in the last half second
    d.right_away=follow(d.right,d.updates>1?0.0f:kAway);
    d.left_away=follow(d.left,d.updates>7?0.0f:kAway);
    return s;
}

ClockDigits clock_digits(int time){
    ClockDigits d{};
    const auto next=[&](int unit){const int digit=time/unit;time-=digit*unit;return digit;};
    d.tens_of_minutes=next(10*60*kSecond);d.minutes=next(60*kSecond);d.tens=next(10*kSecond);d.seconds=next(kSecond);
    d.tenths=next(kSecond/10);d.hundredths=next(kSecond/100);d.thousandths=time/(kSecond/1000);
    return d;
}

void draw_race_display(const RaceDisplay& now,RaceDisplayObject& d,int game_mode,RaceScreen& screen){
    if(now.show&kHideEverything)return;
    if(d.small)draw_last_section(now,d,screen);else draw_full_sections(now,screen);
    if(now.show&kShowTimes)screen.time(ShownTime::Total,now.total_time);
    if(now.show&kShowTimeLeft)draw_time_left(now.time_limit,screen);
    if(now.show&kShowTachometer)draw_tachometer(now.dial,now.tachometer,screen);
    if(now.show&kShowRace){
        screen.transmission(now.manual!=0);
        screen.gear(now.gear>0?now.gear:1);                 // neutral is not shown
    }
    if(now.show&kShowSpeed)screen.speed(static_cast<int>(now.speed_kmh));
    draw_signs(now,game_mode,screen);
}

void draw_race_with_rival(const RaceDisplay& now,RaceDisplayObject& d,int game_mode,std::int32_t& blink,RaceScreen& screen){
    draw_race_display(now,d,game_mode,screen);
    if(now.show&kHideEverything)return;
    if(now.show&kShowMirror)screen.rival_view_frame();
    if(d.small)return;                                      // the small display tells you nothing about the other car
    const bool computer=game_mode==kStory||game_mode==kBuntaMode,ready=d.updates>kUpdatesBeforeNames;
    if(now.show&kShowNames){screen.drivers(computer);if(ready)screen.names();}
    if(!(now.show&kShowDistance))return;
    screen.advantage(!(now.gap<0),computer);
    if(!ready)return;
    // While you are behind the number blinks: 50 updates on, 11 off.
    if(!(now.gap<0)||++blink>60)blink=0;
    if(now.rival_progress<0){screen.no_gap();return;}       // the rival's place is hidden, so the gap would give it away
    if(blink>=50)return;
    const float distance=std::fabs(now.gap);
    if(distance<0.1f)screen.gap(Side::Level,0);
    else screen.gap(now.gap<0?Side::Behind:Side::Front,distance>9999.9f?99999:static_cast<int>(distance*10.0f));
}

void draw_time_attack(const RaceDisplay& now,RaceDisplayObject& d,int game_mode,bool retired_card,RaceScreen& screen){
    if(now.show&kHideEverything)return;
    draw_race_display(now,d,game_mode,screen);
    const TimesToBeat beat=now.to_beat;
    const auto best=[&]{if(beat.personal_best)screen.time(ShownTime::PersonalBest,beat.personal_best);else screen.no_time(ShownTime::PersonalBest);};
    if((now.show&kShowTimesToBeat)&&d.small){
        screen.time(ShownTime::CourseRecord,beat.course_record);
        screen.time(ShownTime::CarRecord,beat.car_record);
        if(!retired_card)best();
        if(retired_card)for(Label l:{Label::CourseRecord,Label::CarRecord})screen.label(l);
        for(Label l:{Label::CourseRecord,Label::CarRecord,Label::PersonalBest})screen.label(l);         // the third also stays without a time beside it
    }
    if((now.show&kShowTimesToBeat)&&!d.small){
        if(now.show&kShowTimes)screen.time_attack_panels(!retired_card);
        if(d.updates>kUpdatesBeforeNames)screen.names();
        if(!retired_card){                                  // oddity: a retired card hides the cabinet's records too
            screen.time(ShownTime::CourseRecord,beat.course_record);
            if(beat.has_card==1)screen.time(ShownTime::CarRecord,beat.car_record);else screen.no_time(ShownTime::CarRecord);
            best();
        }
    }

    // The differences at the last checkpoint. The large display always has them; the small one waits for a sign that nothing asks for.
    if(now.show&(1u<<(20+kCheckpointSign))){d.checkpoint_passed=1;d.unknown_284=300;}
    const auto to_record=[&]{
        const int t=now.to_course_record;
        if(now.no_section_yet)screen.no_difference(Compared::ToCourseRecord);
        else draw_difference(Compared::ToCourseRecord,t,d.small?std::min(std::abs(t),kLongest):t<0?std::min(-t,kLongest):t,screen);
    };
    const auto to_best=[&]{
        const int t=now.to_personal_best;
        if(now.no_personal_best)screen.no_difference(Compared::ToPersonalBest);
        else draw_difference(Compared::ToPersonalBest,t,!d.small&&t>=0&&now.to_course_record>kLongest?kLongest:std::abs(t),screen);
    };
    if((now.show&kShowTimesToBeat)&&d.checkpoint_passed&&d.small){
        to_record();if(!retired_card)to_best();
        screen.label(Label::ToCourseRecord);if(!retired_card)screen.label(Label::ToPersonalBest);
        screen.move_invitation();
    }
    if((now.show&kShowDifference)&&!d.small){to_record();if(!retired_card)to_best();}
    if(now.show&(1u<<(20+kRecordSign)))screen.sign(kRecordSign);
    for(Notice n:{kCourseRecord,kCarRecord,kPersonalBest})if(now.show&n){screen.notice(n);break;}      // only the greatest one
}

void draw_events(RaceEvents& e,int game_mode,std::uint32_t result_flags,int wins_in_a_row,int streak_limit,EventScreen& screen){
    const auto first=[&](EventSign s){e.first_shown=1;screen.event(s);};
    if(!e.second_shown){
        if(game_mode==kBuntaMode&&(result_flags&kChallengeLevelUp))first(EventSign::BuntaLevelUp);
        if(game_mode==kTwoCabinets){
            if(result_flags&kLevelUp)first(EventSign::VersusLevelUp);
            else if(result_flags&kLevelDown)first(EventSign::VersusLevelDown);
            else if(wins_in_a_row>=streak_limit&&streak_limit>1){first(EventSign::Streak);screen.streak(streak_limit,streak_limit*2000);}
        }
    }
    // A step up in the story waits three seconds if something else is on the screen, and then takes its place.
    if(game_mode!=kTimeAttackMode&&(result_flags&kProgressUp)&&(e.updates>180||(!e.first_shown&&e.updates==0))){
        e.second_shown=1;screen.event(EventSign::DriverLevelUp);
    }
    if(e.first_shown)++e.updates;
}

Banner draw_invitation(Invitation& i,bool open,int game_mode){
    Banner banner{false,0,0};
    if(i.kind==1||i.kind==3){
        i.progress=std::clamp(i.progress+(open?1:-1),0,15);
        const float left=1.0f-static_cast<float>(i.progress)/15.0f;
        banner={true,i.x+(left*left+left*left),i.y};        // slows down as it arrives
        if(i.place_to_be_set){if(game_mode==kTimeAttackMode)banner.y=-1.34f;i.place_to_be_set=0;}
        if(game_mode!=kTimeAttackMode)banner.y=-2.0f;
    }
    ++i.updates;
    return banner;
}
}   // namespace idas3
