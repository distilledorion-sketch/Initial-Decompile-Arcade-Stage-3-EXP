// Presents the game's memory to the readable rival code.
#pragma once
#include "test_course.h"
#include "../driving/driving.h"
#include "../rival/rival.h"

namespace verify {
class RivalView{
    Memory& m;
    s32 word(u32 a){return s32(m.r32(a));}
    template<class T>T& at(u32 a){return overlay<T>(m,a);}
    static constexpr u32 kPlayer=0x0c900f00,kState=0x0c901c6c+716,kShown=0x0c90172c+168,kProbes=0x0caa9764,kFound=0x0caa9864,kOpponent=0x0caa9868,kUpdates=0x0caa986c,kLength=0x0c271618;
public:
    idas3::RivalTables tables;idas3::RivalSettings settings;idas3::RoadMesh road;idas3::RivalDriving d;
    explicit RivalView(Memory& memory):m(memory),
        tables{&at<const s32[1000]>(0x0c2724a4),&at<idas3::CourseLength>(kLength),&at<idas3::CarShape>(0x0c2716a8),&at<idas3::RivalTuning>(0x0c271cac),
            &at<idas3::PaceWindow>(0x0c271e2c),&at<const idas3::PaceSection[2]>(0x0c271f2c),&at<float>(0x0c27222c),&at<float>(0x0c27230c),&at<float>(0x0c272354),
            &at<s32>(0x0c27239c),&at<float>(0x0c2723e4)},
        settings{word(kOpponent),word(0x0c9015f8),word(0x0c9015cc),word(0x0c9015d0),word(0x0c901644),&at<s32>(0x0c901604),&at<idas3::Vec3>(m.r32(0x0c901728))},
        road(course(memory)),
        d{at<idas3::RivalCar>(kState),at<idas3::CarSnapshot>(kShown),at<idas3::PlayerCar>(kPlayer),at<idas3::CarSnapshot>(m.r32(0x0c900954)),
            &at<idas3::RoadProbe>(kProbes),at<s32>(kFound),at<s32>(kUpdates),settings,tables,road}{}
};
}   // namespace verify
