#include "sound.h"
#include <cstring>
#include <string>

namespace idas3 {
namespace {
// Every file may also be there in packed form (files/README.md).
std::string pack_file(const char* name,ChipCommands& chip){
    std::string path=std::string("/driveA/sound/pack/")+name;
    if(!chip.file_exists(path.c_str()))path+=".nz";
    return path;
}
int slot_word(int slot){return slot&0xffff;}
}   // namespace

int free_slot(const SlotsInUse& s){int n=0;while(n<8&&s.used[n]==1)++n;return n;}               // the original does not stop at 8

// ---- Effects ------------------------------------------------------------------------------------------------------------------------------

bool load_effects(EffectBank& b,const EffectBankFile& file,SlotsInUse& slots,ChipCommands& chip){
    b.unknown_36=file.unknown_8;
    const int slot=free_slot(slots);
    const std::uint32_t data=chip.load_file(pack_file(file.name,chip).c_str());
    const bool room=slot<8;
    if(room){
        b.slot=slot;slots.used[slot]=1;
        chip.load(data,slot);
        chip.wait_for_picture();
        chip.send(slot_word(slot),kEffectVolume,file.list[0].volume);
        b.sounds=file.sounds;b.loaded=1;
    }else{b.sounds=0;b.slot=-1;}
    if(data)chip.release(data);
    b.pause=0;
    return room;
}

// Sounds that may come in heaps, like bumps, are asked for politely: after one of them the bank takes no other for 10 to 29 updates. Any sound asked
// for with "now" is played at once and does not count.
void play_effect(EffectBank& b,const EffectSound* list,int number,bool now,ChipCommands& chip){
    if(b.slot<0)return;
    if(!now&&b.pause>0)return;
    chip.start(list[number].command);
    if(!now)b.pause=chip.random()%20+10;
}

void set_effect_volume(const EffectBank& b,std::int16_t volume,ChipCommands& chip){if(b.slot>=0&&b.loaded)chip.send(slot_word(b.slot),kEffectVolume,volume);}
void stop_effects(const EffectBank& b,ChipCommands& chip){if(b.slot>=0&&b.loaded)chip.send(slot_word(b.slot),kEffectStop,0);}

void unload_effects(EffectBank& b,SlotsInUse& slots,ChipCommands& chip){
    if(b.slot<0||!chip.unload(b.slot))return;               // if the chip is busy the bank simply stays
    slots.used[b.slot]=0;b.slot=-1;b.loaded=0;
}

// ---- Tunes --------------------------------------------------------------------------------------------------------------------------------

bool choose_tune(Tune& t,int which,const TuneFile* files,SlotsInUse& slots,ChipCommands& chip){
    if(t.which==which){t.volume=files[which].volume;return false;}
    if(t.loaded)unload_tune(t,slots,chip);
    load_tune(t,which,files,slots,chip);
    return true;
}

void load_tune(Tune& t,int which,const TuneFile* files,SlotsInUse& slots,ChipCommands& chip){
    const TuneFile& f=files[which];
    t.which=which;t.command=f.command;t.loading=0;t.unknown_22=8;t.volume=f.volume;
    const int slot=free_slot(slots);
    t.data=chip.load_file(pack_file(f.name,chip).c_str());
    if(t.data&&slot<8){
        t.slot=slot;t.playing=0;slots.used[slot]=1;t.wants_start=0;
        if(f.pace){chip.load_slowly(t.data,slot,f.pace);t.loading=1;}           // the data is needed until it is through
        else{chip.load(t.data,slot);chip.release(t.data);t.data=0;}
        t.loaded=1;
    }else{
        t.slot=-1;
        if(t.data){chip.release(t.data);t.data=0;}
    }
    t.unknown_12=0;
}

void start_tune(Tune& t){t.wants_start=1;t.delay=0;}

void stop_tune(Tune& t,const SlotsInUse& slots,ChipCommands& chip){
    if(t.slot<0||!slots.used[t.slot]||!t.loaded||t.playing!=1)return;
    chip.send(slot_word(t.slot),kTuneStop,0);
    t.playing=0;
}

void set_tune_volume(Tune& t,int volume,ChipCommands& chip){
    if(static_cast<std::int16_t>(volume))t.volume=static_cast<std::int16_t>(volume);            // 0 is not taken: the old volume is sent again instead
    if(t.slot>=0)chip.send(slot_word(t.slot),kTuneVolume,t.volume);
}

bool unload_tune(Tune& t,SlotsInUse& slots,ChipCommands& chip){
    if(t.slot<0)return false;
    if(t.playing)stop_tune(t,slots,chip);
    if(!chip.unload(t.slot))return false;
    slots.used[t.slot]=0;t.slot=-1;t.loaded=0;
    return true;
}

// Starting a tune only notes the wish. It begins when loading is over, and its volume is sent six times, once per update. Perhaps the chip forgets it while it starts (?).
void update_tune(Tune& t,std::int32_t& times_sent,const SlotsInUse& slots,ChipCommands& chip){
    if(t.loading==1&&!chip.still_loading())t.loading=0;
    if(t.wants_start==1&&t.loading!=1&&t.delay--<=0&&t.slot>=0){
        if(t.playing==1)stop_tune(t,slots,chip);
        t.playing=1;chip.start(t.command);
        t.wants_start=0;t.repeat_volume=1;times_sent=0;
    }
    if(t.repeat_volume==1&&++times_sent>0){
        chip.send(slot_word(t.slot),kTuneVolume,t.volume);
        if(times_sent>5){t.repeat_volume=0;times_sent=0;}
    }
}

// ---- Streams ------------------------------------------------------------------------------------------------------------------------------

int free_port(const StreamPorts& p,bool stereo){            // 8: none. The original then goes on searching through whatever comes after the two lists
    for(int port=0;port<8;port+=p.stereo[port]?2:1)if(p.stereo[port]==stereo&&p.busy[port]!=1)return port;
    return 8;
}

void choose_stream(Stream& s,int which,const StreamFile* files,StreamPorts& ports,StreamHelp& help){
    const StreamFile& f=files[which];
    help.forget_all();                                      // so there is never more than one stream
    const std::uint32_t address=help.address_of((std::string("/driveA/sound/stream/")+f.name).c_str())&0x7fffffff;
    const int port=free_port(ports,f.stereo!=0);
    if(port>=8){s.port=-1;return;}
    s.port=port;s.playing=0;ports.busy[port]=1;
    if(!help.prepare(port,address,f.repeat))return;         // the port stays busy
    s.which=which;
    help.set_volume(port,f.volume);                         // s.volume is not changed, so fade_stream_back() would go to the volume of the stream before. It never comes to that: fade_stream_back (0C14DDA0) and its one caller (0C141E00) never run
}

void begin_stream(Stream& s,StreamHelp& help){
    if(s.port<0)return;
    stop_stream(s,help);
    s.playing=1;help.begin(s.port);
}
void stop_stream(Stream& s,StreamHelp& help){if(s.port>=0&&s.playing==1){help.stop(s.port);s.playing=0;}}
void release_stream(Stream& s,StreamPorts& ports,StreamHelp& help){
    if(s.port<0)return;
    if(ports.busy[s.port]){stop_stream(s,help);ports.busy[s.port]=0;}
    help.release(s.port);s.port=-1;
}
void replace_stream(Stream& s,int which,const StreamFile* files,StreamPorts& ports,StreamHelp& help){
    release_stream(s,ports,help);
    choose_stream(s,which,files,ports,help);
}
void set_stream_volume(Stream& s,int volume,StreamHelp& help){if(s.port>=0){s.volume=volume;help.set_volume(s.port,volume);}}
void fade_stream_out(const Stream& s,int wait,StreamHelp& help){if(s.port>=0)help.fade(s.port,-1,0,wait);}
void fade_stream_back(const Stream& s,StreamHelp& help){if(s.port>=0)help.fade(s.port,-1,s.volume,1);}

void start_fade(StreamFade& f,const StreamPort& p,int from,int to,int wait){
    if(from<0)from=p.volume;
    f.now=static_cast<float>(from);f.target=static_cast<float>(to);
    f.step=f.now>f.target?-1.0f:1.0f;
    f.wait=wait;f.left=0;
}

// One step of 1 (of 127) every wait+1 updates: from full volume to silence in about two seconds with 0, and four with 1.
// A second fade does not end the first. Both write the volume, and the older one comes last, so it wins until it is finished.
bool update_fade(StreamFade& f,StreamPort& p){
    p.volume=static_cast<int>(f.now);p.changed|=1;
    if(f.left>0){--f.left;return false;}
    const float missing=f.now-f.target;
    if((missing+f.step)*missing>0){f.now+=f.step;f.left=f.wait;return false;}
    p.volume=static_cast<int>(f.target);
    return true;
}

// ---- Which sounds are there ---------------------------------------------------------------------------------------------------------------

void change_sounds(SoundManager& m,Sounds set,const SoundSetContents& contents,const std::int32_t* banks){
    if(m.current==static_cast<std::int32_t>(set))return;    // nothing is even stopped
    m.release_engine();
    m.remove_tune();
    for(int n=5;n>=0;--n)m.remove_bank(n);
    m.remove_stream();
    m.quiet_tyres();
    for(int n=0;n<contents.count;++n)m.add_bank(n,banks[n]);
    if(contents.tune)m.add_tune();
    if(contents.stream)m.add_stream();
    m.current=static_cast<std::int32_t>(set);
}
}   // namespace idas3
