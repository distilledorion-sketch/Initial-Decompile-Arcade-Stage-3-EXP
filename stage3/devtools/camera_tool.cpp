#include "camera_tool.h"

namespace idas3 {

void update_camera_setting(std::int32_t& phase,const Desk& d,CameraToolStart& h){
    enum {kCourseRow=1,kDirectionRow=2,kOpen=1};
    if(d.second.hits(kShot1))h.play_music();
    if(phase==1)h.update_tool();
    if(phase!=0)return;
    h.page();
    if(h.chosen_row()!=0||h.command()!=kOpen)return;        // the row is called EXIT: it leaves this page for the tool. Nothing leads back but 2P START
    const int course=h.number(kCourseRow);
    h.open(course,h.number(kDirectionRow));
    ++phase;
}

int step_course_point(int point,int points,const Desk& d){
    if(d.first.holds(kShot3)&&++point>=points)point=0;
    if(d.first.holds(kShot4)&&--point<0)point=points-1;
    return point;
}

// ---- The recorder -------------------------------------------------------------------------------------------------------------------------------------

namespace {
enum {kFirstCar,kSecondCar};
constexpr int kBytesPerFrame=sizeof(ReplayFrame);
}   // namespace

void update_recorder(CarRecorder& r,ReplaySegment& tape,const Desk& d,RecorderHelp& h){
    CarSnapshot& own=r.shown[kFirstCar];CarSnapshot& other=r.shown[kSecondCar];
    const bool next=d.first.hits(kShot3);
    // The first run becomes the second car. The driven car starts where the first run started, so the two must be steered apart.
    const auto prepare_second_run=[&]{h.load_tape();h.shows_tape(kSecondCar,true);h.read_tape(other,0);h.take_wheel_at(other);h.start_tape();};
    h.follow_course();
    switch(static_cast<RunPhase>(r.phase)){
    case RunPhase::Ready:if(next){h.new_tape();h.start_tape();++r.phase;}break;
    case RunPhase::FirstRun:{
        const CarSnapshot cars[2]={h.looks(kFirstCar),h.looks(kSecondCar)};
        h.write_down(cars);
        if(!next)break;
        h.stop_tape();h.keep_first_run();
        prepare_second_run();++r.phase;
        break;
    }
    case RunPhase::ReadyAgain:if(next)++r.phase;break;
    case RunPhase::SecondRun:{                              // plays and records the same memory: every frame is read before it is written over
        h.read_tape(other,0);h.next_frame();
        const CarSnapshot cars[2]={h.looks(kFirstCar),other};
        h.write_down(cars);
        if(d.first.hits(kUp|kDown|kLeft|kRight)){           // that went wrong: once more from the start
            h.stop_tape();h.restore_first_run();
            prepare_second_run();r.phase=static_cast<std::int32_t>(RunPhase::ReadyAgain);
        }
        if(!next)break;
        h.stop_tape();h.set_page(tape);h.load_tape();h.shows_tape(kFirstCar,true);++r.phase;
        break;
    }
    case RunPhase::Cutting:
        h.page();
        h.read_tape(own,0);h.read_tape(other,1);h.next_frame();
        switch(h.command()){
        case kSaveFrames:h.frames_on_page(kSaveFrames,tape.recorded_first,tape.recorded_last);h.load_tape();break;
        case kPlayFrames:h.frames_on_page(kPlayFrames,tape.first,tape.last);h.load_tape();break;
        case kBackToDriving:r.phase=static_cast<std::int32_t>(RunPhase::Ready);h.take_wheel_at(own);h.shows_tape(kFirstCar,false);h.shows_tape(kSecondCar,false);break;
        }
        // There is no code to write a file. The places and lengths of the tape are left at 0C2FB00C to 0C2FB018, and holding down on both joysticks calls an
        // empty routine (0C156660): the frames were probably taken out of the memory with a debugger stopped there (?).
        h.offer_for_saving(tape.recorded_last*kBytesPerFrame);
        break;
    }
    h.publish(r.shown);
}

// ---- The editor ---------------------------------------------------------------------------------------------------------------------------------------

void update_editor(Editor& e,ShotPage& page,std::uint32_t* shot,const Desk& d,EditorHelp& h){
    bool look_again=false,apply=false;
    const auto limit_rows=[&](int first,int highest){for(int row=first;row<=kCameraRow;++row)h.set_highest(row,highest);};
    std::int32_t n[2]={0,0};
    h.input();
    if(!(e.hidden&255))h.draw();
    if(h.chosen_row()>=kFirstNumberRow)apply=d.first.holds(kShot3);           // on a number of the shot, SHOT3 shows what it does
    else switch(h.command()){
    case kFileCommand:
        h.numbers(kFileRow,n);
        if(n[0]==0)h.load_file();else h.save_file();
        limit_rows(kAddRow,h.cameras()-1);
        break;
    case kAddCommand:{
        const int before=h.current();
        h.numbers(kAddRow,n);
        e.kind=kFixedKind;
        h.add_fixed(n[0]);
        look_again=h.current()==before;
        limit_rows(kAddRow,h.cameras()-1);
        break;
    }
    case kDeleteCommand:{
        if(h.cameras()<=0)break;
        const int before=h.current();
        h.numbers(kDeleteRow,n);h.remove(n[0]);
        const int highest=h.cameras()-1;
        look_again=h.current()==before||before>=highest;
        limit_rows(kAddRow,highest<0?0:highest);
        apply=true;
        break;
    }
    case kCopyCommand:                                      // "COPY A->B" puts a copy of A in the place of B
        h.numbers(kCopyRow,n);
        if(n[0]==n[1])break;
        h.remove(n[1]);
        h.copy(n[0],n[1]-1);                                // two slips: after B is gone, the numbers behind it are one lower, so A must stand before B; and a copy
        break;                                              // to place 0 lands in place 1, because "behind -1" counts as "behind 0"
    case kSelectCommand:h.numbers(kCameraRow,n);h.select(n[0]);look_again=true;break;
    }
    if(look_again&&h.cameras()>0){                          // another camera is on: its numbers come onto the page
        const std::uint32_t* now=h.current_shot();
        h.show_rows(now[0]);
        e.kind=now[0];e.fields=fields_of(e.kind);
        read_shot(page,e.fields,now);
        h.recreate(e.kind);
        apply=true;
    }
    write_shot(page,e.fields,shot);
    if(!apply||h.cameras()<=0)return;
    if(e.kind!=shot[0]){                                    // KIND was changed: other rows, another class of camera
        h.show_rows(shot[0]);
        e.kind=shot[0];e.fields=fields_of(e.kind);
        h.recreate(e.kind);
        write_shot(page,e.fields,shot);
    }
    h.set_up(shot);
}

// ---- Stretches ----------------------------------------------------------------------------------------------------------------------------------------

void update_stretch_editor(StretchEditor& e,const Desk& d,StretchHelp& h){
    h.update_editor();
    h.set_progress(h.progress_of_car());
    if(e.running&&d.first.hits(kUp|kDown)){h.follow(false);h.set_run_row(0);e.running=0;}  // the page comes back
    h.hide_page(e.running!=0);
    switch(h.command()){
    case kSelectCommand:h.area_row(h.stretch(h.current()),true);break;
    case kAreaCommand:{                                     // "JUGDE" with one camera, here "AREA": where the camera begins and ends
        const int place=h.current();
        Stretch wanted;h.area_row(wanted,false);
        h.stretch(place).end=wanted.end;
        if(place>0)h.stretch(place-1).end=wanted.start;     // stretches always join, so the camera before it ends there
        h.close_gaps();
        break;
    }
    case kRunCommand:e.running=h.run_row()==1;h.follow(e.running!=0);break;
    case kLengthCommand:                                    // on and off: the cars drive a piece of the tape round and round
        if(e.plays_tape){h.cars_show_tape(false);e.plays_tape=0;break;}
        h.cars_show_tape(true);e.plays_tape=1;
        h.length_row(e.first_frame,e.last_frame);
        const auto progress_at=[&](int frame){h.load_tape();h.seek(frame);h.read_tape(e.shown[0],0);return h.progress_of(e.shown[0].position);};
        e.tape_begins=progress_at(e.first_frame);
        e.tape_ends=progress_at(e.last_frame);
        h.load_tape();h.seek(e.first_frame);
        break;
    }
    if(!e.plays_tape)return;
    h.read_tape(e.shown[0],0);h.read_tape(e.shown[1],1);
    h.next_frame();
    if(h.frame()>=e.last_frame)h.seek(e.first_frame);
}
}   // namespace idas3
