#include "session.h"

namespace idas3 {
namespace {
// What each step waits for. The numbers are the original's; not all procedures use them for quite the same thing.
enum Step : std::int32_t {
    kBegin=0,kOther=1,kLooking=2,kShutter=3,kEjecting=4,kTakingIn=6,kReading=7,kNewCard=7,kWriting=8,kReadingBack=9,kPrintedLine=10,kLookingAgain=10,
    kCompare=11,kLastWrite=12,kPrinting=13,kClosing=14,kFound=15,kStars=16,kNextStar=17,kPrintingStars=18,kDone=19,kFailed=20
};
constexpr int kTwoSeconds=120,kThreeSeconds=180,kNewCardUses=51;

bool inside(const CardJob& j){const CardPlace p=j.reader.card();return p==CardPlace::Inside||p==CardPlace::Other;}
void save_player(CardJob& j){j.data.pack();j.data.scramble();}
void find_star_place(CardJob& j){j.desk.print_row=j.player.stars_printed/10;j.desk.print_column=j.player.stars_printed%10;}
}   // namespace

// ---- Reading --------------------------------------------------------------------------------------------------------------------------

bool take_card(CardJob& j){
    CardDesk& d=j.desk;CardReader& r=j.reader;
    r.update();
    switch(d.step){
    case kBegin:
        if(r.busy()){if(!r.failed())return false;r.forget_fault();}
        r.cancel();d.step=kLooking;break;
    case kLooking:if(!r.busy()){r.look();d.step=kFound;}break;
    case kFound:if(!r.busy()){r.take_in();d.step=kTakingIn;}break;
    case kOther:case kTakingIn:if(!r.busy())d.step=kDone;break;
    case kDone:return true;
    }
    return false;
}

bool read_card_data(CardJob& j){
    CardDesk& d=j.desk;CardReader& r=j.reader;
    r.update();
    switch(d.step){
    case kBegin:if(!r.busy()){r.cancel();d.step=kLooking;}break;
    case kFound:if(!r.busy()){r.reset_shutter();d.step=kLooking;}break;
    case kLooking:if(!r.busy()){r.close_shutter();d.step=kShutter;}break;
    case kShutter:
        if(r.busy())break;
        if(r.read()){d.step=kReading;break;}
        r.forget_fault();r.open_shutter();return true;
    case kReading:{
        if(r.busy())break;
        bool known=false;
        for(int version=1;version<=3&&!known;++version)known=j.data.load(version);
        if(!known){d.error=kWrongCard;break;}
        for(int version=1;version<=3;++version)if(j.data.load(version))j.data.use(version);
        r.close_shutter();d.step=kClosing;break;
    }
    case kClosing:if(!r.busy())d.step=kDone;break;
    case kDone:return true;
    }
    return false;
}

bool give_card_back(CardJob& j,bool report_missing){
    CardDesk& d=j.desk;CardReader& r=j.reader;
    r.update();
    switch(d.step){
    case kBegin:if(!r.busy()){r.look();d.step=kLooking;}break;
    case kLooking:if(!r.busy()){r.open_shutter();d.step=kShutter;}break;
    case kShutter:
        if(r.busy())break;
        if(!inside(j)){d.step=kDone;break;}
        r.eject();d.step=kEjecting;
        if(report_missing)d.error=kReaderError;
        break;
    case kEjecting:if(!r.busy()){r.forget_fault();d.step=kDone;}break;
    case kDone:return true;
    }
    return false;
}

bool go_on_without_card(CardJob& j,bool open){
    CardDesk& d=j.desk;CardReader& r=j.reader;
    r.update();
    switch(d.step){
    case kBegin:if(!r.busy()){r.look();d.step=kLooking;}break;
    case kLooking:if(!r.busy()){if(open)r.open_shutter();else r.close_shutter();d.step=kShutter;}break;
    case kShutter:if(!r.busy())d.step=kDone;break;
    case kDone:return true;
    }
    return false;
}

// The machine counts games down. A card that reaches zero is not refused: a new one has to be bought, or the game is not saved.
CardStart use_card_once(PlayerData& p){
    constexpr std::uint32_t kCardInUse=1;
    if(p.renewal==2){p.flags|=kCardInUse;return CardStart::TakeOver;}
    if(p.uses_left>0){p.flags|=kCardInUse;--p.uses_left;return CardStart::Normal;}
    p.flags|=kCardInUse|kNotSaved;p.renewal=1;
    return CardStart::Replace;
}

// ---- New cards ------------------------------------------------------------------------------------------------------------------------

bool first_save(CardJob& j){
    CardDesk& d=j.desk;CardReader& r=j.reader;
    r.update();
    switch(d.step){
    case kBegin:if(!r.busy()){r.look();d.step=kLooking;}break;
    case kLooking:if(!r.busy()){r.close_shutter();d.step=kShutter;}break;
    case kShutter:if(!r.busy()){r.new_card();d.step=kNewCard;}break;
    case kNewCard:if(!r.busy())d.step=kDone;break;
    case kDone:return true;
    }
    return false;
}

namespace {
// The old card is saved once more, now marked as replaced, crossed out and given back. Two seconds later a new one is taken from the stack.
void swap_cards(CardJob& j,bool reset_wait){
    CardDesk& d=j.desk;CardReader& r=j.reader;
    if(r.busy())return;
    switch(d.step){
    case kBegin:save_player(j);r.write();d.step=kWriting;break;
    case kWriting:r.cross_out();d.step=kPrintedLine;break;
    case kPrintedLine:r.open_shutter();d.step=kShutter;break;
    case kShutter:r.eject();d.step=kEjecting;break;
    case kEjecting:if(d.waited++>kTwoSeconds){r.close_shutter();d.step=kClosing;if(reset_wait)d.waited=0;}break;
    case kClosing:r.new_card();d.step=kNewCard;break;
    }
}
bool swapping(int step){return step==kBegin||step==kWriting||step==kPrintedLine||step==kShutter||step==kEjecting||step==kClosing;}

// Stars are printed one, two or four at a time, two prints in one pass if they are not single ones.
bool more_in_this_pass(CardJob& j){
    CardDesk& d=j.desk;
    if(j.player.more_stars!=1||d.star_slot>1||d.single_star!=0)return false;
    d.star_step=0;d.step=kStars;j.player.stars_printed+=d.stars_at_once;
    return true;
}
}   // namespace

bool replace_card(CardJob& j){
    CardDesk& d=j.desk;CardReader& r=j.reader;PlayerData& p=j.player;
    r.update();
    if(d.step==kBegin&&!r.busy())p.stars_printed=0;         // all the stars go on the new card again
    if(swapping(d.step)){swap_cards(j,false);return false;}
    switch(d.step){
    case kNewCard:
        if(r.busy())break;
        p.flags&=~(kRetired|kNotSaved);p.uses_left=kNewCardUses;
        save_player(j);r.print_front();d.step=kPrinting;break;
    case kPrinting:if(!r.busy()){p.flags&=~kBlankFront;r.write();d.step=kLastWrite;}break;
    case kLastWrite:if(!r.busy()){d.step=kStars;d.star_step=0;d.star_slot=0;find_star_place(j);}break;
    case kStars:if(j.data.prepare_star())d.step=kNextStar;break;
    case kNextStar:if(!more_in_this_pass(j))d.step=kPrintingStars;break;
    case kPrintingStars:
        if(r.busy())break;
        r.print_stars();
        if(p.more_stars==1){d.star_step=0;d.step=kStars;d.star_slot=0;find_star_place(j);}
        else d.step=kDone;
        break;
    case kDone:return true;
    }
    return false;
}

// For a card of an earlier version. Its new number of uses was worked out when it was read, and it has no stars yet.
// kBlankFront stays set here, so the front of the card is printed a second time after the game.
bool replace_old_version(CardJob& j){
    CardDesk& d=j.desk;CardReader& r=j.reader;PlayerData& p=j.player;
    r.update();
    if(swapping(d.step)){swap_cards(j,true);return false;}
    switch(d.step){
    case kNewCard:if(!r.busy()){p.flags&=~(kRetired|kNotSaved);save_player(j);r.print_front();d.step=kPrinting;}break;
    case kPrinting:if(!r.busy()){r.write();d.step=kLastWrite;}break;
    case kLastWrite:if(!r.busy())d.step=kDone;break;
    case kDone:return d.waited++>kThreeSeconds;
    }
    return false;
}

// (?) Ends one card and begins the next on the same piece of plastic. The screen that checks a card before it is replaced does this.
bool renew_in_place(CardJob& j){
    CardDesk& d=j.desk;CardReader& r=j.reader;PlayerData& p=j.player;
    r.update();
    switch(d.step){
    case kBegin:if(!r.busy()){save_player(j);r.write();d.step=kNewCard;}break;
    case kNewCard:if(!r.busy()){p.flags&=~(kRetired|kNotSaved);p.uses_left=kNewCardUses;save_player(j);d.step=kPrinting;}break;
    case kPrinting:if(!r.busy()){p.flags&=~kBlankFront;r.write();d.step=kLastWrite;}break;
    case kLastWrite:if(!r.busy())d.step=kDone;break;
    case kDone:return true;
    }
    return false;
}

// ---- After the game -------------------------------------------------------------------------------------------------------------------

bool finish_game(CardJob& j,bool blank_front){
    CardDesk& d=j.desk;CardReader& r=j.reader;PlayerData& p=j.player;
    const auto let_go=[&]{r.open_shutter();d.step=kShutter;};
    const auto first_star=[&]{d.step=kStars;d.star_step=0;d.star_slot=0;d.single_star=1;find_star_place(j);};
    r.update();
    switch(d.step){
    case kBegin:if(!r.busy()){r.look();d.step=kLooking;}break;
    case kLooking:
        if(r.busy())break;
        if(r.shutter()==Shutter::Open){d.error=kShutterOpen;break;}
        if(r.empty()||(p.flags&kNotSaved)){let_go();break;}
        if(blank_front){
            j.data.pack();r.print_front();r.print_courses();
            d.star_row=d.star_column=0;first_star();
        }else{                                              // is it still the same card?
            j.data.remember();r.read();d.star_step=0;d.step=kReadingBack;
        }
        break;
    case kReadingBack:d.step=kCompare;break;
    case kCompare:
        if(r.busy())break;
        if(!j.data.unchanged()){d.error=kWrongCard;break;}
        r.print_courses();first_star();break;
    case kStars:if(j.data.prepare_star())d.step=kNextStar;break;
    case kNextStar:if(!more_in_this_pass(j))d.step=kPrintingStars;break;
    case kPrintingStars:
        if(r.busy())break;
        r.print_stars();
        if(p.more_stars==1){d.star_step=0;d.step=kStars;d.star_slot=0;find_star_place(j);}
        else d.step=kLookingAgain;
        break;
    // Saving comes last, so that the card also knows which stars are on it.
    case kLookingAgain:if(!r.busy()){r.look();d.step=kFound;}break;
    case kFound:
        if(r.busy())break;
        if(inside(j)){save_player(j);r.write();d.step=kWriting;}
        else let_go();
        break;
    case kWriting:if(!r.busy())let_go();break;
    case kShutter:if(!r.busy()){r.eject();d.step=kEjecting;}break;
    case kEjecting:if(!r.busy())d.step=kDone;break;
    case kDone:return true;
    }
    return false;
}

bool finish_without_saving(CardJob& j){
    CardDesk& d=j.desk;CardReader& r=j.reader;
    r.update();
    switch(d.step){
    case kBegin:if(!r.busy()){r.look();d.step=kLooking;}break;
    case kLooking:if(!r.busy()){r.open_shutter();d.step=kShutter;}break;
    case kShutter:if(!r.busy()){if(r.empty())d.step=kDone;else{r.eject();d.step=kEjecting;}}break;
    case kEjecting:if(!r.busy())d.step=kDone;break;
    case kDone:return true;
    }
    return false;
}

// ---- Messages -------------------------------------------------------------------------------------------------------------------------

// The twelve texts, in order: 0 error while reading, 1 error while saving, 2 card jam, 3 printing error, 4 shutter error, 5 a problem with the
// reader, 6 the reader does not answer, 7 serial port error, 8 this card cannot be used, 9 card jam, ejecting, 10 and 11 the same as 5.
CardMessage card_message(CardDesk& d,const ReaderState& r){
    CardMessage m{-1,Problem::None};
    const auto fail=[&]{d.failed_step=d.step;d.step=kFailed;};
    if(r.failed){
        switch(r.fault){
        case ReaderFault::Write:m={1,Problem::Save};break;
        case ReaderFault::Stuck:m={2,Problem::Jam};break;
        case ReaderFault::Print:m={3,Problem::Print};break;
        case ReaderFault::ShutterFault:m={4,Problem::Shutter};break;
        case ReaderFault::Unknown:m={5,Problem::Reader};break;
        default:
            if(r.fault>=ReaderFault::Read&&r.fault<=ReaderFault::ReadTracks23)m={0,Problem::Read};
            else if(!r.answers||r.controller_failed)m={6,Problem::NoAnswer};
            else if(r.no_stock)m.problem=Problem::NoNewCards;                      // no message for this
            else if(r.line_error)m={7,Problem::Line};
            else m.problem=Problem::Other;
        }
        if(d.step!=kFailed)fail();
    }
    const auto also=[&](int message,Problem problem){if(m.message<0)m.message=message;if(problem!=Problem::None){m.problem=problem;fail();}};
    if(d.error&kWrongCard)also(8,Problem::WrongCard);
    else if(d.error&kNoCard)also(9,Problem::Jam);
    else if(d.error&kReaderError)also(10,Problem::None);
    else if(d.error&kShutterOpen)also(11,Problem::Shutter);
    return m;
}

// ---- The screen that returns the card -------------------------------------------------------------------------------------------------

namespace {
constexpr int kRetries=5,kOneSecond=60,kFiveSeconds=300,kAlarmEvery=20;

struct Returning {
    ReturnScreen& s;CardJob& j;Problem& problem;ReturnHelp& help;bool confirm;
    CardReader& r=j.reader;
    void go_to(int step){j.desk.step=step;j.desk.display=0;problem=Problem::None;j.desk.waited=0;}
    bool waited_a_second(){s.prompt=0;return ++s.since_failure>kOneSecond;}
    bool answered(int prompt){s.prompt=prompt;if(!confirm)return false;r.forget_fault();return true;}

