// Presents the game's memory to the readable driving code.
#pragma once
#include "../driving/driving.h"
#include "sh4_test_cpu.h"

namespace verify {
using namespace sh4;
#ifndef IDAS3_OVERLAY
#define IDAS3_OVERLAY
template<class T>T& overlay(Memory& m,u32 address){note_layout<T>(address);return *reinterpret_cast<T*>(m.at(address,4));}
#endif
class DrivingView{
    Memory& m;
    const idas3::HandlingTable* table(u32 a){return reinterpret_cast<const idas3::HandlingTable*>(m.at(a,4));}
    std::int32_t word(u32 a){return static_cast<std::int32_t>(m.r32(a));}
    template<class T>T& at(u32 a){return overlay<T>(m,a);}
public:
    idas3::DrivingTables tables;idas3::DrivingSettings settings;idas3::HandlingScales scales;idas3::TyreSquealRequest squeal;idas3::Driving d;
    explicit DrivingView(Memory& memory):m(memory),
        tables{table(0x0c28451c),table(0x0c285124),table(0x0c285610),table(0x0c285afc),table(0x0c285fe8),table(0x0c2864d4),
        table(0x0c2869c0),table(0x0c286eac),table(0x0c287398),table(0x0c287884),table(0x0c287d70),
        &at<idas3::CourseLength>(0x0c283e88),&at<idas3::CarDimensions>(0x0c283f18),&at<idas3::WallDragSpec>(0x0c284f80),
        &at<idas3::GearCurve>(0x0c28825c),&at<idas3::EngineSpec>(0x0c28830c),&at<float>(0x0c28866c)},
        settings{word(0x0c901654),word(0x0c9015cc),word(0x0c9015f0),word(0x0c9015c4),word(0x0c9015f4),word(0x0c9015e0),
        word(0x0c9015e4),word(0x0c9015d4),m.rf(0x0c901650),word(0x0c9015e8),word(0x0c9015c8),word(0x0c90164c),word(0x0c2f4bc8),
        u16(m.r16(0x0c92f0e0)),u16(m.r16(0x0c92f0e2)),u16(m.r16(0x0c92f0e4)),u8(m.r8(0x0c92ed40)),
        &at<idas3::Vec3>(m.r32(0x0c901728)),(m.r32(m.r32(0x0c900954)+80)&0x8000)!=0},
        scales{m.rf(0x0c900e40),m.rf(0x0c8ff380),m.rf(0x0c900ec0),m.rf(0x0c900e54),m.rf(0x0c90094c),m.rf(0x0c900e4c),
        m.rf(0x0c900e30),m.rf(0x0c900ef8),m.rf(0x0c900eb0)},
        squeal{m.r8(0x0c31de55)==1,word(0x0c31de5c),word(0x0c31de60),m.rf(0x0c8ff1c0),u8(m.r8(0x0c8ff1c8))},
        d{at<idas3::PlayerCar>(0x0c900f00),at<idas3::Drivetrain>(0x0c900e84),at<idas3::DrivingWork>(0x0caa9870),at<idas3::DriveReport>(0x0c91fb0c),squeal,settings,scales,tables,word(0x0c900ebc)}{}
    void finish(){                              // the tyre squeal request is scattered over memory, so copy it back
        m.w32(0x0c31de5c,squeal.value);m.w32(0x0c31de60,squeal.surface);m.wf(0x0c8ff1c0,squeal.strength);m.w8(0x0c8ff1c8,squeal.requested);
    }
};
}   // namespace verify
