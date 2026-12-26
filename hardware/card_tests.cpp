#include "card_tests.h"

namespace idas3 {
namespace {
// Names in capitals are the ones the test screen shows for them. That list ends at 13 and is wrong from there on.
enum Step : std::int32_t {
    kBegin=0,kCancelling=1/*CANCEL*/,kLooking=2/*START*/,kShutter=3/*SHUTTER*/,kEjecting=4/*GETWAIT*/,kTakingIn=6/*INSERTWAIT*/,kReading=7/*READ*/,
    kWriting=8/*WRITE*/,kPrintSetting=9/*PRINT SET*/,kLetters=9,kPrinting=10/*PRINT*/,kCompare=11/*CHECK*/,kOpening=14,kWaiting=15,kDone=19,kFailed=20
};
enum Shown : std::int32_t {kNothing=0,kStarting=1,kNew=3,kWrite=4,kPrint=5,kRead=6,kReturn=7,kMove=8,kError=9};         // CardDesk::display
constexpr int kLettersToLoad=20;
}   // namespace

// The printer knows only the letters it was taught. Twenty pictures of 24 x 24 dots, the stars and their combinations, are sent after switching on.
static bool load_letters(TestJob& j){   // 0C0AE9A0
    CardDesk& d=j.desk;
    if(d.star_step==0){
        if(j.reader.busy())return false;
        j.reader.load_letter(d.unknown_4);
        if(++d.unknown_4>=kLettersToLoad)d.star_step=1;
        return false;
    }
    if(d.star_step==1){if(!j.reader.busy())d.star_step=2;return false;}
    return d.star_step==2;
}

bool start_card_reader(TestJob& j){
    CardDesk& d=j.desk;TestReader& r=j.reader;
    r.update();
    switch(d.step){
    case kBegin:d.display=kStarting;d.step=kLooking;r.start();break;
    case kLooking:
        if(r.failed()){d.enabled=0;d.step=kFailed;}
        else if(r.wait_eject()){d.enabled|=1;d.step=kEjecting;d.display=kReturn;j.problem=Problem{2};}              // somebody's card was still inside
        else if(!r.busy()){d.enabled|=1;d.star_step=0;d.step=kLetters;}
        break;
    case kEjecting:if(!r.busy()){d.star_step=0;d.step=kLetters;}break;
    case kLetters:if(load_letters(j)){d.step=kDone;if(r.box_empty())j.problem=Problem::NoNewCards;}break;            // lasts one update only, see kDone
    case kDone:d.display=kNothing;j.problem=Problem::Other;return true;
    case kFailed:d.display=kError;return true;
    }
    return false;
}

// Asks where the card is, only to see whether the reader still answers. unknown_32 is set meanwhile and nothing reads it: its address (0C2FAE84) stands in the program only in this routine, and no page reads it through the desk.
bool check_card_reader(TestJob& j,bool endurance_test){
    CardDesk& d=j.desk;TestReader& r=j.reader;
    if(endurance_test)return true;                          // it has the reader for itself
    r.update();
    switch(d.step){
    case kBegin:d.unknown_32=(d.unknown_32&~255)|1;d.step=kLooking;break;
    case kCancelling:if(!r.busy())d.step=kLooking;break;
    case kLooking:
        if(!r.busy()){r.look();d.step=kWaiting;}
        else if(r.failed()){r.forget_fault();r.look();d.step=kCancelling;}
        break;
    case kWaiting:if(!r.busy())d.step=kDone;break;
    case kDone:d.unknown_32&=~255;return true;
    case kFailed:r.forget_fault();d.step=kBegin;break;      // tries for ever
    }
    return false;
}

// ---- Card Test --------------------------------------------------------------------------------------------------------------------------

namespace {
struct Testing {
    TestJob& j;CardDesk& d=j.desk;TestReader& r=j.reader;
    explicit Testing(TestJob& job):j(job){r.update();}
    template<class Action>void then(int next,Action action){if(!r.busy()){action();d.step=next;}}           // when the last thing is done, do this
    void show(int what){d.display=what;}
    void pack(){j.data.pack();j.data.scramble();}
    bool ending(){                                          // the end of all of them
        if(d.step==kEjecting&&!r.busy())d.step=kDone;
        else return d.step==kDone;
        return false;
    }
};
}   // namespace

bool return_any_card(TestJob& j){
    Testing t(j);CardDesk& d=t.d;TestReader& r=t.r;
    switch(d.step){
    case kBegin:
        if(!r.busy()){r.reset_shutter();r.look();d.step=kLooking;}
        else if(r.failed()){r.forget_fault();r.look();d.step=kCancelling;}
        else if(r.waiting_for_card()){r.cancel();d.step=kCancelling;}
        break;
    case kCancelling:if(!r.busy())d.step=kBegin;break;
    case kLooking:t.then(kShutter,[&]{r.open_shutter();});break;
    case kShutter:t.then(kEjecting,[&]{r.eject();});break;
    default:return t.ending();
    }
    return false;
}

bool test_reading(TestJob& j){
    Testing t(j);TestReader& r=t.r;
    switch(t.d.step){
    case kBegin:case kLooking:t.then(kTakingIn,[&]{r.take_in();});break;
    case kTakingIn:t.then(kReading,[&]{r.read();});break;
    case kReading:
        if(r.busy())break;
        if(j.data.load(3)){j.data.use(3);r.eject();t.d.step=kEjecting;}else t.d.error=kWrongCard;
        break;
    default:return t.ending();
    }
    return false;
}

bool test_writing(TestJob& j){
    Testing t(j);TestReader& r=t.r;
    switch(t.d.step){
    case kBegin:case kLooking:t.then(kTakingIn,[&]{t.pack();r.take_in();});break;
    case kTakingIn:t.then(kWriting,[&]{r.write();});break;
    case kWriting:t.then(kEjecting,[&]{r.eject();});break;
    default:return t.ending();
    }
    return false;
}

bool test_printing(TestJob& j,bool from_box){
    Testing t(j);TestReader& r=t.r;
    switch(t.d.step){
    case kBegin:case kLooking:t.then(kTakingIn,[&]{if(from_box)r.new_card();else r.take_in();});break;
    case kTakingIn:t.then(kWriting,[&]{t.pack();r.write();});break;
    case kWriting:t.then(kPrintSetting,[&]{r.set_print();});break;
    case kPrintSetting:t.then(kPrinting,[&]{r.print_front();});break;
    case kPrinting:t.then(kEjecting,[&]{r.eject();});break;
    default:return t.ending();
    }
    return false;
}

bool test_everything(TestJob& j){
    Testing t(j);CardDesk& d=t.d;TestReader& r=t.r;
    switch(d.step){
    case kBegin:t.then(kShutter,[&]{r.close_shutter();t.show(kMove);});break;
    case kShutter:t.then(kTakingIn,[&]{r.new_card();t.show(kNew);});break;
    case kTakingIn:t.then(kWriting,[&]{t.show(kWrite);t.pack();r.write();});break;
    case kWriting:t.then(kPrintSetting,[&]{r.set_print();t.show(kPrint);});break;
    case kPrintSetting:t.then(kPrinting,[&]{r.print_front();});break;
    case kPrinting:t.then(kCompare,[&]{j.data.remember();r.read();t.show(kRead);});break;
    case kCompare:
        if(r.busy())break;
        if(j.data.unchanged()){t.show(kMove);r.open_shutter();d.step=kOpening;}else d.error=kWrongCard;
        break;
    case kOpening:t.then(kEjecting,[&]{r.eject();t.show(kReturn);j.problem=Problem{2};});break;
    case kFailed:t.show(kError);return true;
    case kDone:j.problem=Problem::Other;t.show(kNothing);return true;
    default:return t.ending();
    }
    return false;
}

// START changes the test, VIEW CHANGE begins it. Cleaning also runs the full test, because the original forgot to stop there: both share
// one step counter, so after the cleaning card has been returned the full test only finds "finished".
void update_card_test(CardTestScreen& s,TestJob& j,bool select,bool begin,CardTestHelp& help){
    enum {kStopped=0,kEmptyReader=1,kTest=2,kFinished=3};
    if(select&&++s.selected>kFullTest)s.selected=kReadTest;
    if(begin){help.start_over();s.running=s.selected;s.step=kEmptyReader;s.unknown_24=0;}
    switch(s.step){
    case kEmptyReader:if(return_any_card(j)){help.start_over();s.step=kTest;}break;
    case kTest:
        switch(s.running){
        case kReadTest:if(test_reading(j))++s.step;break;
        case kWriteTest:if(test_writing(j))++s.step;break;
        case kPrintTestFromBox:if(test_printing(j,true)){help.next_player();s.step=kEmptyReader;}break;             // one card after the other until the box is empty
        case kPrintTestInserted:if(test_printing(j,false))++s.step;break;
        case kCleaningTest:if(help.clean())++s.step;if(test_everything(j))++s.step;break;
        case kFullTest:if(test_everything(j))++s.step;break;
        }
        break;
    case kFinished:s.step=kStopped;break;
    }
}

// ---- Endurance test ---------------------------------------------------------------------------------------------------------------------

// One card from the box is written, printed and read for ever, with the shutter opening and closing in between. The front is printed over and over.
void endurance_step(TestJob& j){
    Testing t(j);CardDesk& d=t.d;TestReader& r=t.r;
    enum {kCloseFirst,kTakeCard,kWriteIt,kSetPrint,kPrintIt,kOpen,kClose,kReadIt};
    switch(d.step){
    case kCloseFirst:t.then(kTakeCard,[&]{r.close_shutter();t.show(kMove);});break;
    case kTakeCard:t.then(kWriteIt,[&]{r.new_card();t.show(kNew);});break;
    case kWriteIt:t.then(kSetPrint,[&]{t.show(kWrite);t.pack();r.write();});break;
    case kSetPrint:t.then(kPrintIt,[&]{r.set_print();t.show(kPrint);});break;
    case kPrintIt:t.then(kOpen,[&]{r.print_front();});break;
    case kOpen:t.then(kClose,[&]{t.show(kMove);r.open_shutter();});break;
    case kClose:t.then(kReadIt,[&]{r.close_shutter();t.show(kReturn);});break;
    case kReadIt:t.then(kWriteIt,[&]{r.read();t.show(kRead);});break;
    case kFailed:r.forget_fault();d.step=kWriteIt;break;    // an error is taken off the screen and it goes on with writing
    }
}
}   // namespace idas3
