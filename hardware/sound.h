// How the game asks for a sound, a tune or a recording, and how they are faded, stopped and replaced. What engine and tyres sound like is in sound/.
//
// The console's sound chip has a computer of its own. The game only loads sounds into its memory and sends short commands; everything below is about who sends
// what, and when. The original calls this part iSndMgr. There are three kinds of sound:
//   effects    banks of short sounds, "/driveA/sound/pack/PACK20.bin" to PACK25
//   a tune     played by the chip from notes ("MIDI" in the original), one file per rival and screen: SELECT.bin, KEISUKE.bin ..
//   a stream   a finished recording that is read from the disc while it plays: the songs in a race, WIN, LOSE, TIMEUP, the logo
#pragma once
#include <cstddef>
#include <cstdint>

namespace idas3 {

struct ChipCommands {                      // a slot is one of the eight places for banks and tunes in the memory of the sound chip
    virtual void start(std::uint32_t command)=0;            // 0C1ED9C0
    virtual void send(int slot,int what,int value)=0;       // 0C1ED340
    virtual bool still_loading()=0;     // 0C1ECF40  moves the next piece of a tune that is loaded little by little
    virtual void load(std::uint32_t data,int slot)=0;       // 0C1EC7A0
    virtual void load_slowly(std::uint32_t data,int slot,int pace)=0;           // 0C1ECA60
    virtual bool unload(int slot)=0;    // 0C1ED200  false: the chip is busy
    virtual bool file_exists(const char* path)=0;           // 0C04C860
    virtual std::uint32_t load_file(const char* path)=0;    // 0C04E480
    virtual void release(std::uint32_t data)=0;             // 0C021AA0
    virtual void wait_for_picture()=0;  // 0C1DB8C0
    virtual int random()=0;             // 0C1F9E60
protected:
    ~ChipCommands()=default;
};
enum SoundCommand {kEffectVolume=0x10a0,kEffectStop=0x1300a0,kTuneVolume=0x4a0,kTuneStop=0x1200a0};
struct SlotsInUse {std::uint8_t used[8];};                  // 0C8FF1EC
int free_slot(const SlotsInUse& s);                         // the first free one; not less than 8 if all are taken

// ---- Effects ------------------------------------------------------------------------------------------------------------------------------
struct EffectSound {std::uint32_t command;std::int32_t volume;std::uint32_t unknown_8;};
struct EffectBank {                     // 52 bytes
    std::int32_t slot;                  // -1: nothing loaded
    std::uint8_t unknown_4[32];
    std::uint32_t unknown_36,sounds;    // 36   sounds: address of a list of EffectSound
    std::uint8_t loaded,unknown_45[3];  // 44
    std::int32_t pause;                 // 48   updates until the next "polite" sound may start
};
static_assert(sizeof(EffectBank)==52&&offsetof(EffectBank,sounds)==40);
struct EffectBankFile {const char* name;std::uint32_t sounds;const EffectSound* list;std::uint32_t unknown_8;};        // from a table (0C31ED30). list: the same as sounds, to read
bool load_effects(EffectBank& b,const EffectBankFile& file,SlotsInUse& slots,ChipCommands& chip);         // 0C143440
void play_effect(EffectBank& b,const EffectSound* list,int number,bool now,ChipCommands& chip);           // 0C1435C0
void set_effect_volume(const EffectBank& b,std::int16_t volume,ChipCommands& chip);         // 0C143400
void stop_effects(const EffectBank& b,ChipCommands& chip);     // 0C1433C0
void unload_effects(EffectBank& b,SlotsInUse& slots,ChipCommands& chip);           // 0C143340
// Once per update 0C143680 takes one from `pause`.

// ---- Tunes --------------------------------------------------------------------------------------------------------------------------------
struct TuneFile {                       // 80 bytes, from a table (0C31DF04)
    char name[64];
    std::uint32_t command,unknown_68;
    std::int32_t pace;                  // 72   not 0: load it little by little
    std::int16_t volume,unknown_78;     // 76
};
struct Tune {                           // 40 bytes
    std::int32_t slot;
    std::uint8_t playing,unknown_5[3];
    std::uint32_t command,unknown_12,data;                  // 8
    std::uint8_t loading,unknown_21;    // 20
    std::int16_t unknown_22,volume;     // 22   always 8, volume
    std::uint8_t unknown_26[2];
    std::int32_t which;                 // 28   number in the table, -1: none
    std::uint8_t loaded,wants_start,repeat_volume,unknown_35;                   // 32
    std::int32_t delay;                 // 36
};
static_assert(sizeof(Tune)==40&&offsetof(Tune,which)==28);
bool choose_tune(Tune& t,int which,const TuneFile* files,SlotsInUse& slots,ChipCommands& chip);           // 0C142A60  false: it is loaded already
void load_tune(Tune& t,int which,const TuneFile* files,SlotsInUse& slots,ChipCommands& chip);             // 0C142B00
void start_tune(Tune& t);               // 0C142FC0
void stop_tune(Tune& t,const SlotsInUse& slots,ChipCommands& chip);                // 0C143140
void set_tune_volume(Tune& t,int volume,ChipCommands& chip);   // 0C143100
bool unload_tune(Tune& t,SlotsInUse& slots,ChipCommands& chip);                    // 0C142F00
void update_tune(Tune& t,std::int32_t& times_sent,const SlotsInUse& slots,ChipCommands& chip);            // 0C143060  times_sent: 0C31EB34

// ---- Streams ------------------------------------------------------------------------------------------------------------------------------
struct StreamFile {                     // 72 bytes, from a table (0C31F250)
    char name[64];
    std::int32_t repeat;                // 1: from the beginning again. The songs in a race do, except two
    std::uint8_t stereo,unknown_69;     // 68
    std::int16_t volume;                // 70   0 to 127
};
struct StreamPorts {                    // two ports are one stereo recording
    std::uint8_t busy[8];               // 0C8FF274
    std::uint8_t stereo[8];             // 0C8FF27C
};
int free_port(const StreamPorts& p,bool stereo);            // a part of choose_stream below
struct StreamHelp {
    virtual void forget_all()=0;        // 0C1CFDE0
    virtual std::uint32_t address_of(const char* path)=0;   // 0C04CE00
    virtual bool prepare(int port,std::uint32_t address,int repeat)=0;          // 0C1CF960
    virtual void begin(int port)=0;     // 0C1CF9A0
    virtual void stop(int port)=0;      // 0C1CFA00
    virtual void release(int port)=0;   // 0C1CFA40
    virtual void set_volume(int port,int volume)=0;         // 0C1CFA80
    virtual void fade(int port,int from,int to,int wait)=0; // 0C1CFBE0, start_fade()
protected:
    ~StreamHelp()=default;
};
struct Stream {std::int32_t port;std::uint8_t playing,unknown_5[3];std::int32_t which,volume;};         // 16 bytes
void choose_stream(Stream& s,int which,const StreamFile* files,StreamPorts& ports,StreamHelp& help);    // 0C14DA20
void begin_stream(Stream& s,StreamHelp& help);              // 0C14DCE0
void stop_stream(Stream& s,StreamHelp& help);               // 0C14DD40
void release_stream(Stream& s,StreamPorts& ports,StreamHelp& help);             // 0C14DC40
void replace_stream(Stream& s,int which,const StreamFile* files,StreamPorts& ports,StreamHelp& help);   // 0C14D9E0
void set_stream_volume(Stream& s,int volume,StreamHelp& help);                  // 0C14DD80
void fade_stream_out(const Stream& s,int wait,StreamHelp& help);                // 0C14DE40
void fade_stream_back(const Stream& s,StreamHelp& help);    // 0C14DDA0

struct StreamPort {std::int32_t volume;std::uint32_t changed,newest_fade[2],address,playing;};          // 24 bytes, 0CAE85F8
struct StreamFade {std::uint32_t previous,next,routine;float now,target,step;std::int32_t left,wait;};  // 32 bytes. Several can run on one port, the newest first
void start_fade(StreamFade& f,const StreamPort& p,int from,int to,int wait);    // 0C1CFBE0  from: -1 = as loud as it is
bool update_fade(StreamFade& f,StreamPort& p);              // 0C1CFB60  true: finished

// ---- Which sounds are there ---------------------------------------------------------------------------------------------------------------
enum class Sounds : std::int32_t {Attract=0,Menus=1,Result=2,Challenger=3,Race=4,Ending=5,Unused=6};    // names are ours. Challenger: silence
struct SoundSetContents {std::uint32_t banks;std::int32_t count;std::uint32_t tune,stream;};            // 0C31DE94, seven of them
struct SoundManager {
    std::int32_t& current;              // 0C31DE58
    virtual void release_engine()=0;    // 0C142680
    virtual void remove_tune()=0;       // 0C142EA0  0C31DE08
    virtual void remove_bank(int n)=0;  // 0C143280  0C8FF1CC, six of them
    virtual void remove_stream()=0;     // 0C14DCA0  0C31DE0C
    virtual void quiet_tyres()=0;       // see sound/tyre_sound.h
    virtual void add_bank(int n,int file)=0;                // 0C143240, and full volume
    virtual void add_tune()=0;          // 0C142940
    virtual void add_stream()=0;        // 0C14D9A0
protected:
    explicit SoundManager(std::int32_t& c):current(c){}
    ~SoundManager()=default;
};
void change_sounds(SoundManager& m,Sounds set,const SoundSetContents& contents,const std::int32_t* banks);        // 0C1416A0  "iSndMgr::ChangeSndSeq(%d)"
}   // namespace idas3
