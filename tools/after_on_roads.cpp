// What follows a race, after whole races on the real roads: the race hands over its result, the result page opens, counts the points and offers a part, and the screens after it follow until the player
// has to choose something or leaves. Sega's code against the readable code, bit for bit, all of it in the memory which the race has left. Every step starts from what the step before made.
// Replaced are drawing, sound, talk and the drivers' pictures; what is asked of them is noted and compared. The player's points, parts and records are made up, for the disc has no player.
//   <image> <folder with the road files> <course direction> <f = both codes, t = the race with the readable code alone, then both> [seed] [0, 1, 2: only every third race] [l: two cabinets]      Started by finish_drive.py with the word after.
#define WITH_AFTER
#include "linked_on_roads.cpp"
#include "../bunta/bunta.h"
#include "../sequence/race_part.h"
#include "../story/screens.h"
#include "../story/screens_upgrade.h"
#include "../time_attack/time_attack.h"
#include "../versus/versus.h"
namespace after {
using namespace idas3;
// The screens' own objects, away from everything the race uses
constexpr u32 kBase=0x0d400000,kPart=kBase+0x1000,kVisit=kBase+0x2000,kKept=kBase+0x3000,kSheet=kBase+0x3100,kShop=kBase+0x3200,kDial=kBase+0x3300,kUp=kBase+0x3340,kDown=kBase+0x3380,kLabel=kBase+0x3400,kLabelTable=kBase+0x3500,kChild=kBase+0x3600,kSceneTable=kBase+0x3700,
    kSheetObject=kBase+0x3800,kWin=kBase+0x4000,kPanel=kBase+0x5000,kLeaveTable=kBase+0x5800,kConfiguration=kBase+0x5a00,kShown=kBase+0x6000,kEmpty=kBase+0x8000;
constexpr u32 kLeave=kBase+0x8100,kSelectScene=kBase+0x8102,kEnd=kBase+0x8104,kSay=kBase+0x8106,kWipe=kBase+0x8108;
constexpr u32 kPlayer=0x0c31c9c8,kBank=0x0c31c9e4,kParts=0x0c31ca34,kRecords=0x0c31ca10,kLevels=0x0c31cdd4,kBest=0x0c31ca4c,kNight=0x0c31cadc,kLines=0x0c31cb90,kOrder=0x0c31cdb0,kKey=0x0c31ce24,kPasswordTime=0x0c31ce20,kMusic=0x0c31ce0c,kClock=0x0c31ce34,kSession=0x0c31ce18,
    kCatalogue=0x0c30ecc0,kPedals=0x0c2fc494,kSamples=0x0c92f0e0,kMiddle=0x0c9015e8,kStart=0x0c92ed00,kSummary=0x0c91fb0c,kWaiting=0x0c2eff1c,kReplay=0x0c2f4e24,kStanding=0x0c320038;
constexpr u32 kSound=0x0c141f80,kFit=0x0c071300,kRaise=0x0c0710e0,kBuy=0x0c071160,kNextPart=0x0c0712c0,kPutOn=0x0c071200,kTakeOff=0x0c071260,kLook=0x0c0717c0,kStay=0x0c078a00,kCar=0x0c078a20,kPlace=0x0c0c6c20,kWrite=0x0c0c6a00,kRandom=0x0c1f9e60,kSave=0x0c0317c0,
    kHurry=0x0c0fad20,kTalkOver=0x0c0faa80,kCloseTalk=0x0c0faaa0,kAnswer=0x0c0faa40,kMeet=0x0c0f8780,kPublish=0x0c133ca0,kStop=0x0c1431e0,kPlay=0x0c141ec0,kConquer=0x0c0c1960,kFade=0x0c141dc0,kFreePlay=0x0c156b00,kPay=0x0c202b60,kRestart=0x0c077bc0,kGroup=0x0c191da0,kMore=0x0c0fa5c0,kPrepare=0x0c0f88c0,
    kOn=0x0c16d1e0;
enum class Way {Story,Challenge,Attack,TwoCabinets};
// Each mode has a class of its own around the same page: where the page lies in it, and its table of methods
struct PageClass {u32 page,above,methods,open,update,end;};
constexpr PageClass kPages[4]={{80,76,0x0c385c54,0x0c06fa00,0x0c0709e0,0x0c0958e0},{0,388,0x0c38ce3c,0x0c06fa00,0x0c0709e0,0x0c18a7c0},{0,388,0x0c384564,0x0c07d5c0,0x0c07d960,0x0c082ce0},{84,80,0x0c38c56c,0x0c06fa00,0x0c0709e0,0x0c17ad80}};
struct Totals {int races=0,updates=0,offers[4]={},bought=0,declined=0,fitted=0,raised=0,lost_points=0,won=0,lost=0,cleared=0,again=0,records=0,registered=0,capped=0;} totals;

struct AfterRig;
struct Pages final:ResultOutput{
    AfterRig& a;explicit Pages(AfterRig& r):a(r){}
    void sound(int s)override;ShopEvent shop()override;void fit_step()override;void raise_engine()override;void buy_part()override;void next_part()override;
    void show_part(bool on)override;void look_at_part()override;void stay()override;void look_at_car()override;void leave()override;
};
struct Numbers final:RandomNumber{std::vector<u32> list;size_t at=0;u32 next()override{return list.at(at++);}};
struct Label final:UpgradeLabel{CallLog& calls;explicit Label(CallLog& c):calls(c){}void name(float x,u32 text)override{calls.made(kPlace,kLabel,as_bits(x));calls.made(kWrite,kLabel,text);}};
struct Saves final:SaveRange{Memory& m;CallLog& calls;Saves(Memory& a,CallLog& c):m(a),calls(c){}void save(const void* first,size_t bytes)override{calls.made(kSave,kWorker,u32(static_cast<const u8*>(first)-m.at(kWorker,1)),u32(bytes));}};
struct Talks final:AfterRaceOutput,ChallengeEndOutput{
    CallLog& calls;bool free=false,paid=false;explicit Talks(CallLog& c):calls(c){}
    void sound(int s)override{calls.made(kSound,s);}void hurry_talk()override{calls.made(kHurry);}void answer(int w)override{calls.made(kAnswer,kPanel,w);}void close_talk()override{calls.made(kCloseTalk);}
    std::function<void(int)> set_up;std::function<void()> new_pedals;void opponent(int r)override{calls.made(kPublish,r);set_up(r);}void meet(int r,Talk t)override{new_pedals();calls.made(kMeet,kPanel,r,int(t));}void stop_music()override{calls.made(kStop);}void play_music(int t)override{calls.made(kPlay,t);}
    void show_conquered(int c)override{calls.made(kConquer,kShown,c);}void end_conquered()override{}void fade_music()override{calls.made(kFade,8);}bool free_play()override{calls.made(kFreePlay);return free;}
    bool pay()override{calls.made(kPay,0,1);return paid;}void restart_session()override{calls.made(kRestart);}int music_group(int r)override{calls.made(kGroup,r);return r%7;}void leave()override{calls.made(kLeave);}
};
struct AfterRig:Harness{
    CallLog calls{cpu};Pages pages{*this};Numbers numbers;Label label{calls};Saves saves{m,calls};Talks talks{calls};Way way{};bool shop_open=false;int kind=-1,price=0;bool confirm=false;int cabinet=0;std::string trail;
    CabinetState& block(int k){return at<CabinetState>(packet(k)+24);}
    ModeFlags switches(){return {at<u32>(kStanding),block(2),block(1-cabinet),true};}
    template<class T>T& at(u32 a){return overlay<T>(m,a);}
    s32& word(u32 a){return at<s32>(a);}
    const PageClass& page_class()const{return kPages[int(way)];}
    u32 page()const{return kPart+page_class().page;}
    RaceSetup& setup(){return at<RaceSetup>(kSetup);}
    Parts& parts(){return *reinterpret_cast<Parts*>(m.at(kParts,1));}
    std::vector<const TuningStep*> courses;std::vector<s32> steps;
    Shop shop(){
        const int car=setup().player_car;const auto& c=at<CarCatalogue>(kCatalogue+32*u32(car));courses.clear();steps.clear();
        for(int k=0;k<c.course_count;++k){courses.push_back(&at<TuningStep>(m.r32(c.courses+8*u32(k))));steps.push_back(word(c.courses+8*u32(k)+4));}
        return {car,courses.data(),steps.data(),c.course_count,&at<DressUp>(c.dress_up),c.dress_up_count,&at<EngineLevel>(c.levels),c.level_count};
    }
    UpgradeWork upgrade(){                                      // which list the page shows
        const auto& c=at<CarCatalogue>(kCatalogue+32*u32(setup().player_car));const u32 rows=kind==1?c.levels:m.r32(c.courses+8*u32(at<UpgradePage>(kShop+12).course));return {parts(),m.r32(kFlags),m.at(rows,4),rows};
    }
    WheelDial wheel_dial{word(kDial+4),2,&at<float>(kUp),&at<float>(kDown)};WheelDial& dial(){return wheel_dial;}
    PartCounterWork counter(){return {at<PartCounter>(kShop+12),dial(),word(kClock),word(kShop+80),word(kShop+48),word(kShop+88),price,word(kBank),pages};}
    float wheel(){return wheel_position(u8(m.r8(kSamples+1)),word(kMiddle));}
    void remember_pedals(){auto& p=at<Pedals>(kPedals);for(u32 k=0;k<3;++k){p.before[k]=p.now[k];p.now[k]=u8(m.r8(kSamples+1+2*k));}}

