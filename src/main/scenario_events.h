#ifndef MAIN_SCENARIO_EVENTS_H
#define MAIN_SCENARIO_EVENTS_H

#include "scenario.h"
#include <rand.h>
#include "heart_monitor.h"
#include "status_panel.h"
#include "locator.h"
#include "number_panel.h"
#include "found_list.h"
#include "script_enemy.h"
#include "common_script.h"
#include "effect_sprite.h"
#include "stage_map.h"
#include "card_reader.h"
#include "keypad.h"

/* The screens of the events; all but the first two are in the overlays of the stages */
class CardScreen : public Screen {
public:
    u8 unk30[0x14C];

    CardScreen(s32 type, s32* result);
};

class TerminalScreen : public Screen {
public:
    u8 unk30[0x370];

    TerminalScreen(s32 type, s32* result);
};

class SystemScreen : public Screen {
public:
    u8 unk30[0x244];

    SystemScreen(s32 type, s32* result);
};

class PlateScreen : public Screen {
public:
    u8 unk30[0x14C];

    PlateScreen(s32 type, s32* result);
};

class PhotoScreen : public Screen {
public:
    u8 unk30[0x140];

    PhotoScreen(s32 type, s32* result);
};

class TimerScreen : public Screen {
public:
    u8 unk30[0x1B8];

    TimerScreen(s32 type, s32* result);
};

class MissileScreen : public Screen {
public:
    u8 unk30[0x18C];

    MissileScreen(s32 type, s32* result);
};

class ItemScreen : public Screen {
public:
    u8 unk30[0x258];

    ItemScreen(s32 type, s32* result);
};

class ItemScreen3 : public Screen {
public:
    u8 unk30[0x258];

    ItemScreen3(s32 type, s32* result);
};

class ItemScreen2 : public Screen {
public:
    u8 unk30[0x15C];

    ItemScreen2(s32 type, s32* result);
};

class SlotScreen : public Screen {
public:
    u8 unk30[0x14C];

    SlotScreen(s32 type, s32* result);
};

class SafeScreen : public Screen {
public:
    u8 unk30[0x150];

    SafeScreen(s32 type, s32* result);
};

class BreakerScreen : public Screen {
public:
    u8 unk30[0x154];

    BreakerScreen(s32 type, s32* result);
};

class SwitchScreen : public Screen {
public:
    u8 unk30[0x150];

    SwitchScreen(s32 type, s32* result);
};

class KeyScreen : public Screen {
public:
    u8 unk30[0x1D0];

    KeyScreen(s32 type, s32* result);
};

class PlanScreen : public Screen {
public:
    u8 unk30[0x140];

    PlanScreen(s32 type, s32* result);
};

class CaseScreen : public Screen {
public:
    u8 unk30[0x1D0];

    CaseScreen(s32 type, s32* result);
};

class DeviceScreen : public Screen {
public:
    u8 unk30[0x1F8];

    DeviceScreen(s32 type, s32* result);
};

class BombScreen : public Screen {
public:
    u8 unk30[0x920];

    BombScreen(s32 type, s32* result, FileLoader* loader);
};

class WireScreen : public Screen {
public:
    u8 unk30[0x418];

    WireScreen(s32 type, s32* result);
};

class ContainerScreen : public Screen {
public:
    u8 unk30[0x158];

    ContainerScreen(s32 type, s32* result);
};

class PowerScreen : public Screen {
public:
    u8 unk30[0x1BC];

    PowerScreen(s32 type, s32* result);
};

class LeverScreen : public Screen {
public:
    u8 unk30[0x15C];

    LeverScreen(s32 type, s32* result);
};

class CockpitScreen : public Screen {
public:
    u8 unk30[0xD00];

    CockpitScreen(s32 type, s32* result);
};

class MailScreen : public Screen {
public:
    u8 unk30[0x14C];

    MailScreen(s32 type, s32* result);
};

class CoatScreen : public Screen {
public:
    u8 unk30[0x140];

    CoatScreen(s32 type, s32* result);
};

class CardWriterScreen : public Screen {
public:
    u8 unk30[0x1B4];

    CardWriterScreen(s32 type, s32* result);
};

class EndoscopeScreen : public Screen {
public:
    u8 unk30[0x150];

    EndoscopeScreen(s32 type, s32* result);
};

class PackScreen : public Screen {
public:
    u8 unk30[0x184];

    PackScreen(s32 type, s32* result);
};

class BloodScreen : public Screen {
public:
    u8 unk30[0x784];

    BloodScreen(s32 type, s32* result);
};

/* Volumes of the channels of a tune */
struct TuneMix {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 time;
    s16 unk08;
};

extern TuneMix D_800CA414[];
extern s16 D_800CA3C4[][17];
extern u8 D_800CA434[];
extern u32 D_800CA438[];
extern u32 D_800CA444[][5];
extern u8 D_800CA55C[][2];
extern s8 D_800C87F8[];
extern u8 D_800C74E7;
extern s8 D_800C7FFC; /* the sound works without its task */
extern s16 D_800D84F4;
extern s16 D_800D84F6;
extern s8 D_800D84F8;
extern s8 D_800D84F9;
extern s8 D_800D84FA;
extern s16 D_800D84FC;
extern s32 D_800D8500[];
extern void* D_800D8504[];
extern s16 D_800D8510;
extern s32 D_800D8514[];
extern u32 D_800D8534[];
extern s16 D_800D8548;
extern s32 D_800D8554[];
extern u32 D_800D8594[];

/* Scripts of the stages */
extern "C" {
s32 func_800D90E0();
s32 func_800DE2F8();
s32 func_800DFD9C();
s32 func_800DCFDC();
s32 func_800DF0D0();
s32 func_800DFAD0();
s32 func_800E0D90();
s32 func_800DD5EC();
s32 func_800DF6D8();
s32 func_800DC258();
s32 func_800DCDF0();
s32 func_800DEA94();
s32 func_800DFC2C();
s32 func_800DBDE8();
s32 func_800DC29C();
s32 func_800DC6F0();
s32 func_800DFA3C();
s32 func_800DDD58();
s32 func_800DE6E4();
s32 func_800DC740();
s32 func_800DE0E8();
s32 func_800DCE64();
s32 func_800DDB34();
s32 func_800DEA74();
s32 func_800DEE94();
s32 func_800D8E14();
s32 func_800DC658();
s32 func_800DCF50();
s32 func_800DD7C8();
s32 func_800DDBD8();
s32 func_800DE468();
s32 func_800DF574();
s32 func_800DF96C();
s32 func_800DFEF0();
s32 func_800E0594();
s32 func_800E5318();
s32 func_800E1928();
s32 func_800E5A3C();
s32 func_800E2F94();
s32 func_800E44D8();
s32 func_800E2E00();
s32 func_800E25EC();
s32 func_800E27EC();
s32 func_800E25A4();
s32 func_8009C900();
void func_8006C3C4(s32 mask, const char* format, ...);
void func_8006C3D8(s32 mask, s32 x, s32 y, s32 color, const char* format, ...);
}

#endif /* MAIN_SCENARIO_EVENTS_H */