    // Saving and printing. The first retry comes after a second. The clock is not set back, so the other four follow as fast as they fail.
    void saving(){
        if(s.retries>=kRetries){if(answered(1)){r.look();go_to(kFound);s.prompt=0;}}
        else if(waited_a_second()){r.forget_fault();r.write();go_to(kWriting);++s.retries;}
    }
    void printing(){
        if(s.retries>=kRetries){if(answered(1)){go_to(kWriting);s.prompt=0;}}               // give up printing, return the card
        else if(waited_a_second()){r.forget_fault();r.print_front();go_to(kPrintedLine);++s.retries;}
    }
    void jam(){
        const int failed=j.desk.failed_step;
        if(s.retries>=kRetries){if(answered(3)){r.look();go_to(failed==kShutter||failed==kEjecting?kShutter:kFound);}return;}
        if(!waited_a_second())return;
        r.forget_fault();
        switch(failed){
        case kEjecting:r.eject();go_to(kEjecting);break;
        case kWriting:r.write();go_to(kWriting);break;
        case kPrintedLine:r.print_front();go_to(kPrintedLine);break;
        default:help.start_over();
        }
        s.since_failure=0;++s.retries;
    }
    void shutter(){
        const int failed=j.desk.failed_step;
        if(!answered(2))return;
        switch(failed){
        case kLooking:case kPrintedLine:case kCompare:go_to(kLooking);r.look();break;
        case kShutter:r.look();if(j.player.flags&kHasCard)go_to(kWriting);else help.start_over();break;
        case kWriting:go_to(kFound);r.write();break;
        default:r.look();help.start_over();
        }
    }
};
}   // namespace

void return_card(ReturnScreen& s,CardJob& j,Problem& problem,ReturnButtons b,ReturnHelp& help){
    ++s.updates;
    if(!help.has_reader())s.done=1;
    else{
        if(j.player.flags&kHasCard?finish_game(j,(j.player.flags&kBlankFront)!=0):finish_without_saving(j))s.done=1;
        Returning now{s,j,problem,help,b.confirm};
        if(problem>=Problem::Read)switch(problem){
            case Problem::Save:now.saving();break;
            case Problem::Print:now.printing();break;
            case Problem::Jam:now.jam();break;
            case Problem::Shutter:now.shutter();break;
            case Problem::Read:case Problem::WrongCard:if(now.answered(4))now.go_to(kWriting);break;                // return it unsaved
            default:if(now.answered(5))help.start_over();
        }
    }
    if(s.prompt)help.draw_message();
    if(j.player.flags&kHasCard){
        help.draw_background();help.draw(1);help.draw(2);
        if(j.desk.step==kEjecting){                         // the card waits in the slot: after five seconds an alarm reminds of it
            help.draw(0);help.draw(3);
            if(++s.waiting_for_player>kFiveSeconds&&s.waiting_for_player%kAlarmEvery==0)help.alarm();
        }else s.waiting_for_player=0;
    }
    if(b.skip)s.done=1;
}

// ---- The screen that asks for the card ------------------------------------------------------------------------------------------------

namespace {
constexpr int kFadeSteps=15,kLinkLostTime=180;
constexpr std::uint32_t kUsesOwnColour=0x400000,kCardFailed=0x80000000;            // Sega calls the first SELFLAG_INTGRCOLOR (debug text "iSelCardIn:SELFLAG_INTGRCOLOR"); the second is set together with the text "Card Error!". Nothing in the pages sets the first (?)

struct Inserting {
    InsertScreen& s;CardJob& j;Problem& problem;InsertHelp& help;InsertButtons b;
    CardReader& r=j.reader;PlayerData& p=j.player;
    bool both()const{return b.view_held&&b.start_held;}
    bool confirm()const{return b.view_held&&b.start_pressed;}
    void count_down(){p.menu_time=p.menu_time>0?p.menu_time-1:0;}
    void go_to(int step){j.desk.step=step;j.desk.display=0;problem=Problem::None;j.desk.waited=0;}
    void again(){r.forget_fault();help.start_over();}
    void leave(bool no_card){s.stage=InsertStage::Leave;s.leaving=1;if(no_card)s.no_card=1;}
    void refuse(int reason){help.start_over();r.forget_fault();help.restore_player();s.stage=InsertStage::Return;s.reason=reason;}