    void prepare_once(){
        talks.new_pedals=[this]{const u8 raw[3]={u8(m.r8(kSamples+1)),u8(m.r8(kSamples+3)),u8(m.r8(kSamples+5))};start_pedals(at<Pedals>(kPedals),raw);};        // every new screen does it (0C0EF620)
        talks.set_up=[this](int r){set_up_rival(setup(),r,reinterpret_cast<const RivalEntry*>(m.at(0x0c31d8a8,4)),RivalRecords{m.at(kRecords,1)},at<u32>(kFlags));};
        regions={{kSetup,0x4a4,"card and selection"},{0x0c31ce44,0x3c,"card and selection, end"},{kPart+0,0x190,"result part"},{kVisit+80,24,"visit"},{kKept,44,"kept times"},{kSheet,72,"result sheet"},{kShop+12,100,"shop page"},{kDial+4,4,"dial"},{kPedals,12,"pedals"},{kSummary,112,"sections"},
            {kVisit+0x68,0x200,"attack run"},{kWorker,0xf000,"rankings"},{kWin+108,8,"win or lose screen"},{kWin+248,4,"choice"},{kWin+492,4,"updates"},{kWin+504,4,"updates shown"},{kWin+528,8,"course cleared"},{kEnd+12,0,""},{kReplay,1,"replay"},{kStanding,8,"cabinets"},{packet(0),0xc00,"messages"}};
        regions.erase(std::remove_if(regions.begin(),regions.end(),[](const Region& r){return r.size==0;}),regions.end());
        scratch={{kBase,0x9000,"screens"},{0x0c31ce40,4,"screen to resume"},{0x0c380780,0x40,"exceptions"},{0x0cb53400,0x200,"exceptions"},{0x0caadfa0,32,"session"},{0x0c31ffa8,4,"session"},{kChain,64,"cleanup"}};
        prepare();
        const auto off=[&](std::initializer_list<u32> list,u32 result=0){for(u32 a:list)calls.replace(a,-1,result);};
        // noted
        calls.replace(kSound,1);calls.replace({kLook,kStay,kCar,kPutOn,kTakeOff,kLeave},0);for(const auto& p:kPages)calls.replace(p.end,0);calls.replace(kWrite,2);calls.replace(kPlace,-1);cpu.watches.push_back({kPlace,[this](Cpu& c){calls.original.push_back({kPlace,c.r[4],c.fr[4]});}});calls.replace(kSelectScene,2);
        calls.replace({kPlay,kFade,kGroup},1);cpu.watches.push_back({kPublish,[this](Cpu& c){calls.original.push_back({kPublish,c.r[4]});}});
        calls.replace({kHurry,kCloseTalk,kStop,kFreePlay,kRestart},0);calls.replace(kTalkOver,-1);calls.replace({kAnswer,kPay},2);calls.replace({kMeet,kPrepare},3);calls.replace(kConquer,2,kShown);calls.replace(kMore,-1);calls.replace(kSave,3);
        // left out: drawing, memory, sound channels, texts, the coin display, the car in the showroom
        off({0x0c118100,0x0c116360,0x0c1170c0,kEmpty,kSay,kWipe,0x0c059f80,0x0c1d0940,0x0c1416a0,0x0c142fc0,0x0c029040,0x0c0283c0,0x0c028400,0x0c028480,0x0c0284c0,0x0c028500,0x0c028540,0x0c028580,0x0c0285c0,0x0c0286c0,0x0c028720,0x0c0287a0,0x0c1d0880,0x0c1fcc60,0x0c1f6ac0,0x0c1f67e0,0x0c1fbd60,0x0c1f65c0,0x0c078680,0x0c078720,0x0c0c5200,
            0x0c0c6da0,0x0c0c6ca0,0x0c0f0560,0x0c0f0600,0x0c113ee0,0x0c1b8240,0x0c1d5400,0x0c145900,0x0c030760,0x0c055d60,0x0c0c1da0,0x0c0c1dc0,0x0c1db8c0,0x0c0f07c0,0x0c141d00,0x0c141d40,0x0c141d80,0x0c141e40,0x0c077900,0x0c141f40,0x0c156c40,0x0c1b81c0,0x0c202b20,0x0c229420,0x0c229080,
            0x0c114020,0x0c114040,0x0c194ac0,0x0c19a960,0x0c1bbc60,0x0c0ef620,0x0c0f0760,0x0c16db80,0x0c16d440,0x0c16d500,0x0c16de80,0x0c077980,0x0c077c20,0x0c0219a0});
        off({0x0c091460,0x0c187e40,0x0c07dba0,0x0c177900,0x0c0c4f60,0x0c077c80,0x0c113920,0x0c143ba0,0x0c145420,0x0c1b7f80,0x0c0c5420,0x0c0f8340,kShown},kShown);calls.returns(0x0c0f8340,kPanel);off({0x0c0c5ee0},kLabel);off({0x0c04fcc0},kConfiguration);off({0x0c031560},kWorker);off({kOn,0x0c161be0,0x0c16d740,0x0c05a300});off({0x0c160160},1);
        // new objects, told apart by their size
        off({0x0c021960},kShown);cpu.watches.push_back({0x0c021960,[this](Cpu& c){const u32 n=c.r[5];calls.returns(0x0c021960,shop_open&&n>=92&&n<=112?kShop:n==36?kDial:kShown);}});off({0x0c021ee0},kSheet);
        off({0x0c09c200},kDial);cpu.watches.push_back({0x0c09c200,[this](Cpu& c){m.w32(kDial+4,shop_open?c.r[6]:0);}});
        off({kRandom});cpu.watches.push_back({kRandom,[this](Cpu&){calls.returns(kRandom,numbers.next());}});
        cpu.watches.push_back({kGroup,[this](Cpu& c){calls.returns(kGroup,c.r[4]%7);}});
    }
    // The race's whole memory, and the player beside it.
    bool take_over(PhaseRig& t,Way w,int seed){
        way=w;for(u32 a:{kOn,0x0c161be0u,0x0c05a300u,0x0c16d440u,0x0c16d500u})calls.allow(a,w==Way::TwoCabinets);      // the switches which two cabinets show each other
        std::copy(t.m.ram.begin(),t.m.ram.end(),m.ram.begin());m.nothing.clear();m.w32(kMatrixStackHeader,0x00200000);m.w32(kMatrixStackHeader+4,kMatrixStack);m.w32(kMatrixStackHeader+8,kMatrixStack);
        rng.seed(u32(seed)*31+u32(t.race().times)+m.r32(kTimes+40));trail.clear();calls.original.clear();calls.readable.clear();cabinet=w==Way::TwoCabinets?static_cast<LinkedRig&>(t).cabinet:0;
        if(w==Way::TwoCabinets){auto f=switches();if(t.race().outcome==0)f.set(kWonLast);else f.clear(kWonLast);if(t.challenger)f.set(kChallenger);else f.clear(kChallenger);word(0x0c32003c)=integer(0,12);word(0x0c31cb88)=integer(0,12);}       // the race has said so
        std::memset(m.at(kBase,4),0,0x9000);for(u32 o=0;o<0x1000;o+=4)m.w32(kShown+o,kShown);for(u32 o=0;o<0x100;o+=8)for(u32 table:{kLabelTable,kSceneTable,kLeaveTable})m.w32(table+o+4,table==kLabelTable?kWipe:table==kLeaveTable?kLeave:kEmpty);
        m.w32(kLabel,kLabelTable);m.w32(kDial+20,2);m.w32(kDial+28,kUp);m.w32(kDial+32,kDown);lay_out_dial(dial(),0);
        m.w32(kWaiting,0);m.w32(0x0c31de08,kShown);word(kMiddle)=128;      // 0C31DE08: the sound player existsm.w32(kConfiguration+12,rng()&0x3f);
        const u32 context=cpu.call(0x0c221fc0,kStack);scratch.push_back({context&~15u,64,"exceptions"});if(m.r32(context+4)==0)m.w32(context+4,kChain);const u32 owner=m.r32(context+4);if(m.r32(owner+4)==0)m.w32(owner+4,kChain+16);scratch.push_back({owner&~15u,64,"exceptions"});
        // points, parts and records as a player may have them
        const Shop s=shop();auto& p=parts();
        const bool finished=chance(45);p.course=u8(integer(0,s.course_count-1));p.visits=u8(integer(0,2));p.offer=0;for(auto& f:p.fitted)f=0;u32 f=m.r32(kFlags)&~u32(kCourseFinished|kEngineFinished);
        if(finished){f|=kCourseFinished;p.step=u8(integer(0,s.level_count-1));p.fitted[Engine]=u8(chance(20)?63:s.levels[p.step].level-1);if(p.fitted[Engine]==63){p.step=u8(s.level_count-1);f|=kEngineFinished;}for(int k:{0,1,2,3,4,5,6,7})p.fitted[k]=u8(integer(0,3));}
        else{p.step=u8(integer(0,s.steps[p.course]-1));for(int k=0;k<p.step;++k){const auto& part=s.courses[p.course][k];if(part.part==Engine)p.fitted[Engine]=std::max(p.fitted[Engine],u8(part.number));else p.fitted[part.part]=u8(p.course+1);}}
        m.w32(kFlags,f);const s32 goal=finished?s.levels[p.step].points:s.courses[p.course][p.step].points;
        if(chance(80))m.w32(kFlags,m.r32(kFlags)|1);
        word(kBank)=chance(4)?999999999-integer(0,3000):chance(50)?std::max(0,goal-integer(1,4500)):chance(20)?integer(0,2500):std::max(0,goal+integer(-20000,20000));
        if(chance(30)&&finished)p.visits=2;
        if(w==Way::Story){                                      // who else is beaten already; and often this was the first win or the first meeting
            for(int k=0;k<31;++k)if(k!=setup().rival)m.w8(kRecords+u32(k),u8(chance(75)?rng()|16:rng()&15));
            if(chance(50))m.w8(kRecords+u32(setup().rival),t.race().outcome==0?16|integer(0,3):integer(1,3));
        }
        return true;
    }
    template<class A,class B>bool both(const char* what,int n,A&& original,B&& readable){
        const bool ok=compare(what,u64(n),[&]{original();return 0u;},[&]{readable();return 0u;});return calls.same(what,u64(n))&&ok;
    }
    void sega(u32 routine,u32 self){cpu.r[4]=self;cpu.call(routine,kStack);}
    // The part in charge of all screens hears that one is over, and picks the next.
    // Two cabinets are told -1 for "the one after this".
    template<class Next>int scene(const char* what,u32 routine,int now,int leave,Next&& next,bool& same){
        m.w32(kVisit+12,kSceneTable);m.w32(kSceneTable+40,0);m.w32(kSceneTable+44,kLeave);m.w32(kSceneTable+56,0);m.w32(kSceneTable+60,kSelectScene);m.w32(kVisit+32,1);m.w32(kVisit+36,2);m.w32(kVisit+68,kChild);m.w32(kChild+16,u32(now));m.w8(kChild+28,1);int to=now;
        same=both(what,now,[&]{sega(routine,kVisit);},[&]{to=next(now);if(to==leave)calls.made(kLeave);else calls.made(kSelectScene,kVisit,way==Way::TwoCabinets&&((to==now+1&&now!=7)||(now==10&&to==11&&!m.r8(kVisit+92)))?-1:to);});return to;
    }
    bool result(int number);bool after_story(int outcome);bool after_challenge(int outcome);bool records(int outcome);
    bool hand_over(PhaseRig& t);bool run(PhaseRig& t,Way w,int seed);
};
void Pages::sound(int s){a.calls.made(kSound,s);}
ShopEvent Pages::shop(){
    if(a.kind==2){const float w=a.wheel();const bool yes=pressed(a.at<Pedals>(kPedals),1)||a.confirm;a.remember_pedals();auto c=a.counter();return update_part_counter(c,w,yes);}
    auto& p=a.at<UpgradePage>(kShop+12);const auto w=a.upgrade();return a.kind==1?update_engine_page(p,w,a.label):update_step_page(p,w,a.label);
}
void Pages::fit_step(){fit_tuning_step(a.parts(),a.shop(),a.at<u32>(kFlags));++totals.fitted;}
void Pages::raise_engine(){idas3::raise_engine(a.parts(),a.shop(),a.at<u32>(kFlags));++totals.raised;}
void Pages::buy_part(){buy_dress_up(a.parts(),a.shop(),a.word(kBank));++totals.bought;}
void Pages::next_part(){show_next_dress_up(a.parts(),a.shop());}
void Pages::show_part(bool on){a.calls.made(on?kPutOn:kTakeOff);}void Pages::look_at_part(){a.calls.made(kLook);}void Pages::stay(){a.calls.made(kStay);}void Pages::look_at_car(){a.calls.made(kCar);}void Pages::leave(){a.calls.made(a.page_class().end);}

// ---- The race hands over its result -------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool AfterRig::hand_over(PhaseRig& t){
    const auto& r=t.race();const float gap=t.distance();m.w32(kPart+76,kVisit);m.w32(kVisit+88,kKept);          // Bunta's races are driven in the story's part
    const auto original=[&](u32 routine){auto& c=cpu.r;c[4]=kPart;c[5]=u32(r.outcome);c[6]=kTimes;cpu.fr[4]=as_bits(gap);cpu.call(routine,kStack);};const auto& times=at<RaceTimes>(kTimes);
    if(way==Way::Attack){
        m.w32(kPart+80,kVisit);m.w32(kVisit+80,kKept);
        const PersonalRecords personal{&word(kBest),&word(kNight),reinterpret_cast<s32(*)[3]>(m.at(kLines,4))};
        return both("attack handed over",0,[&]{original(0x0c07cc60);},[&]{at<RaceTimes>(kKept)=times;at<AttackRun>(kVisit+80).outcome=r.outcome;compare_sections(at<SectionComparison>(kSummary),times,r.outcome,setup(),personal);});
    }
    if(way==Way::TwoCabinets){
        const auto& link=*t.link;m.w32(kPart+80,kVisit);calls.allow(0x0c16d740,true);
        const bool same=both("result handed over",1,[&]{original(0x0c08bfa0);},[&]{
            keep_result(at<RaceOutcome>(kVisit+80),at<RaceTimes>(kKept),r.outcome,gap,times);
            const LinkedPlayer p{&word(0x0c31c9c8),word(0x0c31c9e8),word(kBank),word(0x0c31c9ac),at<PlayerRecord>(0x0c31cb6c),word(0x0c31cb8c),m.r32(kSetup)==2,&word(kBest),&word(kNight)};
            share_standing(block(2),p);after_linked_race(block(2),link.host);});
        calls.allow(0x0c16d740,false);return same;
    }
    return both("result handed over",0,[&]{original(0x0c090ac0);},[&]{keep_result(at<RaceOutcome>(kVisit+80),at<RaceTimes>(kKept),r.outcome,gap,times);});
}
// ---- The result page, from its opening to its end ---------------------------------------------------------------------------------------------------------------------------------------------------------
bool AfterRig::result(int number){
    const u32 a=page();const auto& cls=page_class();const bool attack=way==Way::Attack;m.w32(kPart+cls.above,kVisit);m.w32(a+304,cls.methods);for(u32 o:{8u,252u,256u,260u,264u,268u,272u,276u,280u,284u,288u,292u,296u,300u})m.w32(a+o,rng());
    numbers.list.clear();for(int k=0;k<60;++k)numbers.list.push_back(rng()>>17);const bool card=m.r32(kFlags)&kHasCard;const s32 bank=word(kBank);
    const int outcome=attack?at<AttackRun>(kVisit+80).outcome:word(kVisit+80);const float gap=m.rf(kVisit+84);auto& s=setup();const auto& times=at<RaceTimes>(kKept);auto& order=at<u8[36]>(kOrder);
    const PersonalRecords personal{&word(kBest),&word(kNight),reinterpret_cast<s32(*)[3]>(m.at(kLines,4))};auto& cars=at<CourseRecords>(kWorker+8+u32(s.course)*5920+u32(s.direction)*2960+u32(s.wet)*1480+740);
    shop_open=true;kind=-1;for(u32 k=0;k<3;++k)m.w16(kSamples+2*k,rng()&0xffff);      // the player may hold the pedals already
    const auto readable=[&]{
        numbers.at=0;m.w32(a,0);m.w32(a+4,0);for(u32 o=0;o<72;o+=4)if(o!=56)m.w32(kSheet+o,0);m.w8(kSheet+56,0);
        m.w32(a+256,kShown);m.w32(a+260,kShown);m.w32(a+264,kShown);m.w32(a+268,kShown);m.w32(a+252,kSheet);
        auto& points=at<RacePoints>(kSheet+32);
        if(attack){
            const AttackPrizes prizes{reinterpret_cast<const s32(*)[2][2]>(m.at(0x0c2a1194,4)),&word(0x0c2a1224)};
            m.w32(kSheet+32,1);attack_points(at<AttackPoints>(kSheet),at<AttackRun>(kVisit+80),times,s,at<Player>(kPlayer),parts(),cars,personal,prizes);
        }else{
            fill_section_times(at<SectionTimes>(kSheet),word(kSheet+60),times,s.course,outcome,gap,way==Way::TwoCabinets);
            const PointTables story{reinterpret_cast<const s32(*)[4]>(m.at(0x0c2a0f5c,4)),&at<float>(0x0c2a114c),&word(0x0c2a1170),nullptr,nullptr},bunta{nullptr,&at<float>(0x0c28fd90),&word(0x0c28fdb0),&word(0x0c28fd78),&word(0x0c28fd84)};
            if(way==Way::Story)story_points(points,story,s,outcome,gap,RivalRecords{m.at(kRecords,1)},bank);
            else if(way==Way::Challenge)bunta_points(points,bunta,s,outcome,gap,&word(kLevels),bank);
            else {auto f=switches();versus_points(points,{f.on(kWonLast),f.on(kChallenger),word(0x0c31cb88),word(0x0c32003c),kStreakLimits[m.r32(kConfiguration+12)>>8&7]},outcome,gap,bank);}
        }
        const Banked b=bank_points(at<ShownPoints>(kSheet+52),word(kSheet+48),m.r8(kSheet+56),word(kBank));m.w32(a+8,u32(b.earned));m.w32(a+276,u32(b.points_before));
        const Shop list=shop();const auto o=choose_offer(parts(),list,word(kBank),at<u32>(kFlags),numbers);kind=int(o.offer);m.w32(a+272,0);m.w32(a+284,u32(o.goal));m.w32(a+280,0);m.w8(a+288,0);m.w32(a+296,0);if(card)m.w8(a+300,(m.r32(kFlags)&kCourseFinished)!=0);
        if(kind>=0){
            m.w32(a+272,kShop);m.w32(a+292,u32(kind));const u32 catalogue=kCatalogue+32*u32(list.car);
            const int offer=parts().offer;const auto& c=at<CarCatalogue>(catalogue);
            if(kind==2){
                m.w32(kSheet+68,1);price=list.dress_up[offer].cost;auto w=counter();open_part_counter(w);{const u8 raw[3]={u8(m.r8(kSamples+1)),u8(m.r8(kSamples+3)),u8(m.r8(kSamples+5))};start_pedals(at<Pedals>(kPedals),raw);}label.name(250,list.dress_up[offer].name);
                // and what this page keeps besides: car, courses, pictures, texts and the part
                m.w32(kShop+20,u32(list.car));m.w32(kShop+24,u32(list.course_count));m.w32(kShop+28,parts().course);m.w32(kShop+36,1);for(u32 at:{52u,56u,60u})m.w32(kShop+at,kShown);m.w32(kShop+64,kDial);m.w32(kShop+72,c.dress_up+24*u32(offer));m.w32(kShop+76,kLabel);m.w32(kShop+84,u32(offer));
            }else{
                auto& p=at<UpgradePage>(kShop+12);p.course=parts().course;p.font=kShown;p.label=kLabel;const auto w=upgrade();if(kind==1)open_engine_page(p,w,list,word(kBank),m.r32(c.courses+8*u32(p.course)));else open_step_page(p,w,list,word(kBank));}
        }
        if(result_has_music(s.game_mode,m.r32(kFlags)))calls.made(kPlay,2);
        if(attack)m.w32(kPart+392,u32(keep_sections(order,s,personal,times.goal,outcome,card)));
    };
    const auto original=[&]{
        numbers.at=0;sega(cls.open,attack?kPart:a);
    };
    // Addresses of pictures and texts are the same for both, but only the original writes them: they are laid down first.
    if(attack){m.w32(kPart+396,kShown);}
    if(!both("result page opens",number,original,readable))return false;
    ++totals.offers[kind+1];totals.lost_points+=m.r8(kSheet+56);totals.capped+=word(kBank)==999999999;trail+=" +"+std::to_string(word(a+8))+(kind<0?"":kind==0?" step":kind==1?" engine":" part");
    const u32 after=m.r32(kBank);const s32 earned=word(a+8),before=word(a+276),goal=word(a+284);const bool has_shop=kind>=0;const int press=pick({0,0,1,4});int side=pick({128,40,210});const int bought=totals.bought;
    for(int n=0;n<4000;++n){
        const int phase=word(a+4);if(chance(2))side=integer(0,255);m.w16(kSamples,u32(side)<<8);m.w16(kSamples+2,u32(chance(press)?integer(60,255):integer(0,60))<<8);const int brake=integer(0,255);m.w16(kSamples+4,u32(brake)<<8);
        confirm=chance(press);const u8 buttons=u8((confirm?0x80:0)|(chance(3)?0x10:0));m.w8(kStart,buttons);bool over=false;
        if(!both("result page",number*10000+n,[&]{sega(cls.update,attack?kPart:a);},[&]{
            ResultWork w{{word(a),word(a+4),earned,before,goal,word(a+280),*m.at(a+288,1),word(a+296),*m.at(a+300,1)},at<ShownPoints>(kSheet+52),word(kBank),m.r32(kFlags),has_shop,parts(),pages};
            update_result_screen(w,confirm);
            if(attack){const auto answer=answer_keep_sections(KeepSections(m.r32(kPart+392)),brake,buttons);if(word(a+4)>2)finish_keep_sections(order,answer,s);m.w32(kPart+392,word(a+4)>2?0:u32(answer));}
            over=!calls.readable.empty()&&calls.readable.back()[0]==cls.end;})){std::printf("  in phase %d, offer %d\n",phase,kind);return false;}
        ++totals.updates;if(over){totals.declined+=kind==2&&bought==totals.bought;if(kind!=2&&u32(word(kBank))!=after)std::puts("the points changed without a purchase");return true;}
    }
    std::puts("the result page did not end");return false;
}
// ---- Afterwards ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool AfterRig::after_story(int outcome){
    const bool won=outcome==0;for(u32 o=0;o<0x400;o+=4){m.w32(kWin+o,kShown);m.w32(kPanel+o,kShown);}shop_open=false;++(won?totals.won:totals.lost);
    auto& screen=at<AfterRaceInMemory>(kWin);screen.methods=kLeaveTable;screen.visit=kVisit;screen.panel=kPanel;screen.dial.at=kDial;m.w32(kDial+4,0);const int rival=setup().rival,course=setup().course;
    m.w8(kVisit+92,1);m.w32(kVisit+96,0);const bool allowed=chance(85);m.w32(kConfiguration+12,u32(allowed)<<5);talks.free=chance(30);calls.returns(kFreePlay,talks.free);
    screen.screen.rival=rival;m.w32(kWin+528,0);screen.conquered_updates=0;screen.waited=0;screen.shown=0;
    const auto work=[&]{return AfterRaceWork{screen.screen,screen.choice,screen.waited,screen.shown,dial(),word(kClock),*m.at(kVisit+92,1),at<NextAction>(kVisit+96),*m.at(kSession+43,1),at<u32>(kFlags),word(kMusic),*m.at(kReplay,1),u8(m.r8(0x0c31ce3c)),screen.conquered,screen.conquered_updates,outcome,course,allowed,
        m.r32(kWaiting)==1||m.r32(kWaiting)==2,m.r32(0x0c31ca30)!=0,RivalRecords{m.at(kRecords,1)},talks};};
    const char* what=won?"won":"lost";lay_out_dial(dial(),0);calls.allow(0x0c0ef620,true);calls.allow(0x0c0f0760,true);struct Again{CallLog& c;~Again(){c.allow(0x0c0f0760,false);c.allow(0x0c0ef620,false);}} again{calls};
    const bool opened=both(what,0,[&]{sega(won?0x0c0f1a40:0x0c0f0b40,kWin);},[&]{auto w=work();if(won)open_won_screen(w,&word(0x0c31c9ec));else open_lost_screen(w,&word(0x0c312a58));});if(!opened)return false;
    totals.cleared+=won&&screen.conquered;const int hurry=pick({0,3,20}),coins=pick({0,2,10}),slow=pick({5,30});const float side=real(0,1);
    for(int n=1;n<4000;++n){
        screen.wheel=chance(90)?side:real(-0.1f,1.1f);screen.confirm=chance(hurry);m.w8(kStart,chance(hurry)?0x80:0);const bool over=chance(slow),gone=chance(slow),more=chance(50);calls.returns(kTalkOver,over);m.w32(kPanel+20,gone?8:7);calls.returns(kMore,more?1:0);talks.paid=chance(coins);calls.returns(kPay,talks.paid);
        const AfterRaceInput in{screen.wheel,screen.confirm!=0,(m.r8(kStart)&0x80)!=0,over,gone,more};bool left=false;
        if(!both(what,n,[&]{sega(won?0x0c0f2240:0x0c0f12a0,kWin);},[&]{auto w=work();if(won)update_won_screen(w,in);else update_lost_screen(w,in);left=!calls.readable.empty()&&calls.readable.back()[0]==kLeave;}))return false;
        ++totals.updates;if(left){totals.again+=m.r8(kVisit+92)!=0;return true;}
    }
    std::puts("the win or lose screen did not end");return false;
}
bool AfterRig::after_challenge(int outcome){
    const bool won=outcome==0;++(won?totals.won:totals.lost);const int course=setup().course;auto* levels=&word(kLevels);for(u32 o=0;o<0x400;o+=4)m.w32(kWin+o,kShown);m.w32(kWin+80,kShown);
    const u32 routine=won?0x0c182760:0x0c182a60;
    if(!both("Bunta talks",0,[&]{sega(routine,kWin);},[&]{calls.made(kPrepare,kShown,won?bunta_talk_after_win(course,levels):bunta_talk_after_loss(course,levels),course);calls.made(kPlay,won?34:35);}))return false;
    auto& end=at<ChallengeEnd>(kWin+108);end.phase=0;m.w32(kWin+12,kLeaveTable);
    for(int n=0;n<4000;++n){
        const bool over=chance(5),gone=chance(5),press=chance(5);calls.returns(kTalkOver,over);m.w32(kShown+20,gone?8:7);m.w8(kStart,press?0x80:0);bool left=false;
        if(!both("Bunta's end",n,[&]{sega(0x0c182840,kWin);},[&]{update_challenge_end(end,press,over,gone,talks);left=!calls.readable.empty()&&calls.readable.back()[0]==kLeave;}))return false;
        ++totals.updates;if(left)return true;
    }
    return false;
}
bool AfterRig::run(PhaseRig& t,Way w,int seed){
    take_over(t,w,seed);const int number=totals.races++;const bool card=m.r32(kFlags)&kHasCard;auto& run=at<AttackRun>(kVisit+80);bool same=true;
    try{
        auto& s=setup();const auto& times=at<RaceTimes>(kKept);auto& table=at<CourseRecords>(kWorker+8+u32(s.course)*5920+u32(s.direction)*2960+u32(s.wet)*1480+740);
        const PersonalRecords personal{&word(kBest),&word(kNight),reinterpret_cast<s32(*)[3]>(m.at(kLines,4))};
        if(way==Way::Attack){                                   // rankings around the time that was driven
            const int goal=word(kTimes+40);for(int k=0;k<36;++k)*m.at(kOrder+u32(k),1)=u8(k);std::shuffle(m.at(kOrder,1),m.at(kOrder,1)+36,rng);int time=goal+integer(-12,3)*400;
            for(auto& r:table.best){r={time,integer(0,3),u32(integer(0,34))<<26|u32(integer(0,3))<<16,u32(integer(0,1))};time+=integer(0,8)*100;}for(auto& r:table.by_car)r.time=goal+integer(-2000,2000);
            for(u32 k=0;k<36;++k)word(kBest+4*k)=chance(25)?0:goal+integer(-9,9)*400;for(u32 k=0;k<108;++k)word(kLines+4*k)=integer(0,300000);m.w32(kKey,rng());auto& p=at<Player>(kPlayer);p.letters=integer(1,5);for(auto& l:p.letter)l=integer(0,60);
        }
        if(!hand_over(t))return false;
        const int outcome=way==Way::Attack?run.outcome:word(kVisit+80);
        if(way==Way::Story||way==Way::Challenge){
            const bool story=way==Way::Story;int now=3;const int leave=story?18:10;
            for(int n=0;n<20&&now!=leave;++n){
                if(now==5&&!result(number))return false;
                if(now==6||now==7){if(!(story?after_story(outcome):after_challenge(outcome)))return false;}
                now=scene("next scene",story?0x0c08e400:0x0c185c60,now,leave,[&](int k){return story?int(next_scene(Scene(k),outcome,m.r8(kVisit+92)!=0,NextAction(m.r32(kVisit+96)),card)):int(next_bunta_scene(BuntaScene(k),outcome,card));},same);if(!same)return false;
                trail+=" >"+std::to_string(now);if(now==0||now==2)break;      // the player goes on: another race
            }
        }else if(way==Way::Attack){
            AttackScreen now=AttackScreen::Race;run.again=0;const bool may=chance(50);
            for(int n=0;n<20&&now!=AttackScreen::Leave&&now!=AttackScreen::Select;++n){
                if(now==AttackScreen::Result&&!result(number))return false;
                if(now==AttackScreen::Check){m.w32(kPart+80,kVisit);m.w32(kPart+12,kLabelTable);if(!both("check of the records",0,[&]{sega(0x0c07e300,kPart);},[&]{check_records(run,times,s,at<Player>(kPlayer),int(m.r32(kKey)),card,table,personal);}))return false;totals.records+=run.in_top_ten||run.best_for_car||run.personal_best;}
                if(now==AttackScreen::Register){++totals.registered;if(!both("the time is registered",0,[&]{sega(0x0c07e7e0,kPart);},[&]{Registration r{run,times,s,at<Player>(kPlayer),card,table,personal,reinterpret_cast<const s32(*)[10]>(m.at(0x0c261648,4)),word(kPasswordTime),saves};register_time(r);}))return false;}
                if(now==AttackScreen::Continue)run.again=u8(chance(50));m.w32(kConfiguration+12,may?32:0);
                now=AttackScreen(scene("next screen",0x0c07ab60,int(now),15,[&](int k){if(k==11&&run.again)calls.made(kRestart);return int(next_attack_screen(AttackScreen(k),run,s,times,&word(0x0c246cc4),card,may));},same));if(!same)return false;trail+=" >"+std::to_string(int(now));
            }
        }else{
            m.w32(kConfiguration+12,u32(integer(0,7))<<8|(chance(50)?32:0));m.w8(kVisit+92,chance(50));int now=5;
            for(int n=0;n<20&&now!=13&&now!=0;++n){
                if(now==7&&!result(number))return false;
                auto f=switches();VersusGame g{f,at<PlayerRecord>(0x0c31cb6c),kStreakLimits[m.r32(kConfiguration+12)>>8&7],(m.r32(kConfiguration+12)&32)!=0,m.r8(kVisit+92)!=0};
                now=scene("next screen",0x0c089140,now,13,[&](int k){if(k==10&&g.paid)calls.made(kRestart);return int(next_versus_screen(VersusScreen(k),g));},same);if(!same)return false;trail+=" >"+std::to_string(now);
            }
        }
    }catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",cpu.where,f.what());return false;}
    return true;
}
}   // namespace after
static after::AfterRig a;static std::vector<Region> places;
// The same result for forty players.
bool all_after(PhaseRig& t,after::Way way,int seed){
    for(int again=0;again<40;++again){
        a.scratch=places;const bool same=a.run(t,way,seed*1000+again);
        if(!same||again<2)std::printf("  after it %s:%s\n",same?"THE SAME":"DIFFERENT",a.trail.c_str());if(!same)return false;
    }
    return true;
}
void sum(){
    const auto& n=after::totals;std::printf("total %d results, %d updates THE SAME | nothing offered %d, step %d, engine %d, part %d | steps fitted %d, engines raised %d, parts bought %d, declined %d | points lost %d, most points %d | won %d, lost %d, course cleared %d, raced on %d | records %d, registered %d\n",n.races,n.updates,n.offers[0],n.offers[1],n.offers[2],n.offers[3],
        n.fitted,n.raised,n.bought,n.declined,n.lost_points,n.capped,n.won,n.lost,n.cleared,n.again,n.records,n.registered);
}
int main(int argc,char** v){
    if(argc<5)return 2;
    use_sh4_float_mode();if(!a.m.load_image(v[1]))return 2;a.prepare_once();places=a.scratch;
    if(argc>7){after_linked=[](LinkedRig& t,int seed){return all_after(t,after::Way::TwoCabinets,seed);};const int result=linked_main(argc,v);if(!result)sum();return result;}        // two cabinets
    static PhaseRig t;if(!t.m.load_image(v[1]))return 2;prepare_phases(t);
    const int cd=std::atoi(v[3]);const bool both=v[4][0]=='f';const u32 seed=argc>5?u32(std::atoi(v[5])):1;const int part=argc>6?std::atoi(v[6]):-1;
    std::vector<Entry> list;
    for(int r=0;r<31;++r){const u32 e=0x0c31d8a8+32*u32(r);if(int(t.m.r32(e+12)*2+t.m.r32(e+4))==cd)for(int wet=0;wet<(cd<16?2:1);++wet)list.push_back({r,int(t.m.r32(e+8)),0,wet,r==26});}
    for(int level:{0,15})list.push_back({31,int(t.m.r32(0x0c31d8a8+32*(level>10?30:13)+8)),level,0,0});for(int wet=0;wet<2;++wet)list.push_back({-1,0,0,cd<16?wet:0,0});
    int number=0;
    for(const Entry& e:list){
        if(part>=0&&number++%3!=part)continue;
        if(!one_race(t,v[2],cd,both,seed,e))return 1;
        if(!t.m.r8(kRace+28))continue;
        if(!all_after(t,e.opponent<0?after::Way::Attack:e.opponent==31?after::Way::Challenge:after::Way::Story,int(seed)))return 1;
    }
    sum();
}
