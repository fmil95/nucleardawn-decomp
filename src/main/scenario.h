#ifndef MAIN_SCENARIO_H
#define MAIN_SCENARIO_H

/* What the class Scenario of game.h works with */

#include "game.h"
#include "area.h"
#include "route_finder.h"
#include "sound.h"
#include "menu.h"
#include "item_bag.h"
#include "player_tools.h"
#include "stream_task.h"
#include "message_task.h"
#include "effect.h"
#include "ambient_sound.h"
#include "option_screen.h"
#include "stage_walls.h"
#include "spline.h"
#include "create.h"
#include "light_create.h"
#include "pickup.h"
#include "panorama.h"
#include "scene_info.h"
#include "script_enemy.h"
#include "screen_fade.h"
#include "found_list.h"
#include "hit_models.h"
#include "debug_printer.h"
#include "angle.h"
#include "vector_tools.h"
#include "area_data.h"
#include "game_menu.h"
#include "travel_text.h"
#include "caption.h"
#include "alert_mark.h"
#include "main_parts.h"
#include "matrix.h"
#include "number_panel.h"
#include "stage_map.h"
#include "time_limit.h"
#include "system.h"
#include "item_message.h"
#include "scratch_stack.h"
#include "skeleton.h"
#include "model_data.h"
#include <abs.h>

/* Which part of an area another camera shows, from the tables of the stages */
struct CameraPlace {
    s32 unk00;
    s32 no;
    s32 unk08;
    s32 file;
    s32 area;
};

/* The files of the area */
struct SceneFiles {
    SceneInfo* info;
    SceneInfo* data;
    SceneInfo* extra;

    void Wait() {
        while (!data->func_8007F414()) {
            VSync(0);
        }
    }
    void Free() {
        if (data != NULL) {
            data->func_8007ECDC();
            delete data;
            data = NULL;
        }
    }
};

/* What is outside of the train, in an overlay */
class Outside : public Task {
public:
    u8 unk1C[0x40];

    Outside(Task* parent, u32 kind); /* func_800DB2C8 */
};

/* Text at the start of a stage, in an overlay */
class StageCaption : public Task {
public:
    u8 unk1C[0x29C];

    StageCaption(Task* parent, s32 id, const char** lines, s32 duration, Task* owner, s32 kind); /* func_800E1928 */
};

/* The end of the game, in another one */
class Ending : public Task {
public:
    u8 unk1C[0x60];

    Ending(); /* func_800E1804 */
};

struct AreaState {
    u8 unk00;
    u8 unk01; /* the area stays loaded */
    u8 program; /* overlay */
    u8 unk03[5];
    s32 unk08;
    const char* name; /* of the overlay */
};

extern AreaState D_800C8280[];
extern SceneFiles D_800CA2E8;
extern SceneInfo* D_800CA2EC; /* its data */
extern SceneInfo* D_800CA2F0;
extern s32 D_800CA3B8;
extern s32 D_800D84AC;
/* Files of a person that holds a weapon */
struct HandFiles {
    u8 files[2]; /* 0xFF: none */
    u8 scene;    /* same */
    u8 unk03[0x19];
    s32 models;
    u8 unk20[8];
};

/* What the camera of an area turns to */
struct CameraScreens {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
};

extern s8 D_800C7FFC; /* the sound works without its task */
/* Where the player starts in an area */
struct StartPlace {
    s16 sector;
    u16 angle;
};

extern HandFiles D_800CC698[][2][20]; /* for each person and clothes */
extern CameraPlace* D_800D84B0;
extern CameraPlace* D_800D84B4;
extern CameraScreens D_800D84C0;
/* what the person holds, for the loading */
extern s32 D_800D8498; /* weapon */
extern s32 D_800D849C; /* person, -1: none */
extern s32 D_800D84A0; /* clothes */
extern s32 D_800D84A4; /* hand */
/* How far the camera turns away from the player to the thing */
extern s16 D_800D8484; /* up */
extern s16 D_800D8486; /* to the side */
extern s8 D_800D8488;  /* step of the looking around */
extern s16 D_800D848A; /* how fast it turns */
extern s32 D_800D848C; /* frames in the step */
extern s16 D_800D8494; /* step of the loading */
extern s16 D_800D8496; /* its frames */
struct Offset {
    s16 x;
    s16 y;
    s16 z;
};