    void wait_for_card(){
        if(take_card(j)){
            if(r.card()==CardPlace::None){help.refuse_sound();s.stage=InsertStage::WithoutCard;}
            else s.card_is_in=1;
            again();
        }else if(r.waiting_for_card()){
            count_down();
            if(b.start_pressed)p.menu_time=0;                // the player goes on without
            if(p.menu_time==0&&j.desk.step==kTakingIn){r.cancel();go_to(kOther);}
        }
    }
    void read_it(){
        if(!read_card_data(j))return;
        if(!help.card_in_place()){help.show_reading(false);help.start_over();s.card_is_in=0;}
        else if(p.flags&kRetired){refuse(1);s.card_is_in=1;}
        else leave(false);
    }
    void read(){
        if(!help.has_reader()){
            count_down();
            if(p.menu_time==0||b.start_pressed){help.refuse_sound();s.stage=InsertStage::WithoutCard;}
            return;
        }
        if(s.card_is_in==0)wait_for_card();
        else if(s.card_is_in==1)read_it();
        if(j.desk.step==kShutter)help.show_reading(true);
        if(problem<Problem::Read)return;
        switch(problem){
        case Problem::Read:refuse(2);break;
        case Problem::WrongCard:refuse(1);break;
        case Problem::Jam:
            if(s.reason==0)s.reason=3;
            if(both()){again();s.stage=InsertStage::Return;}
            break;
        case Problem::Shutter:
            if(s.reason==0)s.reason=3;
            if(both()){r.forget_fault();go_to(kFound);r.look();s.card_is_in=1;}
            break;
        default:s.reason=3;if(both())again();
        }
    }
    void go_without(){
        if(!help.has_reader()){leave(true);return;}
        if(go_on_without_card(j,false))leave(true);
        if(problem<Problem::Read)return;
        if(problem!=Problem::Shutter||s.reason==0)s.reason=3;
        if(both())again();
    }
    void give_back(){
        if(give_card_back(j,true)){
            help.start_over();help.show_reading(false);
            s.reason=0;s.card_is_in=0;s.stage=InsertStage::Read;                    // try another one
        }
        if(problem<Problem::Read)return;
        s.reason=3;
        if(!confirm())return;
        if(problem==Problem::Jam){
            r.forget_fault();
            if(r.shutter()!=Shutter::Open)r.open_shutter();
            go_to(kShutter);
        }else again();
    }
    void fade_out(){
        if(++s.fade<=kFadeSteps)return;
        s.fade=kFadeSteps;
        const auto screen=[](std::uint32_t number){return number<<16|4;};
        if(s.link_lost)s.next=32;
        else if(s.no_card){
            help.keep_player();
            if(p.unknown_0[0]==kTwoCabinets){p.menu_time=help.full_menu_time();s.next=32;}
            else s.next|=1;
        }else switch(use_card_once(p)){
            case CardStart::TakeOver:s.next=screen(s.after_old_version);break;
            case CardStart::Replace:s.next=screen(s.after_used_up);break;
            case CardStart::Normal:s.next=screen(p.flags&kUsesOwnColour?s.after_colour:s.after_normal);break;
        }
    }
};
}   // namespace

void insert_card(InsertScreen& s,CardJob& j,Problem& problem,InsertButtons b,InsertHelp& help){
    Inserting now{s,j,problem,help,b};
    switch(s.stage){
    case InsertStage::FadeIn:
        if(--s.fade<0){s.updates=s.fade=s.leaving=0;s.stage=s.link_lost?InsertStage::LinkLost:InsertStage::Read;}
        break;
    case InsertStage::Read:now.read();break;
    case InsertStage::WithoutCard:now.go_without();break;
    case InsertStage::Leave:now.fade_out();break;
    case InsertStage::Return:now.give_back();break;
    case InsertStage::LinkLost:if(s.updates>kLinkLostTime||b.wheel_or_pedal||b.start_pressed){s.stage=InsertStage::WithoutCard;s.updates=0;}break;
    }
    if(s.card_error)j.player.flags|=kCardFailed;
    help.draw(s.card_error!=0);
    ++s.updates;
}
}   // namespace idas3
