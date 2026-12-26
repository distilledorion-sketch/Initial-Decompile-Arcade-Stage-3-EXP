// The still pictures of the show while nobody plays: how long each one stays and how it fades. SHOW.md has the whole order.
#pragma once
#include <cstddef>
#include <cstdint>

namespace idas3 {

// Notices that fade in from black, stay, and fade out again: "caution" and, in one country, the two rating notices.
struct NoticeTiming {std::int32_t fade_in,stay,fade_out,black;};          // updates; black: how much longer nothing is shown
constexpr NoticeTiming kCautionTiming{30,120,30,0},kRatingTiming{30,210,30,3};              // 0C2EFF14, 0C3796E8
struct NoticeScreen {
    enum Phase : std::int32_t {FadingIn,Staying,FadingOut} phase;
    std::int32_t updates;               // in this phase
};
struct NoticePicture {bool shown;std::int32_t darkness;bool finished;};   // darkness 0 to 255
NoticePicture update_notice(NoticeScreen& n,const NoticeTiming& t);        // 0C039BC0, 0C1CDC80, 0C1CE3E0

// The big title: 15 seconds, the last one of them fading out.
struct TitlePicture {std::int32_t darkness;bool finished;};
TitlePicture update_title(std::int32_t& updates);                          // 0C083DC0

// Rosso, who made the game: six and a half seconds. Nothing skips it.
struct RossoPicture {
    std::int32_t model;                 // a model per update; the logo itself is a flat picture
    bool logo;
    std::int32_t white;                 // 0 to 255, a flash over the picture; -1 none
    std::int32_t background;            // brightness; -1: leave it
    bool jingle,finished;
};
RossoPicture update_rosso_logo(std::int32_t& updates);                     // 0C073960

// Sega: at least four seconds. This is where the cabinet loads, and where two linked cabinets wait for each other.
struct SegaLogo {
    enum Phase : std::int32_t {FadingIn,Loading,WaitingForPartner,Staying,FadingOut,CleaningCard,Finished} phase;
    std::int32_t updates,darkness;
    std::uint32_t colour;               // it comes from black and goes to white, which is where Rosso's begins
};
struct SegaLogoHost {
    virtual bool next_screen_loaded()=0;                    // 0C02E620
    virtual bool partner_is_behind()=0;                     // 0C073F60
    virtual void tell_partner(std::int32_t state)=0;        // 2, 3, 4
    virtual void begin_card_cleaning()=0;                   // 0C0B0B20
    virtual bool card_reader_present()=0;                   // 0C0B0AE0
    virtual bool card_reader_ready()=0;                     // 0C0B3140
    virtual void finish()=0;
protected:
    ~SegaLogoHost()=default;
};
void update_sega_logo(SegaLogo& s,SegaLogoHost& host);                     // 0C0746E0

// ---- The same screens as they lie in memory ---------------------------------------------------------------
// All begin with the 84 bytes of a part of the show (AAdvSubSeq); `show` is the part they belong to.
struct NoticeInMemory {                 // ACaution and the two rating notices, 352 bytes
    std::uint8_t unknown_0[76];std::uint32_t show,unknown_80;
    std::int32_t updates,phase;         //  84  NoticeScreen
    std::uint8_t unknown_92[240];
    std::uint32_t sheet,cover;          // 332  iSprPol, iFader
    std::uint8_t unknown_340[12];
};
struct TitleInMemory {                  // ATitleMain, 352 bytes
    std::uint8_t unknown_0[76];std::uint32_t show,unknown_80;
    std::int32_t updates;               //  84
    std::uint8_t unknown_88[240];
    std::uint32_t sheet,second_sheet,cover;                 // 328  the second sheet is the film's; only its picture 45 is used here, AUSTRALIAN VERSION, if the board is made for country 4
    std::uint8_t unknown_340[12];
};
struct RossoLogoInMemory {              // ARossoLogo, 352 bytes
    std::uint8_t unknown_0[76];std::uint32_t show,unknown_80;
    std::int32_t updates;               //  84
    std::uint32_t models,sheet,cover;   //  88
    std::uint8_t unknown_100[252];
};
struct SegaLogoInMemory {               // ASegaLogo, 384 bytes
    std::uint8_t unknown_0[76];std::uint32_t show,unknown_80;
    std::int32_t updates;               //  84
    std::uint8_t unknown_88[240];
    std::uint32_t sheet,cover;          // 328
    std::int32_t phase,darkness;        // 336  SegaLogo
    std::uint32_t colour;               // 344
    std::uint8_t unknown_348[36];
};
static_assert(sizeof(NoticeInMemory)==352&&sizeof(TitleInMemory)==352&&sizeof(RossoLogoInMemory)==352&&sizeof(SegaLogoInMemory)==384&&offsetof(SegaLogoInMemory,phase)==336);
}   // namespace idas3