extern const Offset D_800CA1F4[4]; /* places around the player */
extern s16 D_800D84D0; /* files in the list */
extern s16 D_800D84D2; /* step of the loading */
extern s32 D_800D84D8[2];
extern s32 D_800D84E0;
extern u8* D_800CA25C[]; /* secret codes of the pad: NULL: end */
extern u32 D_80012FD0;
extern u32 D_80012FD4;
extern u32 D_80012FD8;
extern s16 D_800D84A8; /* frames until the fade */
extern s16 D_800D84AA; /* frames until the scene changes */
extern s16 D_800D8480; /* step of loading a scene */
extern s32 D_800D8490; /* step of opening it */
extern s32 D_800D84E0;
extern s32 D_800D84E4;
extern s16 D_800D84E8;
extern s16 D_800C9FA0;

/* Where the camera is in each mode */
struct CameraMode {
    s16 options;
    s16 pos[3];    /* relative to the player */
    s16 target[3];
    s16 speed;     /* 0x1000: at once */
};

extern s8 D_800CA388; /* fixed place for the camera: the area */
extern Vec3 D_800CA38C;
extern CameraMode D_800C9FA4[];
extern s16 D_800C9F9A; /* speeds of the camera */
extern s16 D_800C9F9C;
extern s16 D_800C9F9E;
extern SVec D_800CC604; /* added to the angles of the camera */
extern void* D_800CA398;
extern const s16 D_80015FB4[2][8];
extern const s16 D_80015FD4[10][8];
/* How a sound changes with the distance: [1] with the area loaded */
struct SoundLevels {
    s16 far[2];
    s16 near[2];
    s16 high[2]; /* levels */
    s16 low[2];
};

extern const s16 D_80016074[8];
extern const s16 D_80016084[6];
extern char D_80015D30[];

extern "C" {
Task* func_8007C2CC(Task* parent, u32 id, s32 a, s32 no, s32 b, s32 c);
s32 func_80067D50(s32 isStopping, const char* text, ...);
s32 func_80067D64(s32 mask, const char* text, ...);
s32 func_80067D78(s32 mask, s32 color, const char* text, ...);
void func_80063464(ObjList* list, RECT* area, s32 kind, CVECTOR color, s32 isFilled);
s32 func_800632A8(Vec3* pos, s16 width, s16 height, RECT* out, s32* depth);
s32 func_80067C2C(Scenario* scenario); /* the member unk10 */
void func_80067C38(Scenario* scenario, s16 n);
struct Bone* func_80067C40(struct BoneList* list, s32 no); /* Get */
void func_80067C88(u32 xy, u32 z);
void func_80067CA4(const Vec3* v);
s32 func_80058C2C(EnemyParam* param, Task* parent, s32 pri); /* create an enemy, 0: it was not possible (enemy_create.h) */
void func_800DACB0(void* outside);
void func_800DAD20(void* outside, s32 kind);
void func_800DBC9C(void* outside);
void func_800DBD10(void* outside);
void func_80067B8C(void);
ModelData* func_80067C98(Resource* model); /* Resource::GetModel */
void func_80075D60(CollisionManager* manager, Vec3* pos, Vec3* out, s32 area);
void func_80075FCC(CollisionManager* manager, Vec3* pos, Vec3* out, s32 area);
}

extern s8 D_800CA2DC;
extern s8 D_800CA2DD;
extern s8 D_800CA2DE;
extern s8 D_800CA2DF;
extern s8 D_800CA2E0;
extern s8 D_800CA2E1;
extern s8 D_800CA2E2;
extern RECT D_800CA284;
extern RECT D_800CA28C;
extern RECT D_800CA294;
extern RECT D_800CA29C;
extern RECT D_800CA2A4;
extern RECT D_800CA2AC;
/* Places of pictures that a movie is drawn over, and where they are kept */
extern RECT D_800CA2B4;
extern RECT D_800CA2BC;
extern RECT D_800CA2C4;
extern RECT D_800CA2CC;
extern RECT D_800CA2D4;
/* Priorities of what is drawn */
extern s32 D_800C9F8C;
extern s32 D_800C9F90;
extern s32 D_800C9F94;
extern s16 D_800D8482; /* step of the loading of the program */
extern s16 D_800D84EA;
extern s16 D_800D84EC;
extern s16 D_800D84EE;
extern s8 D_800C74C8;
extern s32 D_800C74CC;
extern s32 D_800C74D0;
extern MusicTask* D_800CA39C;
extern Vec3 D_800CA3A0;
extern Vec3 D_800CA3AC;
extern FileLoader* D_800C74DC; /* loads the files of the areas */
extern s32 D_800C5638; /* the time of the demo is limited */

#endif /* MAIN_SCENARIO_H */
