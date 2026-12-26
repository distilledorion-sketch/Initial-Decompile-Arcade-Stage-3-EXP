// The first draft of the story, still in the program: eleven screens that are mostly a line of plain text. **Nothing creates them.** The story of the finished game (0C08C..., 0C08D...)
// fills only the places 0 to 7, 14, 16 and 17 of its list of scenes; these belong to 1, 6, 7 and 8 to 15, see `Scene` in rivals.h. `next_scene` still knows their order.
//
// They show how the story was planned: an opponent appears; after a win "Conquest this pass.", three scenes with him, "Continue?", "Buttle with this rival?"; a card is sold at the end.
#pragma once
#include <cstdint>

namespace idas3 {

// ---- One line of text, until START or five seconds ---------------------------------------------------------------------------------------------------------
// "Conquest this pass." 0C092A20, "Rival Scene1" 0C093380, "Presented by Katsuyasu Ando" 0C094B00 (the ending), "Bought card..." 0C094F80. Returns true when it is over.
bool update_text_screen(std::int32_t& updates,bool start);

// ---- Text and the opponent as a figure ------------------------------------------------------------------------------------------------------------------------
// "Rival Appear" 0C08F780: six seconds; the figure rises from 55 (?) below its place in the first one. "Rival Scene2" 0C0939C0, "Rival Scene3" 0C0940C0: three seconds. The model of the
// figure was /driveA/model/charascene/charascene.
constexpr std::int32_t kAppearUpdates=360,kSceneUpdates=180;
bool update_figure_screen(std::int32_t& updates,std::int32_t length,bool start);
float figure_below(std::int32_t updates);                   // how far, only for "Rival Appear"

// ---- Two questions, answered with the wheel --------------------------------------------------------------------------------------------------------------------
// "Continue?" 0C092E80, 10 seconds. "Buttle with this rival?" 0C094600, 5 seconds. Left is YES, right is NO (AVisitContinue::Exec: the answer is 1 while the wheel's reading at 0C92F0E0 is below the middle, and wheel_position puts low readings on the left); START confirms.
struct DraftQuestion {
    bool yes;std::int32_t updates_left;
    bool shows_yes;std::int32_t seconds;                    // what is on the screen: the answer of the update before
};
enum class DraftAnswer {None,Yes,No};
constexpr std::int32_t kDraftContinue=600,kDraftBattle=300;
// `no_when_late`: "Continue?" becomes NO when the time is up, the other question keeps its answer.
DraftAnswer update_question(DraftQuestion& q,bool wheel_is_right,bool start,bool no_when_late);
}   // namespace idas3
