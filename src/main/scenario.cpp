#pragma implementation "scene_root.h"

#include "main/scenario.h"
#include "main/scene_root.h"
#include "resource_list_code.h"
#include <inline_c.h>
#include "gte_ext.h"

#ifdef PLATFORM_PC
/* Called without a declaration, which old versions of g++ allow */
extern "C"
{
int func_8004DF6C(...);
int func_8004E19C(...);
ColliderBase* func_800764B4(...);
int func_800701BC(...);
int func_80044978(...);
void func_80067CDC(RefPtr<RefObj>* ref);
}
#endif

static s16 D_800D8480; /* step of loading a scene */
static s16 D_800D8482; /* step of the loading of the program */
static s16 D_800D8484; /* up */
static s16 D_800D8486; /* to the side */
static s8 D_800D8488; /* step of the looking around */
static s16 D_800D848A; /* how fast it turns */
static s32 D_800D848C; /* frames in the step */
static s32 D_800D8490; /* step of opening it */
static s16 D_800D8494; /* step of the loading */
static s32 D_800D8498; /* weapon */
static s32 D_800D849C; /* person, -1: none */
static s32 D_800D84A0; /* clothes */
static s32 D_800D84A4; /* hand */
static s16 D_800D84A8; /* frames until the fade */
static s32 D_800D84AC;
static CameraPlace* D_800D84B0;
static CameraPlace* D_800D84B4;
static CameraScreens D_800D84C0;
static s16 D_800D84D0; /* files in the list */
static s16 D_800D84D2; /* step of the loading */
static s32 D_800D84D8[2];
static s32 D_800D84E0;
static s32 D_800D84E4;
static s16 D_800D84E8;
static s16 D_800D84EA;
static s16 D_800D84EC;
static s16 D_800D84EE;

FileIndex* D_800C9F1C = NULL;

s16 D_800C9F20[54] = {
    960, 0, -152, 80, 960, 256, 20, 0, 960, 24, 88, 80, 960, 256, 4, 0, 972, 24, -152, 93, 960,
    256, 16, 0, 960, 48, 40, 93, 960, 256, 8, 0, -160, 78, 320, 28, 16448, 64, 0, 31, 992,
    1023, 31744, 31775, 32736, 32767, -32768, -32737, -31776, -31745, -1024, -993, -32, -1,
};

s32 D_800C9F8C = 0;
s32 D_800C9F90 = 0;
s32 D_800C9F94 = 0;
s16 D_800C9F98 = 192;
s16 D_800C9F9A = 384;
s16 D_800C9F9C = 4096;
s16 D_800C9F9E = 3840;
s16 D_800C9FA0 = 512;

CameraMode D_800C9FA4[37] = {
    { 0, { 0, -640, 0 }, { 0, 0, 0 }, 192 },
    { 0, { 0, -200, 0 }, { 0, 0, 0 }, 192 },
    { 0, { 0, 0, 0 }, { 0, 0, 0 }, 192 },
    { 0, { 0, 0, 0 }, { 0, 0, 0 }, 192 },
    { 0, { 0, 0, 0 }, { 0, 0, 0 }, 192 },
    { 0, { 0, -640, 0 }, { 0, 0, 0 }, 192 },
    { 0, { 0, -640, 0 }, { 0, 0, -256 }, 192 },
    { 0, { 0, -640, 0 }, { 0, 0, -256 }, 192 },
    { 0, { 0, -400, 2048 }, { 600, -600, 1024 }, 192 },
    { 0, { 0, -400, 2048 }, { 600, -600, 1024 }, 192 },
    { 0, { 0, -200, -2400 }, { 0, -1200, -1600 }, 192 },
    { 0, { 0, -200, -2400 }, { 0, -1200, -1600 }, 192 },
    { 0, { 0, 0, 1024 }, { 0, 0, 0 }, 192 },
    { 0, { 0, 0, 1024 }, { 0, 0, 0 }, 192 },
    { 0, { 0, 0, 1024 }, { 0, 0, 0 }, 192 },
    { 0, { 0, 0, 1024 }, { 0, 0, 0 }, 192 },
    { 4, { 0, -200, 0 }, { 0, 0, 4500 }, 192 },
    { 4, { 0, -200, 0 }, { 0, 0, 4500 }, 192 },
    { 0, { 0, -400, 4000 }, { 3000, 0, 3000 }, 192 },
    { 0, { 0, -400, 4000 }, { 3000, 0, 3000 }, 192 },
    { 0, { 0, -400, 512 }, { 0, -500, -1120 }, 192 },
    { 0, { 0, -260, 512 }, { 0, -280, -720 }, 192 },
    { 0, { 0, -400, 1024 }, { 0, -384, -1024 }, 384 },
    { 0, { 0, -400, -1024 }, { 0, -384, 1024 }, 384 },
    { 0, { 0, -512, 1024 }, { 128, -128, -256 }, 192 },
    { 0, { 0, -512, -1024 }, { 128, -128, 384 }, 192 },
    { 1, { 0, -320, 0 }, { 3200, -1200, 0 }, 192 },
    { 1, { 0, -320, 0 }, { 8192, -2400, 0 }, 192 },
    { 1, { 0, -1024, 1024 }, { 0, -3000, -2400 }, 192 },
    { 1, { 0, -1024, -1024 }, { 0, -3000, 2400 }, 192 },
    { 0, { -128, 0, 0 }, { 800, -1000, -768 }, 192 },
    { 0, { 0, 0, 1024 }, { 0, 0, 0 }, 1024 },
    { 2, { 0, -512, 1024 }, { 128, -128, -256 }, 192 },
    { 2, { 0, -512, 1024 }, { 0, -600, 1024 }, 512 },
    { 0, { 0, 0, 9 }, { 0, 0, 4096 }, 4096 },
    { 0, { -128, 0, 0 }, { 800, -1000, -768 }, 192 },
    { 0, { -128, 0, 0 }, { 256, -800, -256 }, 192 },
};

Offset D_800CA1F4[4] = { { 0, 0, 768 }, { 256, 0, 256 }, { -256, 0, 256 }, { 0, 0, 1536 } };
unsigned char D_800CA20C[8] = { 12, 4, 4, 4, 4, 4, 255, 0 };
unsigned char D_800CA214[8] = { 12, 7, 7, 7, 4, 255, 0, 0 };
unsigned char D_800CA21C[8] = { 12, 7, 7, 4, 4, 255, 0, 0 };
unsigned char D_800CA224[8] = { 12, 0, 1, 2, 3, 4, 255, 0 };
unsigned char D_800CA22C[8] = { 12, 1, 1, 1, 1, 1, 255, 0 };
unsigned char D_800CA234[8] = { 12, 7, 7, 2, 3, 255, 0, 0 };
unsigned char D_800CA23C[12] = { 12, 11, 10, 11, 10, 0, 1, 0, 1, 255, 0, 0 };
unsigned char D_800CA248[12] = { 12, 11, 10, 11, 10, 0, 1, 2, 3, 255, 0, 0 };
unsigned char D_800CA254[8] = { 2, 0, 1, 2, 3, 255, 0, 0 };

u8* D_800CA25C[10] = {
    D_800CA20C,
    D_800CA214,
    D_800CA21C,
    D_800CA224,
    D_800CA22C,
    D_800CA234,
    D_800CA23C,
    D_800CA248,
    D_800CA254,
    NULL,
};

RECT D_800CA284 = { 512, 0, 128, 256 };
RECT D_800CA28C = { 768, 16, 80, 240 };
RECT D_800CA294 = { 896, 16, 80, 240 };
RECT D_800CA29C = { 768, 255, 256, 1 };
RECT D_800CA2A4 = { 576, 416, 64, 36 };
RECT D_800CA2AC = { 576, 256, 64, 192 };
RECT D_800CA2B4 = { 320, 0, 128, 512 };
RECT D_800CA2BC = { 448, 0, 32, 256 };
RECT D_800CA2C4 = { 512, 0, 32, 256 };
RECT D_800CA2CC = { 448, 256, 32, 256 };
RECT D_800CA2D4 = { 544, 0, 32, 256 };
s8 D_800CA2DC = -1;
s8 D_800CA2DD = 0;
s8 D_800CA2DE = 0;
s8 D_800CA2DF = 0;
s8 D_800CA2E0 = 0;
s8 D_800CA2E1 = 0;
s8 D_800CA2E2 = 0;
Scenario* D_800CA2E4 = NULL;
SceneFiles D_800CA2E8 = { NULL, NULL, NULL };

AreaInfo* D_800CA2F4[32] = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
};

Task* D_800CA374 = NULL;
s32 D_800CA378[4] = { 0, 0, 0, 0 };
s8 D_800CA388 = 0;
Vec3 D_800CA38C = { 0, 0, 0 };
void* D_800CA398 = NULL;
MusicTask* D_800CA39C = NULL;
Vec3 D_800CA3A0 = { 0, 0, 0 };
Vec3 D_800CA3AC = { 0, 0, 0 };
s32 D_800CA3B8 = 0;

/* Another mode, it starts at the first frame */
inline void SetMode(Scenario* scenario, s32 mode, s32 n)
{
    if (scenario->unk34 != mode)
    {
        scenario->frame = 0;
    }
    scenario->unk34 = mode;
    scenario->unk40 = 0;
    scenario->unk3C = 0;
    scenario->unk38 = n;
    switch (scenario->unk34)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        if (scenario->GetPlayer() != NULL)
        {
            scenario->GetPlayer()->unk248 = 0;
            scenario->func_80063B0C(-1, 0x60, 3);
        }
        break;
    }
}

inline ScreenFade* GetFade2() { return (ScreenFade*)&D_800C8004->fade2; }

inline void SetShape(ScreenFade* fade, s32 kind, s32 x, s32 top, s32 bottom)
{
    fade->isVisible = kind;
    fade->x = x;
    fade->top = top;
    fade->bottom = bottom;
}

/* What the camera looks at in the mode 4 */
inline void Scenario::SetLook(s32 x, s32 y, s32 z, s16 kind, s32 time)
{
    if (D_800CC5FC != NULL)
    {
        unk3A8.x = x;
        unk3A8.y = y;
        unk3A8.z = z;
        unk3B8 = kind;
        unk3B4 = time;
        unk3BA = D_800C9FA0;
    }
}

/* The text and the voice are over */
inline s32 IsTalkEnd()
{
    s32 result = 0;

    if ((D_800C74CC == D_800C74D0 || D_800C74C8 != 0) && ~GetFade2()->state == 0)
    {
        result = 1;
    }
    return result;
}

inline s32 IsEnemy(ColliderBase* collider)
{
    s32 result = 0;

    if (collider->kind == 2)
    {
        result = 1;
    }
    else if (collider->kind == 3)
    {
        result = 1;
    }
    return result;
}

/* The screen comes back */
inline void EndFade(Scenario* scenario)
{
    scenario->func_80069D04();
    GetFade2()->func_8004EB64(0xFF, 0, D_800D84EC, 0, GetScreenTable(), 8, 2);
}

inline void LoadRef(HitModelRef* ref, HitModelFile* list, u32 id)
{
    if (ref->info == NULL || ref->Release(list) != NULL)
    {
        ref->Set(list, id);
    }
}

/* Fade of the whole screen */
inline void StartFade(s32 from, s32 to, s32 time, s32 wait, s32 priority, s32 blending)
{
    World* world = D_800C8004;

    ((ScreenFade*)&world->fade)->func_8004EBD0(from, to, time, wait, (OrderTable*)func_80037130(world), priority, blending);
}
/* 1: the area stays loaded */
inline s32 IsLoaded(Scenario* scenario) { return D_800C8280[scenario->func_80064480()].unk01; }

inline void SetView(MATRIX* view)
{
    MATRIX* m = view;

    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
}

/* Turn a matrix like the view and move it there */
inline void Place(MATRIX* view, MATRIX* m)
{
    const Vec3* pos = (Vec3*)m->t;

    func_8004DF6C(view, *pos);
    func_8002FBF8(m);
}

/* Put a point that is relative to a thing in the middle of the view */
inline void MoveCenter(SVECTOR* center)
{
    gte_ldv0(center);
    gte_rtv0tr();
    gte_MoveToTrans();
}

inline MATRIX* GetPart(CollisionManager* manager, s32 area) { return &manager->models[area]->local; }

/* The thing is in the part of the area where the camera is */
inline s32 IsInRoom(Scenario* scenario, const Vec3* pos)
{
    if (IsLoaded(scenario) == 1)
    {
        return 1;
    }
    if (scenario->unk160 != NULL)
    {
        Touch touch;
        Vec3 point;

        point.Set(pos->x, pos->y, pos->z);

        return scenario->unk160->IsInside(&point, &touch);
    }
    return 0;
}

inline s32 GetBase(s32 kind)
{
    if (kind == 0)
    {
        return D_800C9F90;
    }
    return D_800C9F8C;
}

inline s32 GetPriority(Scenario* scenario, s32 kind)
{
    s32 isBack = kind < 0;

    if (isBack)
    {
        if (IsLoaded(scenario) == 0)
        {
            if (kind == 0)
            {
                return D_800C9F90 + D_800C9F94;
            }
            return D_800C9F8C + D_800C9F94;
        }
        return 0;
    }
    if (IsLoaded(scenario) == 0)
    {
        return GetBase(kind);
    }
    return 0;
}

/* Search in the fast memory */
inline s32 FindNearest(s32 area)
{
    SetScratchStack(SCRATCH_END);
    D_800CA2F4[area]->finder->func_8007C068();
    ResetScratchStack();
    return D_800CA2F4[area]->finder->nearest;
}

/* Direction of a place */
inline s16 GetYaw(const Vec3* from, Vec3 to) { return ratan2(to.x - from->x, to.z - from->z); }

inline Vec3 GetCopy(const Vec3* v)
{
    Vec3 copy = *v;

    return copy;
}

/* Another lens for the camera, in degrees */
inline void SetZoom(Scenario* scenario, s32 zoom)
{
    scenario->unk50 = zoom;
    D_800CC5FC->func_8007AF44(zoom * 0x1000 / 360);
}

/* Sounds are heard: the camera shows the place */
inline s32 CanHear(s32 isLoaded)
{
    s32 result = 0;

    if (isLoaded == 0)
    {
        if (D_800CC5FC != NULL && D_800CC5FC->panorama != NULL && D_800CC5FC->panorama->loaded)
        {
            result = 1;
        }
    }
    else
    {
        result = 1;
    }
    return result;
}

inline s32 GetDistance(const Vec3* from, const Vec3* to)
{
    s32 x = to->x - from->x;
    s32 y = to->y - from->y;
    s32 z = to->z - from->z;

    return SquareRoot0(x * x + y * y + z * z);
}

/* 0x1000: closer than far, 0: behind near */
inline s32 GetNear(s32 distance, s32 far, s16 near)
{
    s32 result = 0;

    if (distance < far)
    {
        result = 0x1000;
        if (distance >= near)
        {
            result = ((far - distance) << 12) / (far - near);
        }
    }
    return result;
}

inline s32 GetDirection(Vec3 from, Vec3 to) { return func_8008F974(from, to); }

inline ColliderBase* GetBody(Player* player) { return &player->collider; }

inline s32 GetRoom(Scenario* scenario) { return scenario->unk260->collider.unk1A; }

inline s32 GetScreenDistance()
{
    s32 h;

#ifdef PLATFORM_PC
    gte_getH(h);
#else
    __asm__("cfc2 %0, $26" : "=r"(h));
#endif
    return h;
}

inline void SetFrom(EdgeCollider* floor, s32 a, s32 b)
{
    floor->unk5B = a;
    floor->unk5D = b;
}

inline void SetTo(EdgeCollider* floor, s32 a, s32 b)
{
    floor->unk5C = a;
    floor->unk5E = b;
}

inline s32 GetUnk5C(EdgeCollider* floor) { return floor->unk5C; }

inline s32 GetUnk5D(EdgeCollider* floor) { return floor->unk5D; }

inline s32 GetUnk5E(EdgeCollider* floor) { return floor->unk5E; }

/* A picture of the camera */
struct CameraInfo
{
    u8 unk00[0xE];
    u16 wall;
    u8 unk10[8];
};

/* Switches of the secret codes, in the settings */
struct CodeFlags
{
    u8 values[3];
    u8 unk3_0 : 4;
    u8 code0 : 1;
    u8 code5 : 1;
    u8 unk3_6 : 2;
};

inline void PlaySound(s32 no) { D_800C8000->func_80035C20(no); }

/* The time of the captions stands still */
inline void CountCaptions()
{
    D_800C74CC++;
    D_800C74D0++;
}

inline void ChangeFlags(void* list, s32 on, s32 off)
{
    ((DrawNode*)list)->flags = (((DrawNode*)list)->flags | on) & ~off;
}

inline void AddFlags(void* list, s32 on) { ((DrawNode*)list)->flags |= on; }

inline void ClearFlags(void* list, s32 off) { ((DrawNode*)list)->flags &= ~off; }

inline void HidePlaces(World* world)
{
    AddFlags(&world->objects, 8);
    ClearFlags(&world->front, 2);
    ClearFlags(&world->table, 2);
    AddFlags(&world->back, 8);
}

inline void ShowPlaces(World* world)
{
    ClearFlags(&world->objects, 8);
    AddFlags(&world->front, 2);
    AddFlags(&world->table, 2);
    ClearFlags(&world->back, 8);
}

inline Pad* GetPad(PadManager* pads, s32 no) { return &pads->pads[no]; }

/* What unk164 points to */
struct UsedThing
{
    u8 unk00[0x54];
    u16 flags; /* 1: it was used */
};

/* The player can open a menu */
inline s32 Scenario::IsPlayerReady()
{
    s32 result = 0;

    if (GetPlayer() != NULL)
    {
        result = GetPlayer()->func_800877FC() != 0;
    }
    return result;
}

/* What the person in the settings holds */
inline void Scenario::GetHands()
{
    D_800D8498 = D_800C5640->func_8001CD64(0x34);
    D_800D849C = D_800C5640->func_8001CD64(0x35);
    D_800D84A0 = IsLoaded(this);
    D_800D84A4 = func_8007DA38(D_800D8498);
}

/* Show the name of the town */
inline void Scenario::StartTown()
{
    s32 stage = D_800C5640->func_8001CD64(0x6A1);

    unk2A4->func_8008A7EC(((s8*)D_800C5640->func_8001CE44(0x5C0))[stage - 1], 0);
}

inline void SetDelay(Screen* screen, s32 delay) { screen->delay = delay; }

inline void SetNextScene(Scenario* scenario, s32 scene) { scenario->unk24 = scene; }

inline StartPlace* GetStart(AreaPlaces* places, s32 no) { return (StartPlace*)(no * 4 + (s32)places->places); }

/* A door or a line of an area */
struct DoorPlace
{
    s16 sector;
    s16 unk02;
    s16 radius;
    s16 angle;
};

inline DoorPlace* GetDoor(s32 area, s32 no, s32 kind)
{
    return &((DoorPlace*)((AreaData*)D_800CA2F4[area])->shapes->lists[kind])[no];
}

/* The player is using something */
inline s32 Scenario::IsPlayerBusy()
{
    s32 result = 0;

    if (unk260 != NULL)
    {
        result = unk260->unk1D0 == 3;
    }
    return result;
}

inline void Scenario::SetUsed(s32 n)
{
    if (n != 0 && IsPlayerBusy())
    {
        unk390 = n;
    }
}

/* Go to the scene that was asked for */
inline void Scenario::StartScene()
{
    s32 b = D_800CA2DD;
    s32 c = D_800CA2DE;
    s32 d = D_800CA2E0;

    unk24 = D_800CA2DC;
    func_80063CE4(c);
    func_80063CB4(b);
    func_80063C84(d);
    unk42 = 1;
    D_800CA2DC = -1;
    unk44 = 0;
}

/* Start a path of the camera */
inline void Scenario::StartPath(const s16* path, s32 length, s32 wait, s32 endWait, s32 angle, Vec3* pos)
{
    s32 count = path[0];
    s32 targetCount = path[1];
    SVec* points = (SVec*)&path[2];
    SVec* targets = &points[count];

    ((Spline*)unkA8)->func_8008FEDC(count, points, length, wait, endWait, NULL);
    ((Spline*)unkFC)->func_8008FEDC(targetCount, targets, length, wait, endWait, NULL);
    unk156 = angle;
    unk154 = length;
    unk3BC.x = pos->x;
    unk3BC.y = pos->y;
    unk3BC.z = pos->z;
}

/* 1: the place is out of view */
inline s32 Scenario::IsAway(s32 area, Vec3* pos)
{
    Touch touch;
    Vec3 place;

    if (IsLoaded(this) == 1)
    {
        return 1;
    }
    if (unk160 != NULL)
    {
        if (area != 0)
        {
            func_800644F0(pos, area, &place, 0);
        }
        else
        {
            place.Set(pos->x, pos->y, pos->z);
        }
        return unk160->IsInside(&place, &touch);
    }
    return 0;
}

inline s32 PutPickup(s32 kind, s32 count, Vec3* pos, SVec* rot, s32 area, s32 flag, s32 state)
{
    return new Pickup(area, pos, rot, kind, count, flag, state) != NULL;
}

inline void SetFirst(EdgeCollider* floor, s32 a, s32 b)
{
    floor->unk5B = a;
    floor->unk5D = b;
}

inline void SetSecond(EdgeCollider* floor, s32 a, s32 b)
{
    floor->unk5C = a;
    floor->unk5E = b;
}

inline void AddCount(s32 n)
{
    s16 count = D_800C5640->func_8001CD34(0x24);

    if (count <= 0x7FFF - n)
    {
        count += n;
    }
    D_800C5640->func_8001CDEC(0x24, count);
}

/* Four bits of a half of the flags */
inline s32 GetNibble(u32 id, s32 shift) { return (D_800C5640->func_8001CCD4(id) >> shift) & 0xF; }
inline void SetHigh(u32 id, s32 n)
{
    D_800C5640->func_8001CD94(id, (D_800C5640->func_8001CCD4(id) & ~0xF0) | ((n & 0xF) << 4));
}
inline void SetThird(u32 id, s32 n)
{
    D_800C5640->func_8001CD94(id, (D_800C5640->func_8001CCD4(id) & ~0xF00) | ((n & 0xF) << 8));
}

Scenario::Scenario(Task* parent, s32 id, s32 isDemo)
{
    D_800CA398 = NULL;
    D_800C7654->SetBack(0, 0, 0);
    if (!isDemo)
    {
        unk30 = 0;
    }
    else
    {
        unk30 = 6;
    }
    D_800CB61C = NULL;
    unk34 = 0;
    unk40 = 0;
    unk00 = 0;
    unk398 = 0;
    unk39C = 0;
    unk04 = parent;
    unk48 = NULL;
    unk2A8 = NULL;
    unk260 = NULL;
    D_800CC5FC = NULL;
    frame = 0;
    func_800644E8(id);
    unk17C = 0;
    unk180 = 0;
    unk1C = -1;
    unk42 = 1;
    unk20 = -1;
    unk3A0 = -1;
    *(s16*)unk14 = 0;
    event = 0;
    unk10 = -1;
    unk394 = -1;
    unk24 = 0;
    unk1F4 = NULL;
    unk1A = 0;
    unk44 = 0;
    D_800CA39C = NULL;
    func_80069D24();
    func_8006A68C();

    s8 music = D_800C5640->func_8001CD64(0x859);

    if (music != -1)
    {
        func_8006A108(music, 1);
    }
    D_800CA398 = NULL;
    func_8006A7CC();
    func_8006B1B4();
    D_800CA2E8.info = new SceneInfo();
    D_800CA2E8.info->func_8007DAB8(24, 1);
    while (!D_800CA2E8.info->func_8007DAB8(24, 0))
    {
    }
    D_800C74DC = D_800CA2E8.info->loader;
    unk2A4 = new TravelText(unk04, 0);
    unk30C = new NumberPanel();
    func_80066704();
    func_80065238();
    func_800657A0();
    D_800CA2E8.data = NULL;
    cameraArea = 0;
    camera.Identity();
    unk15C = NULL;
    unk158 = -1;
    unk160 = NULL;
    for (s32 i = 31; i >= 0; i--)
    {
        D_800CA2F4[i] = NULL;
    }
    enemies[0] = 0;
    func_80064C04();
    func_80064BD4();
    func_8006765C();
    func_800931FC();

    Vec3 pos;
    SVec rot;

    pos.Set(0, 0, 0);
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    func_80067370(0, &pos, &rot);
    D_800CA3A0.Set(0, 0, 0);
    D_800CA3AC.Set(0, 0, 0);
    unk4C = -1;
    if (D_800C5640->func_8001CB9C(0x698, 11))
    {
        D_800C74E4.unk03 |= 0x20;
    }
    D_800C8004->camera->local.Identity();

    Ref<Model>* model = new Ref<Model>;

    unk3A4 = model;
    *model = new Model;
    (*(Ref<Model>*)unk3A4)->local.Identity();
    (*(Ref<Model>*)unk3A4)->func_8004F2E0(D_800C8004->camera);
    unk3C8 = 0;
    unk74 = 0;
    if (D_800C5638 == 0)
    {
        D_800C7628->func_8002D908(120, -1);
    }
    else
    {
        D_800C7628->func_8002D908(120, 3600);
    }
}

Scenario::~Scenario()
{
    func_8005F6E4(-1, -1, -1);
    func_80066694();
    D_800C8000->func_80036E6C(17);
    func_80069D54();
    func_8006A6B0();
    func_8006AAC8(0);
    func_8006A814();
    if (D_800CA2E8.extra != NULL)
    {
        D_800CA2E8.extra->func_8007ECDC();
        delete D_800CA2E8.extra;
    }
    if (D_800CA2E8.info != NULL)
    {
        D_800CA2E8.info->func_8007ECDC();
        delete D_800CA2E8.info;
    }
    delete unk2A4;
    delete unk30C;

    RefPtr<RefObj>* model = unk3A4;

    if (model != NULL)
    {
        func_80067CDC(model);
        free3(model);
    }
    D_800C7654->SetBack(0, 0, 0);
    if (D_800C74D8 != NULL)
    {
        D_800C74D8->func_8003BAD4();
        delete D_800C74D8;
        D_800C74D8 = NULL;
    }
    if (D_800CA398 != NULL)
    {
        free3(D_800CA398);
    }
    D_800CA398 = NULL;
    D_800C7628->func_8002D8FC();
}

/* Show the places of the player and the camera (debug version) */
inline void PrintPlaces(const Vec3* model, const Vec3* camera)
{
    func_80067D50(1, "MODEL = (%d,%d,%d)\nCAM = (%d,%d,%d)\n\n", model->x, model->y, model->z, camera->x, camera->y, camera->z);
}

/* Find a way in the fast memory */
inline void FindWay(s32 area, s32 from, s32 to, WalkPath* path)
{
    D_800CA2F4[area]->finder->func_8007C254(from, to, path);
    SetScratchStack(SCRATCH_END);
    D_800CA2F4[area]->finder->func_8007BBB8();
    ResetScratchStack();
}

/* Find the way from a place to another one, both in the same area or the second in the next one */
void Scenario::func_8005973C(s32 area, s32 from, s32 toArea, s32 to, WalkPath* path)
{
    s32 start = from;
    s32 end = to;

    if (area == toArea)
    {
        if (start < 0)
        {
            start = 0;
            func_80067D50(0x8000, "Scenario::NaveFind Error %d-%d\n", from, to);
        }
        else if (start >= D_800CA2F4[area]->finder->count)
        {
            start = D_800CA2F4[area]->finder->count - 1;
            func_80067D50(0x8000, "Scenario::NaveFind Error %d-%d\n", from, to);
        }
        if (end >= D_800CA2F4[area]->finder->count)
        {
            end = D_800CA2F4[area]->finder->count - 1;
            func_80067D50(0x8000, "Scenario::NaveFind Error %d-%d\n", from, to);
        }
        else if (end < 0)
        {
            end = 0;
            func_80067D50(0x8000, "Scenario::NaveFind Error %d-%d\n", from, to);
        }
        FindWay(area, start, end, path);
    }
    else
    {
        s32 next = area;

        if (next < toArea)
        {
            next++;
        }
        else
        {
            next--;
        }
        if (start < 0)
        {
            start = 0;
            func_80067D50(0x8000, "Scenario::NaveFind Error %d-%d\n", from, to);
        }
        else if (start >= D_800CA2F4[area]->finder->count)
        {
            start = D_800CA2F4[area]->finder->count - 1;
            func_80067D50(0x8000, "Scenario::NaveFind Error %d-%d\n", from, to);
        }

        s32 door = D_800CA2F4[area]->finder->func_8007C208(next);

        if (door == -1)
        {
            door = start;
        }
        FindWay(area, start, door, path);
    }
}

/* The part of the area where something is */
s32 Scenario::func_8005997C(ColliderBase* collider, s32 kind)
{
    ColliderBase* other = NULL;
    s32 found = -1;
    s32 distance = 0x7FFFFFFF;
    s32 area = collider->GetOwner();

    if (area < 0)
    {
        return found;
    }
    if (IsLoaded(this) == 0)
    {
        for (s32 i = 0; i < 2; i++)
        {
            Touch touch;

            if (func_800718E8(D_800CB61C, collider, 11, &touch, other))
            {
                Touch* t = &touch;
                s32 sector = ((EdgeCollider*)t->collider)->unk58;
                RouteFinder* finder = D_800CA2F4[area]->finder;

                finder->func_8007C1F0(&collider->GetPos(), sector, &distance, kind);

                s32 no = FindNearest(area);

                if (no >= 0)
                {
                    found = no;
                    other = t->collider;
                }
            }
        }
    }
    if (found == -1)
    {
        s32 any = 0x7FFFFFFF;
        RouteFinder* finder = D_800CA2F4[area]->finder;

        finder->func_8007C1F0(&collider->GetPos(), -1, &any, kind);
        found = FindNearest(area);
        if (found == -1)
        {
            found = 0;
        }
    }
    return found;
}

/* Prepare the GTE to draw something; radius and center: of the thing; result: priority, <0: it is not visible */
s32 Scenario::func_80059BC0(s32 area, s32 kind, MATRIX* m, s16 radius, s32 center, s32 flag)
{
    SVec unused;
    MATRIX moved;
    MATRIX* place;
    s32 isVisible;

    if (IsLoaded(this) != 0 || area != 0)
    {
        MATRIX* base = GetPart(D_800CB61C, area);

        gte_SetRotMatrix(base);
        gte_SetTransMatrix(base);
        func_80067CA4((Vec3*)m->t);
        func_8002FBF8(m);
        gte_ReadRotMatrix(&moved);
        place = &moved;
    }
    else
    {
        place = m;
    }
    if (flag != -1)
    {
        MATRIX* view = &D_800C8004->view;

        SetView(view);
        if (center != 0)
        {
            Place(view, place);
            MoveCenter((SVECTOR*)center);
        }
        else
        {
            func_8004DF6C(view, *(Vec3*)place->t);
        }
        isVisible = func_8004E19C(&D_800C8004->view, radius);
    }
    else
    {
        isVisible = 1;
    }
    SetView(&D_800C8004->view);

    const Vec3* pos = (Vec3*)place->t;

    func_8004DF6C(&D_800C8004->view, *pos);
    func_8002FBF8(place);
    if (isVisible)
    {
        if (IsLoaded(this) == 0)
        {
            if (kind >= 0)
            {
                if (flag == 1)
                {
                    if (IsInRoom(this, pos))
                    {
                        return GetPriority(this, kind);
                    }
                    return -2;
                }
                return 0;
            }
            return -3;
        }
        return 0;
    }
    return -1;
}

s32 Scenario::func_80059FD8(s32 isStart)
{
    if (isStart)
    {
        D_800D8480 = 20;
        return 0;
    }
    s32 result = 0;

    if (D_800C8014 != NULL)
    {
        D_800C8014->func_80038DF4(0x8000, "Load SW = %d\n", D_800D8480);
    }
    switch (D_800D8480)
    {
    case 20:
        unk1C = D_800C8280[func_80064480()].unk00;
        if (unk1C != 0)
        {
            D_800CA2E8.data = new SceneInfo(D_800C8280[func_80064480()].unk01);
            D_800CA2E8.data->func_8007DAB8(unk1C, 1);
            D_800D8480 = 21;
        }
        else
        {
            D_800D8480 = 22;
        }
        break;
    case 21:
        if (D_800CA2E8.data->func_8007DAB8(unk1C, 0))
        {
            D_800D8480 = 22;
        }
        break;
    case 22:
        D_800D8480 = 23;
        result = 1;
        break;
    default:
        result = 1;
        break;
    }
    return result;
}

/* Load one of the programs, 1: done */
inline s32 LoadProgram(FileLoader* loader, s32 slot, const char* name, u32 addr, s32 isStart)
{
    return D_800C74D4->func_8002B110(loader, slot, name, addr, isStart);
}

/* Load the program of the area, 1: done */
s32 Scenario::func_8005A148(s32 isStart)
{
    if (isStart)
    {
        D_800D8482 = 0;
        return 0;
    }

    s32 result = 0;

    if (D_800D8482 == 0 && IsLoaded(this) == 1)
    {
        D_800D8482 = 10;
    }

    s32 isFirst = 0;

    switch (D_800D8482)
    {
    case 0:
    case 2:
        isFirst = 1;
        D_800D8482 = 3;
    case 3:
        {
            FileLoader* loader = D_800CA2E8.info->loader;
            s32 slot = D_800C8280[func_80064480()].program;

            if (D_800C74D4->func_8002B110(loader, slot, D_800C8280[func_80064480()].name, D_80012FCC, isFirst))
            {
                D_800D8482 = 20;
            }
        }
        break;
    case 10:
        isFirst = 1;
        D_800D8482 = 11;
    case 11:
        if (LoadProgram(D_800CA2E8.info->loader, 21, "MC", D_80012FD0, isFirst))
        {
            D_800D8482 = 12;
        }
        break;
    case 12:
        isFirst = 1;
        D_800D8482 = 13;
    case 13:
        {
            FileLoader* loader = D_800CA2E8.info->loader;
            s32 slot = D_800C8280[func_80064480()].program;

            if (D_800C74D4->func_8002B110(loader, slot, D_800C8280[func_80064480()].name, D_80012FD4, isFirst))
            {
                D_800D8482 = 20;
            }
        }
        break;
    default:
        result = 1;
        break;
    }
    return result;
}

/* How loud something is on both sides; distances: of the change (without and with the area loaded), and the levels */
void Scenario::func_8005A364(s32 area, Vec3* pos, s32 volume, s16* left, s16* right, s32 options, s32 levels)
{
    const SoundLevels* table;

    if (levels == 0)
    {
        table = (const SoundLevels*)D_80016074;
    }
    else
    {
        table = (const SoundLevels*)levels;
    }

    s32 kind = IsLoaded(this);

    if (!CanHear(kind))
    {
        *right = 0;
        *left = 0;
        return;
    }

    Vec3 place;

    if (unk192 != area)
    {
        func_800644F0(pos, area, &place, unk192);
    }
    else
    {
        place = *pos;
    }

    s32 side = (Sin(func_80093490(unk190, GetYaw(&unk184, place))) + 0x1000) >> 1;

    *right = side;
    *left = 0x1000 - side;
    *right = *right * (s16)volume >> 12;
    *left = *left * (s16)volume >> 12;
    if (!(options & 1))
    {
        s16 near = GetNear(GetDistance(&unk184, &place), table->far[kind], table->near[kind]);
        s16 level = near * (table->high[kind] - table->low[kind]) >> 12;

        s16 low = table->low[kind];

        *left = low + (*left * level >> 12);
        *right = low + (*right * level >> 12);
    }
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/scenario", func_8005A364__8ScenarioiP4Vec3iPsT4ii);
}

/* Put a mark on a way of points, turned like the way */
PlacedCollider* Scenario::func_8005A6C4(s16 sector, s16 no, const s16* way, s32 area)
{
    PlacedCollider* mark = NULL;

    if (area >= 32)
    {
        return mark;
    }

    s32 from = -1;
    s32 to = from;

    for (s32 i = 0; way[i] != -1; i++)
    {
        if (way[i] == no)
        {
            if (i == 0)
            {
                from = 0;
                to = 1;
            }
            else if (way[i + 1] == -1)
            {
                from = i - 1;
                to = i;
            }
            else
            {
                from = i;
                to = from + 1;
            }
            break;
        }
    }
    if (from != -1 && to != -1)
    {
        ShortPos* pos = func_800646FC(area, sector);
        s32 radius = 200 >> IsLoaded(this);
        ShortPos* first = func_800646FC(area, way[from]);
        ShortPos* second = func_800646FC(area, way[to]);
        ShortPos start = *first;
        ShortPos end = *second;
        s32 angle = (func_8008F880(start, end) - 0x400) & 0xFFF;

        mark = new PlacedCollider((SVec*)pos, radius, angle, area, no, (s32)way);
        mark->Enable();
        D_800CB61C->func_80076CE0(mark);
    }
    return mark;
}

/* Another mode of the camera */
inline void Scenario::SetCameraMode(s32 newMode, s16 n)
{
    if (D_800CC5FC != NULL)
    {
        unk4C = newMode;
        D_800D84AC = 0;
        switch (newMode)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            D_800CC5FC->func_8007AF8C(2);
            break;
        case 6:
        case 8:
        case 10:
        case 12:
        case 14:
        case 16:
        case 18:
            D_800CC5FC->func_8007AF8C(0);
            break;
        case 20:
        case 22:
        case 24:
        case 26:
        case 28:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
            D_800CC5FC->func_8007AF8C(1);
            break;
        default:
            func_80067D50(1, "CameraModeError1\n");
            break;
        }
        if (n != -1)
        {
            unk7E = n;
        }
    }
}

/* The last one is kept */
inline void Scenario::ChangeCameraMode(s32 newMode, s16 n)
{
    if (newMode != unk4C)
    {
        D_800CA3B8 = unk4C;
    }
    SetCameraMode(newMode, n);
}

void Scenario::func_8005A920(s32 area, s32 sector, s32 height, s16 kind, s32 time)
{
    SVec pos;

    pos.Copy((SVec*)func_800646FC(area, sector));
    pos.vy += height;
    SetLook(pos.vx, pos.vy, pos.vz, kind, time);
    ChangeCameraMode(4, -1);
    func_80063B0C(time, 0, 3);
    func_8005FAD0(1, time);
}

/* Start or stop something of the camera; kind 0: everything */
void Scenario::func_8005AA1C(s32 kind, s32 n)
{
    switch (kind)
    {
    case 0:
    case 1:
        unk78 = 0;
        unk7E = D_800C9FA4[unk4C].speed;
        unk79 = -1;
        unk7A = -1;
        unk7C = 0;
        unk77 = -1;
        unk76 = -1;
        unk75 = -1;
        unk74 = 0;
        unk80.Set(0, 0, 0);
        unk8C.Set(0, 0, 0);
        unk98.Set(0, 0, 0);
        unk7B = -1;
        unk2B4 = NULL;
        unk2B0 = -1;
        func_80076510(&found);
        for (s32 i = 0; i < 2; i++)
        {
            spots[i].sector = -1;
            spots[i].zoom = -1;
        }
        if (IsLoaded(this) == 0)
        {
            SetZoom(this, 90);
        }
        else
        {
            SetZoom(this, 60);
        }
        D_800CA3B8 = -1;
        break;
    case 2:
        unk79 = -1;
        break;
    case 3:
        break;
    case 4:
        if (n == 0)
        {
            if (D_800CC5FC->turnTime > 0)
            {
                D_800CC5FC->turnTime = 0;
                D_800CC5FC->func_8007AF44(D_800CC5FC->oldZoom);
            }
        }
        break;
    case 5:
        if (n == 0)
        {
            SetZoom(this, 60);
        }
        else
        {
            SetZoom(this, 90);
        }
        break;
    }
}

/* Nothing is between two places */
inline ColliderBase* CanSee(s32 area, Vec3* from, Vec3* to, LineHit* hit, ColliderBase* self) { return D_800CB61C->func_8007669C(area, from, to, hit, self, 1); }

inline void TurnY(MATRIX* m, s32 angle) { func_80045DBC(m, Sin(angle), Cos(angle)); }

inline s32 GetCount(FoundList* list) { return list->count; }

inline s32 Scenario::HasTargets(FoundList* list)
{
    s32 result = 0;

    if (func_80069BC4())
    {
        result = list->count > 0;
    }
    return result;
}

inline void CopyPlace(Vec3* to, const Vec3* from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

/* The camera follows the player and turns to the closest thing in front of them */
void Scenario::func_8005ABE4(s32 isStart)
{
    if (isStart)
    {
        SVec rot;
        Vec3 pos;

        rot.Copy(&D_800CC5FC->rot);
        pos.x = D_800CC5FC->pos.x;
        pos.y = D_800CC5FC->pos.y;
        pos.z = D_800CC5FC->pos.z;
        func_800645A8(&pos, &pos, unk7A);
        camera.Identity();
        func_80045F84(&camera, rot.vx, rot.vy, rot.vz);
        camera.SetTrans(&pos);
        func_80045E88(&camera, 0, 0, 0);
        if (IsLoaded(this) == 0)
        {
            CopyPlace(&unk80, (Vec3*)camera.t);
        }
        D_800CC604.Set(0, 0, 0);
        if (IsLoaded(this) == 0)
        {
            unk50 = 90;
        }
        else
        {
            unk50 = 60;
        }
        D_800CC5FC->func_8007AF44(unk50 * 0x1000 / 360);
        D_800D8486 = 0;
        D_800D8484 = 0;
    }
    if (unk260 == NULL)
    {
        return;
    }

    s32 area = unk260->collider.unk1A;
    Matrix m = func_80067C40(&unk260->unk44->list, 0)->model->local;

    if (IsLoaded(this) == 0)
    {
        Vec3 own = unk260->pos;

        own.y -= 400;

        s16 ownPitch = unk260->rot.vx;
        s16 ownYaw = unk260->rot.vy;

        if (area != 0)
        {
            func_80064524(&m, area, &m, 0);
            func_800644F0(&own, area, &own, 0);
            area = 0;
        }

        ColliderBase* target = NULL;

        if (unk2B0 != -1)
        {
            target = func_800764B4(&found, unk2B0);
            if (target != unk2B4)
            {
                target = NULL;
            }
        }
        if (target == NULL)
        {
            unk2B0 = -1;
            unk2B4 = NULL;
            if ((frame & 3) == 1)
            {
                FoundList* list = &found;
                s32 nearest = 0x7FFFFFFF;

                for (s32 i = 0; i < list->count; i++)
                {
                    target = func_800764B4(list, i);

                    Vec3* place = &target->GetPos();
                    Vec3 a;
                    Vec3 b;
                    s16 direction = func_8008F974(a = own, b = *place);
                    s16 turn = abs(func_80093490(ownYaw, direction));

                    if (turn < 0x200)
                    {
                        s32 distance = func_8008F9B0(&own, place);

                        if (distance < nearest)
                        {
                            LineHit hit;

                            if (D_800CB61C->func_8007669C(GetRoom(this), &own, place, &hit, GetBody(unk260), 1) && hit.unk24 == target)
                            {
                                nearest = distance;
                                unk2B0 = i;
                                unk2B4 = target;
                            }
                        }
                    }
                }
            }
        }
        if (unk2B4 != NULL)
        {
            RECT onScreen;
            s32 depth;
            s16 height = unk2B4->GetHeight();
            s16 radius = unk2B4->GetRadius();
            Vec3 place = unk2B4->GetPos();

            place.y -= 400;
            if (unk2B4->unk1A != 0)
            {
                func_800644F0(&place, unk2B4->unk1A, &place, 0);
            }
            if (func_800632A8(&place, radius, height, &onScreen, &depth))
            {
                CVECTOR color;

                color.r = 0x80;
                color.g = 0;
                color.b = 0;
                func_80063464(&D_800C8004->objects, &onScreen, 0, color, 1);
            }

            PlayCamera* view = D_800CC5FC;
            Vec3* from = &view->pos;
            Vec3 a;
            Vec3 b;
            Vec3 c;
            s32 yaw;
            s32 pitch;
            s16 toYaw;
            s16 toPitch;
            s16 sideTurn;
            s16 upTurn;

            yaw = func_8008F974(a = view->pos, b = own);
            toYaw = func_8008F974(a = view->pos, b = (c = place));
            sideTurn = (s16)func_80093490((s16)yaw, toYaw) / 2;
            pitch = func_8008F900(a = view->pos, b = own);
            toPitch = func_8008F900(a = view->pos, b = (c = place));
            upTurn = (s16)func_80093490((s16)pitch, toPitch) / 2;
            toPitch = func_8008F900(a = own, b = (c = place));
            toYaw = func_8008F974(a = own, b = (c = place));
            toPitch = func_80093490(ownPitch, toPitch);
            toYaw = func_80093490(ownYaw, toYaw);

            s16 side = sideTurn;
            s16 up = upTurn;

            if (isStart)
            {
                D_800D8486 = side;
                D_800D8484 = up;
            }
            if (abs(toYaw) > 0x480)
            {
                if (up != 0)
                {
                    side = D_800D8486 * 31 >> 5;
                }
                else
                {
                    side = D_800D8486 * 31 >> 5;
                }
            }
            else
            {
                side = D_800D8486 + ((side - D_800D8486) >> 3);
            }
            D_800D8486 = side;
            if (abs(toPitch) < 0x200)
            {
                up = D_800D8484 * 31 >> 5;
            }
            else
            {
                up = D_800D8484 + ((up - D_800D8484) >> 3);
            }
            D_800D8484 = up;

            s16 zoom = unk50 * 0x1000 / 360;

            zoom = (s16)(zoom - (zoom >> 3)) >> 1;
            if (abs(up) > zoom)
            {
                if (up < 0)
                {
                    up = -zoom;
                }
                else
                {
                    up = zoom;
                }
            }
            s16 tilt = pitch + up;
            if (abs(side) > zoom)
            {
                if (side < 0)
                {
                    side = -zoom;
                }
                else
                {
                    side = zoom;
                }
            }

            s16 turn = yaw;
            s16 angle = turn + side;

            m.t[0] = from->x + (Sin(angle) * Cos(tilt) >> 12);
            m.t[1] = from->y - Sin(tilt);
            m.t[2] = from->z + (Cos(angle) * Cos(tilt) >> 12);
        }
    }
    cameraArea = area;
    camera.Copy(&m);
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/scenario", func_8005ABE4__8Scenarioi);
}

/* The player looks around: at the things that were found, or freely. While the area is loaded the head only turns a bit */
#ifdef PLATFORM_PC
/* The mouse turns the view while the player looks around. */
enum
{
    eMouseStart, /* what it moved before is no matter */
    eMouseWait,  /* returns whether it moved far enough to look freely, which a click alone does not */
    eMouseTurn
};

static s32 LookWithMouse(s32 what)
{
    static int restX, restY, far;
    int dx, dy;

    if (!psx_mouse_moved(&dx, &dy))
    {
        dx = dy = 0;
    }
    if (what == eMouseWait)
    {
        far += abs(dx) + abs(dy);
        return far >= 12;
    }
    far = 0;
    if (what == eMouseTurn)
    {
        restX += dx;
        restY += dy;
        D_800CC604.vy += restX / 2;
        D_800CC604.vx -= restY / 2; /* up looks up; it is the other way around with the pad */
        restX %= 2;
        restY %= 2;
    }
    return 0;
}
#endif

void Scenario::func_8005B9D0(s32 isStart)
{
    SVec rot;
    Matrix m;
    Vec3 pos;
    Vec3 way;
    LineHit hit;
    Vec3 from;
    Vec3 look;
    s16 zoom;
    s32 depth;
    s32 room;
    s8 no = unk2B0;
    ColliderBase* target = unk2B4;
    FoundList* list = &found;

    func_80067D64(1, "LOOK AT SW = %d\n", D_800D8488);
    if (isStart)
    {
        unk2B0 = -1;
        unk2B4 = NULL;
        func_80076510(list);
        D_800D8488 = 0;
        D_800D848C = 0;
        func_8005AA1C(4, 0);
#ifdef PLATFORM_PC
        LookWithMouse(eMouseStart);
#endif
    }
    pos.x = D_800CC5FC->pos.x;
    pos.y = D_800CC5FC->pos.y;
    pos.z = D_800CC5FC->pos.z;
    func_800645A8(&pos, &pos, unk7A);

    s32 old = D_800D8488;

    if (IsLoaded(this) == 0)
    {
        Vec3 place;
        RECT area;
        CVECTOR color;

        switch (D_800D8488)
        {
        case 0:
            D_800CC604.Set(0, 0, 0);
            D_800D8488 = 10;
        case 10:
            D_800D8488 = 11;
        case 11:
        {

            if (HasTargets(list) == 1)
            {
                if (D_800CA40C->func_800694C0(5))
                {
                    no--;
                }
                if (D_800CA40C->func_800694C0(6))
                {
                    no++;
                }
                if (no < 0)
                {
                    no = GetCount(list) - 1;
                }
                else if (no >= list->count)
                {
                    no = 0;
                }
                target = func_800764B4(list, no);
                room = target->unk1A;
                m.Identity();

                Vec3& middle = target->GetPos();

                m.SetTrans(middle.x, middle.y, middle.z);
                m.t[0] += D_800C9FA4[unk4C].pos[0];
                m.t[1] += D_800C9FA4[unk4C].pos[1];
                m.t[2] += D_800C9FA4[unk4C].pos[2];
                zoom = 60;
            }
            else
            {
                no = -1;
                room = unk260->collider.unk1A;
                if (func_8005CC50(&look, &zoom))
                {
                    m.Copy(&func_80067C40(&unk260->unk44->list, 0)->model->local);
                }
                else
                {
                    CopyPlace(&from, &unk260->pos);
                    from.x += D_800C9FA4[unk4C].pos[0];
                    from.y += D_800C9FA4[unk4C].pos[1];
                    from.z += D_800C9FA4[unk4C].pos[2];
                    look = from;
                    m.Copy(&func_80067C40(&unk260->unk44->list, 0)->model->local);
                    zoom = 60;
                }
                *(Vec3*)m.t = look;
            }
            way.x = m.t[0] - pos.x;
            way.y = m.t[1] - pos.y;
            way.z = m.t[2] - pos.z;
            func_800701BC(&way);
            m.SetTrans(pos.x + way.x, pos.y + way.y, pos.z + way.z);
            if (room != 0)
            {
                func_80064524(&m, room, &m, 0);
                room = 0;
            }
            cameraArea = room;
            camera.Copy(&m);
            if (D_800CA40C->func_800694C0(0) || D_800CA40C->func_800694C0(1) || D_800CA40C->func_800694C0(2) || D_800CA40C->func_800694C0(3))
            {
                D_800D8488 = 20;
            }
#ifdef PLATFORM_PC
            if (LookWithMouse(eMouseWait))
            {
                D_800D8488 = 20;
            }
#endif
            break;
        }
        case 20:
            rot.Copy(&D_800CC5FC->rot);
            D_800CC604.vx = func_80093490(D_800CC5FC->panoramaRot.vx, rot.vx);
            D_800CC604.vy = func_80093490(D_800CC5FC->panoramaRot.vy, rot.vy);
            camera.Identity();
            func_80045F84(&camera, D_800CC5FC->panoramaRot.vx, D_800CC5FC->panoramaRot.vy, D_800CC5FC->panoramaRot.vz);
            camera.SetTrans(&pos);
            func_80045E88(&camera, 0, 0, 0x1000);
            D_800D848A = 0x180;
            CopyPlace(&unk80, (Vec3*)camera.t);
            D_800D8488 = 21;
        case 21:
        {
            s32 isTurning = 0;

            if (D_800CA40C->func_800694E4(0))
            {
                isTurning = 1;
                D_800CC604.vx -= D_800D848A >> 4;
            }
            else if (D_800CA40C->func_800694E4(1))
            {
                isTurning = 1;
                D_800CC604.vx += D_800D848A >> 4;
            }
#ifdef PLATFORM_PC
            LookWithMouse(eMouseTurn);
#endif
            if (D_800CC604.vx < D_800CC5FC->xMin + 0x1C0)
            {
                D_800CC604.vx = D_800CC5FC->xMin + 0x1C0;
            }
            else if (D_800CC604.vx > D_800CC5FC->xMax - 0x1C0)
            {
                D_800CC604.vx = D_800CC5FC->xMax - 0x1C0;
            }
            if (D_800CA40C->func_800694E4(2))
            {
                isTurning = 1;
                D_800CC604.vy -= D_800D848A >> 4;
            }
            else if (D_800CA40C->func_800694E4(3))
            {
                isTurning = 1;
                D_800CC604.vy += D_800D848A >> 4;
            }
            if (D_800CC604.vy < D_800CC5FC->yMin + YAW_EDGE(D_800CC5FC->yMin, D_800CC5FC->yMax))
            {
                D_800CC604.vy = D_800CC5FC->yMin + YAW_EDGE(D_800CC5FC->yMin, D_800CC5FC->yMax);
            }
            else if (D_800CC604.vy > D_800CC5FC->yMax - YAW_EDGE(D_800CC5FC->yMin, D_800CC5FC->yMax))
            {
                D_800CC604.vy = D_800CC5FC->yMax - YAW_EDGE(D_800CC5FC->yMin, D_800CC5FC->yMax);
            }
            if (isTurning == 1)
            {
                if (D_800D848A < 0x300)
                {
                    D_800D848A += 8;
                }
            }
            else if (D_800D848A > 0x180)
            {
                D_800D848A -= 8;
            }
            zoom = 60;

            if (D_800CA40C->func_800694C0(5) || D_800CA40C->func_800694C0(6))
            {
                camera.Identity();
                func_80045F84(&camera, D_800CC5FC->rot.vx, D_800CC5FC->rot.vy, D_800CC5FC->rot.vz);
                camera.SetTrans(&pos);
                func_80045E88(&camera, 0, 0, 0x1000);
                CopyPlace(&unk80, (Vec3*)camera.t);
                D_800D8488 = 10;
                D_800CC604.Set(0, 0, 0);
            }
            break;
        }
        }
        {
            s16 step = (zoom - unk50) * (unk7E << 2) >> 12;

            if (step == 0 && zoom != unk50)
            {
                step = unk50 < zoom ? 1 : -1;
            }
            unk50 += step;
        }
        if (list->count > 0)
        {
            if (no != -1)
            {
                target = func_800764B4(list, no);
            }
            else
            {
                target = NULL;
            }
            D_800CC5FC->view.GetTrans(&from);
            if (target == NULL)
            {
                no = -1;
                for (s32 i = 0; i < list->count; i++)
                {
                    target = func_800764B4(list, i);

                    s16 height = target->GetHeight();
                    s16 radius = target->GetRadius();

                    place = target->GetPos();
                    if (func_800632A8(&place, radius, height, &area, &depth) && area.x < 16 && area.x + area.w >= -15 && area.y >= -15 && area.y + area.h < 16)
                    {
                        if (D_800CB61C->func_8007669C(GetRoom(this), &from, &place, &hit, GetBody(unk260), 1))
                        {
                            no = i;
                            break;
                        }
                    }
                }
            }
            if (target != NULL)
            {
                s16 height = target->GetHeight();
                s16 radius = target->GetRadius();

                place = target->GetPos();
                if (CanSee(0, &from, &place, &hit, &unk260->collider))
                {
                    if (hit.unk24 == target)
                    {
                        if (func_800632A8(&place, radius, height, &area, &depth))
                        {
                            if (area.x < 16 && area.x + area.w >= -15 && area.y >= -15 && area.y + area.h < 16)
                            {
                                color.r = 0x80;
                                color.g = 0;
                                color.b = 0;
                                func_80063464(&D_800C8004->objects, &area, 0, color, 1);
                                func_80067D78(1, 0xFF, "TARGET ON %X %X\n", target, depth);
                            }
                            else if (D_800D8488 == 21)
                            {
                                no = -1;
                            }
                        }
                    }
                    else
                    {
                        target = NULL;
                        no = -1;
                    }
                }
                else
                {
                    no = -1;
                }
            }
        }
    }
    else
    {
        switch (D_800D8488)
        {
        case 0:
            D_800CC604.Set(0, 0, 0);
            D_800D8488 = 10;
        case 10:
            D_800D8488 = 11;
        case 11:
            D_800D8488 = 20;
        case 20:
            D_800D848A = 0x180;
            D_800D8488 = 21;
        case 21:
        {
            if (D_800CA40C->func_800694E4(0))
            {
                D_800CC604.vx -= 40;
            }
            else if (D_800CA40C->func_800694E4(1))
            {
                D_800CC604.vx += 40;
            }
#ifdef PLATFORM_PC
            LookWithMouse(eMouseTurn);
#endif
            if (D_800CC604.vx >= 0)
            {
                if (D_800CC604.vx > 0x40)
                {
                    D_800CC604.vx = 0x40;
                }
            }
            else if (D_800CC604.vx < -0x40)
            {
                D_800CC604.vx = -0x40;
            }
            if (D_800CA40C->func_800694E4(2))
            {
                D_800CC604.vy -= 40;
            }
            else if (D_800CA40C->func_800694E4(3))
            {
                D_800CC604.vy += 40;
            }
            func_80067D78(1, 0xFF0000, "ROT = %X %X\n", D_800CC604.vx, D_800CC604.vy);

            room = unk260->collider.unk1A;

            m.Copy(&func_80067C40(&unk260->unk44->list, 0)->model->local);
            way = *(Vec3*)m.t;
            m.SetTrans(0, 0, 0);
            TurnY(&m, -D_800CC604.vy);
            func_8004607C(&m, D_800CC604.vx);
            *(Vec3*)m.t = way;
            cameraArea = room;
            camera.Copy(&m);
            break;
        }
        }
    }

    CVECTOR color;
    RECT middle;

    if (no != -1)
    {
        color.r = 0xC0;
        color.g = 0;
        color.b = 0;
    }
    else
    {
        color.r = 0;
        color.g = 0xC0;
        color.b = 0;
    }
    middle.x = -0x40;
    middle.y = 0x40;
    middle.w = 0x80;
    middle.h = -0x80;
    func_80063464(&D_800C8004->objects, &middle, 0, color, 1);
    unk2B0 = no;
    unk2B4 = target;
    D_800D848C++;
    if (old != D_800D8488)
    {
        D_800D848C = 0;
    }
}

/* The closest place for the camera in front of the player, 0: none */
s32 Scenario::func_8005CC50(Vec3* pos, s16* zoom)
{
    s32 result = 0;
    Vec3 own;

    own.x = unk260->pos.x;
    own.y = unk260->pos.y;
    own.z = unk260->pos.z;

    s32 area = 0;
    s16 smallest = 0x7FFF;
    s32 best = -1;
    s16 angle = unk260->rot.vy;

    for (s32 i = 0; i < 2; i++)
    {
        s32 sector = spots[i].sector;

        if (sector != -1)
        {
            Vec3 place;

            place.Set(func_800646FC(area, sector));

            s16 turn = abs(func_80093490(angle, GetYaw(&own, GetCopy(&place))));

            if (turn < smallest)
            {
                smallest = turn;
                best = i;
            }
        }
    }
    if (best != -1)
    {
        pos->Set(func_800646FC(area, spots[best].sector));
        pos->y -= 600;
        result = 1;
        *zoom = spots[best].zoom;
    }
    return result;
}

inline s32 Scenario::IsAiming()
{
    s32 result = 0;

    if (unk260 != NULL)
    {
        result = unk260->unk1D0 == 3;
    }
    return result;
}

inline s32 IsDown(Player* player) { return *(u8*)&player->unk1D4 >> 7; }

/* A part of the way from the old place to the new one; 0x1000: all */
inline s32 GetNext(s32 n, s32 old, s16 speed) { return old + ((n - old) * speed >> 12); }

/* A place next to the one of a matrix */
inline void SetPlace(Vec3* out, const Matrix* m, s32 x, s32 y) { out->Set(m->t[0] + x, m->t[1] + y, m->t[2]); }

/* A place on the way; the numbers are bigger while the area is not loaded */
inline void GetPlace(Vec3* out, const SVec* place, s32 shift)
{
    out->x = place->vx >> shift;
    out->y = place->vy >> shift;
    out->z = place->vz >> shift;
}

inline void Scenario::FollowZoom(s16 zoom, s16 speed)
{
    s16 step = (zoom - unk50) * (speed << 2) >> 12;

    if (step == 0 && zoom != unk50)
    {
        step = unk50 < zoom ? 1 : -1;
    }
    unk50 += step;
}

/* Move the camera to the place and the target of the mode */
void Scenario::func_8005CE44()
{
    s32 moveZ;

    if (D_800CC5FC == NULL)
    {
        return;
    }
    if (IsLoaded(this) == 0 && (u32)unk4C >= 6)
    {
        func_80067D50(1, "Camera Mode Error %d\n", unk4C);
        SetCameraMode(0, -1);
    }

    s16 zoom;
    s32 amount = IsLoaded(this); /* later the zoom */
    s32 isLooking;

    if (unk260 != NULL)
    {
        isLooking = (unk260->unk1D0 == 5 || unk260->unk1D0 == 7) ? 1 : 0;
    }
    else
    {
        isLooking = 0;
    }

    if (unk260 != NULL)
    {
        ColliderBase* body = &unk260->collider;

        func_80076228(D_800CB61C, body->unk1A, &unk260->pos, unk260->rot.vy, 12000, 0x1000, body, &found, 16, 4, 1);
    }

    s32 isNew = isLooking != unk7B;

    if (isLooking == 1)
    {
        func_8005B9D0(isNew);
    }
    else
    {
        func_8005ABE4(isNew);
    }
    unk7B = isLooking;

    s32 targetArea = cameraArea;
    s32 area = targetArea;
    SVec offset;
    SVec targetOffset;
    Vec3 pos;
    Vec3 target;
    Vec3 from;
    Vec3 to;
    Matrix m;
    LineHit hit;
    Vec3 end;
    Vec3 end2;
    Vec3 worldPos;
    Vec3 worldTarget;
    SVec rot;
    s32 mode = unk4C;

    if (IsAiming())
    {
        if (D_800CA40C->func_800694E4(7))
        {
            mode++;
        }
    }
    switch (mode)
    {
    case 6:
    case 8:
    case 10:
    case 12:
    case 16:
    case 18:
    case 20:
        if (unk78 != 0)
        {
            mode = unk78 + 18;
        }
        break;
    case 34:
        break;
    }

    s32 options = D_800C9FA4[mode].options;

    offset.vx = D_800C9FA4[mode].pos[0];
    offset.vy = D_800C9FA4[mode].pos[1];
    offset.vz = D_800C9FA4[mode].pos[2];
    targetOffset.vx = D_800C9FA4[mode].target[0];
    targetOffset.vy = D_800C9FA4[mode].target[1];
    targetOffset.vz = D_800C9FA4[mode].target[2];

    s16 speed = D_800C9FA0;

    switch (unk4C)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    {
        if (unk79 == -1)
        {
            unk79 = area;
            m.Copy(&camera);
            if (isLooking == 0)
            {
                func_80045E88(&m, offset.vx + D_800CA3A0.x, offset.vy + D_800CA3A0.y, offset.vz + D_800CA3A0.z);
            }
            unk80.Set(m.t[0], m.t[1], m.t[2]);
            if (area != 0)
            {
                func_800644F0(&unk80, area, &unk80, 0);
            }
        }

        s32 isSmooth = 0;

        switch (unk4C)
        {
        case 0:
        case 1:
            m.Copy(&camera);
            if (area != 0)
            {
                func_80064524(&m, area, &m, 0);
            }
            area = 0;
            unk79 = 0;
            if (isLooking == 0)
            {
                func_80045E88(&m, offset.vx + D_800CA3A0.x, offset.vy + D_800CA3A0.y, offset.vz + D_800CA3A0.z);
            }
            if (IsDown(unk260))
            {
                func_80045E88(&m, 0, 1600, 0);
            }
            zoom = 90;
            pos.Set(m.t[0], m.t[1], m.t[2]);
            isSmooth = 1;
            break;
        case 2:
            area = D_800CA388;
            pos = D_800CA38C;
            zoom = unk3B8;
            if (unk3B4 != 0)
            {
                if (--unk3B4 == 0)
                {
                    SetCameraMode(D_800CA3B8, -1);
                }
            }
            isSmooth = 1;
            break;
        case 3:
        {
            GetPlace(&pos, &((Spline*)unkFC)->last, amount);

            Spline* way = (Spline*)unkFC;

            zoom = way->last.pad;
            if (way->func_8008FA38())
            {
                SetCameraMode(0, -1);
            }
            break;
        }
        case 4:
            pos.x = unk3A8.x;
            pos.y = unk3A8.y;
            pos.z = unk3A8.z;
            zoom = unk3B8;
            speed = unk3BA;
            if (unk3B4 != 0)
            {
                if (--unk3B4 == 0)
                {
                    SetCameraMode(D_800CA3B8, -1);
                }
            }
            isSmooth = 1;
            break;
        default:
            zoom = 90;
            func_80067D50(1, "Scenario.cpp::CameraError [%d]\n", unk4C);
            break;
        }
        if (isSmooth)
        {
            pos.x = GetNext(pos.x, unk80.x, speed);
            pos.y = GetNext(pos.y, unk80.y, speed);
            pos.z = GetNext(pos.z, unk80.z, speed);
            FollowZoom(zoom, speed);
        }
        else
        {
            unk50 = zoom;
        }
        target.x = D_800CC5FC->pos.x;
        target.y = D_800CC5FC->pos.y;
        target.z = D_800CC5FC->pos.z;
        targetArea = 0;
        unk7A = 0;
        break;
    }
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
    case 16:
    case 18:
        pos.Set(offset.vx, offset.vy, offset.vz);
        target.Set(targetOffset.vx, targetOffset.vy, targetOffset.vz);
        if (options & 4)
        {
            pos.x = unk260->pos.x * 3;
            target.x = unk260->pos.x * 2;
        }
        pos.x = GetNext(pos.x, unk80.x, unk7E);
        pos.y = GetNext(pos.y, unk80.y, unk7E);
        pos.z = GetNext(pos.z, unk80.z, unk7E);
        target.x = GetNext(target.x, unk8C.x, unk7E);
        target.y = GetNext(target.y, unk8C.y, unk7E);
        target.z = GetNext(target.z, unk8C.z, unk7E);
        break;
    case 35:
    {
        s32 isSeen = 0;

        CopyPlace(&from, &unk260->pos);

        Move(&from, unk260->rot.vy + 0x800, 400);
        from.y -= 600;
        to = from;
        to.y += 1200;
        if (D_800CB61C->func_8007669C(GetRoom(this), &from, &to, &hit, GetBody(unk260), 4))
        {
            targetOffset.vx = D_800C9FA4[mode + 1].target[0];
            targetOffset.vy = D_800C9FA4[mode + 1].target[1];
            targetOffset.vz = D_800C9FA4[mode + 1].target[2];
            isSeen = 1;
        }

        s16 x = targetOffset.vx;

        if (unk260->pos.x < 0)
        {
            x = -x;
        }
        if (D_800D84AC < 90)
        {
            if (D_800D84AC == 0)
            {
                unk7E = D_800C9F9C;
            }

            s16 time = D_800D84AC * 0x1000 / 90;
            const s16* start = &D_80016084[isSeen * 3];
            s32 moveX = (x - start[0]) * time;
            s32 moveY = (targetOffset.vy - start[1]) * time;
            moveZ = (targetOffset.vz - start[2]) * time;

            targetOffset.vx = start[0] + (moveX >> 12);
            targetOffset.vy = start[1] + (moveY >> 12);
            targetOffset.vz = start[2] + (moveZ >> 12);
        }
        else
        {
            targetOffset.vx = x;
        }
    }
    case 20:
    case 22:
    case 24:
    case 26:
    case 28:
    case 31:
    case 32:
    case 33:
        if (unk79 == -1)
        {
            unk79 = area;
            SetPlace(&unk80, &camera, offset.vx, offset.vy);
        }
        if (unk7A == -1)
        {
            unk7A = targetArea;
            SetPlace(&unk8C, &camera, targetOffset.vx, targetOffset.vy);
        }
        if (area != unk79)
        {
            func_800644F0(&unk80, unk79, &unk80, area);
            unk79 = area;
        }
        if (targetArea != unk7A)
        {
            func_800644F0(&unk8C, unk7A, &unk8C, targetArea);
            unk7A = targetArea;
        }
        if (!(options & 1))
        {
            if (options & 2)
            {
                area = D_800CA388;
                pos.Set(D_800CA38C.x, D_800CA38C.y, D_800CA38C.z);
            }
            else
            {
                m.Copy(&camera);
                func_80045E88(&m, offset.vx, offset.vy, offset.vz);
                pos.Set(m.t[0], m.t[1], m.t[2]);
            }
            m.Copy(&camera);
            func_80045E88(&m, targetOffset.vx, targetOffset.vy, targetOffset.vz);
            target.Set(m.t[0], m.t[1], m.t[2]);
        }
        else
        {
            m.Copy(&camera);
            pos.Set(m.t[0] + offset.vx, m.t[1] + offset.vy, m.t[2]);
            target.Set(m.t[0] + targetOffset.vx, m.t[1] + targetOffset.vy, m.t[2]);
            if (unk7C * m.m[2][2] <= 0)
            {
                func_80045E88(&m, targetOffset.vx, targetOffset.vy, targetOffset.vz);
                unk98.Set(m.t[0], m.t[1], m.t[2]);
                unk98.x -= target.x;
                unk98.y -= target.y;
                unk98.z -= target.z;
                unk7E = D_800C9F9A;
            }
            if (m.m[2][2] >= 0)
            {
                pos.z += offset.vz;
                target.z += targetOffset.vz;
            }
            else
            {
                pos.z -= offset.vz;
                target.z -= targetOffset.vz;
            }
            unk7C = m.m[2][2];
        }
        pos.x = GetNext(pos.x, unk80.x, unk7E);
        pos.y = GetNext(pos.y, unk80.y, unk7E);
        pos.z = GetNext(pos.z, unk80.z, unk7E);
        target.x += unk98.x;
        target.y += unk98.y;
        target.z += unk98.z;
        {
            s16 rest = D_800C9F9E;

            unk98.x = unk98.x * rest >> 12;
            unk98.y = unk98.y * rest >> 12;
            unk98.z = unk98.z * rest >> 12;
        }
        if (abs(unk98.x) < 2)
        {
            unk98.x = 0;
        }
        if (abs(unk98.y) < 2)
        {
            unk98.y = 0;
        }
        if (abs(unk98.z) < 2)
        {
            unk98.z = 0;
        }
        target.x = GetNext(target.x, unk8C.x, unk7E);
        target.y = GetNext(target.y, unk8C.y, unk7E);
        target.z = GetNext(target.z, unk8C.z, unk7E);
        amount = 60;
        if (unk4C < 34)
        {
            if (unk4C >= 32)
            {
                amount = unk3B8;
            }
        }
        FollowZoom(amount, unk7E);
        {
            s16 last = D_800C9FA4[mode].speed;

            if (unk7E != last)
            {
                if (unk7E > last)
                {
                    unk7E -= 0x40;
                }
                else
                {
                    unk7E += 0x40;
                }
                if (abs(unk7E - last) < 0x41)
                {
                    unk7E = last;
                }
            }
        }
        if (unk4C < 34)
        {
            if (unk4C >= 32)
            {
                if (unk3B4 != 0)
                {
                    if (--unk3B4 == 0)
                    {
                        SetCameraMode(D_800CA3B8, -1);
                    }
                }
            }
        }
        break;
    case 34:
    {
        const SVec* place = &((Spline*)unkA8)->last;
        Spline* way = (Spline*)unkFC;

        end.x = (place->vx >> amount) + unk3BC.x;
        end.y = (place->vy >> amount) + unk3BC.y;
        end.z = (place->vz >> amount) + unk3BC.z;
        place = &((Spline*)unkFC)->last;
        end2.x = (place->vx >> amount) + unk3BC.x;
        end2.y = (place->vy >> amount) + unk3BC.y;
        end2.z = (place->vz >> amount) + unk3BC.z;
        unk50 = way->last.pad;

        s32 ended = ((Spline*)unkA8)->func_8008FA38() == 1;

        ended += way->func_8008FA38() == 1;
        if (ended == 2)
        {
            unk7A = unk156;
            unk79 = unk156;
            SetCameraMode(D_800CA3B8, -1);
        }
        targetArea = unk156;
        area = targetArea;
        pos.Set(end2.x, end2.y, end2.z);
        target.Set(end.x, end.y, end.z);
        break;
    }
    default:
        func_80067D50(1, "CameraModeError2\n");
        break;
    }

    func_80064558(&pos, &worldPos, area);
    D_800CC5FC->target.x = worldPos.x;
    D_800CC5FC->target.y = worldPos.y;
    D_800CC5FC->target.z = worldPos.z;
    unk80 = pos;
    func_80064558(&target, &worldTarget, targetArea);
    D_800CC5FC->pos.x = worldTarget.x;
    D_800CC5FC->pos.y = worldTarget.y;
    D_800CC5FC->pos.z = worldTarget.z;
    unk8C = target;
    D_800CC5FC->func_8007AF44(unk50 * 0x1000 / 360);

    Vec3 a;
    Vec3 b;
    s16 yaw = func_8008F974(a = worldTarget, b = worldPos);

    rot.SetAngles(0, yaw + D_800CC604.vy, 0);
    unk192 = targetArea;
    CopyPlace(&unk184, &target);
    unk190 = rot.vy;
}

/* Which picture of the camera is shown */
void Scenario::func_8005E4D8()
{
    if (IsLoaded(this) == 0 && (u32)unk4C >= 6)
    {
        func_80067D50(1, "CameraModeError4 %d\n", unk4C);
        if (D_800CC5FC != NULL)
        {
            unk4C = 0;
            D_800D84AC = 0;
            D_800CC5FC->func_8007AF8C(2);
        }
    }
    switch (unk4C)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        func_8005E5F0();
        if (unk76 != unk75)
        {
            func_80066580();
            unk74 = 1;
        }
        else
        {
            unk74 = 0;
        }
        break;
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
    case 16:
    case 18:
    case 20:
    case 22:
    case 24:
    case 26:
    case 28:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
        break;
    default:
        func_80067D50(1, "CameraModeError3\n");
        break;
    }
    D_800D84AC++;
}

/* The side of a floor leads to another one */
inline s32 IsOpen(EdgeCollider* floor, s16 no) { return ((s32*)floor->edges)[1] & (1 << no); }

/* Find the floor where the player is, and the next one */
void Scenario::func_8005E5F0()
{
    if (unk260 == NULL || (unk00 & 1))
    {
        return;
    }

    ColliderBase* body = &unk260->collider;
    s32 old = unk158;
    Touch touch;

    if (unk15C == NULL)
    {
        if (func_800718E8(D_800CB61C, body, 11, &touch, NULL))
        {
            unk15C = (EdgeCollider*)touch.collider;
            unk158 = unk15C->unk58;
        }
        else
        {
            unk15C = NULL;
            unk158 = -1;
            old = -1;
        }
    }
    else if (!unk15C->IsInside(&body->GetPos(), &touch))
    {
        if (func_800718E8(D_800CB61C, body, 11, &touch, NULL))
        {
            unk15C = (EdgeCollider*)touch.collider;
            unk158 = unk15C->unk58;
        }
        else
        {
            unk15C = NULL;
            unk158 = -1;
            func_80067D50(1, "Scenario.cpp::CameraSelect() Not Found New Area\n");
            func_80067D50(1, "Pos = %X %X %X\n", body->GetPos().x, body->GetPos().y, body->GetPos().z);
            old = -1;
        }
    }
    if (unk158 != old)
    {
        func_8005F998(unk15C->GetOwner(), unk158);
        return;
    }
    if (frame & 3)
    {
        return;
    }

    EdgeCollider* next = NULL;

    if (func_800718E8(D_800CB61C, body, 11, &touch, unk15C))
    {
        next = (EdgeCollider*)touch.collider;
    }
    else
    {
        for (s32 i = 0; i < 4; i++)
        {
            Vec3 pos;

            pos.x = (D_800CA1F4[i].x * Cos(unk260->rot.vy) + D_800CA1F4[i].z * Sin(unk260->rot.vy)) >> 12;
            pos.y = 0;
            pos.z = (-(D_800CA1F4[i].x * Sin(unk260->rot.vy)) + D_800CA1F4[i].z * Cos(unk260->rot.vy)) >> 12;
            pos.x += unk260->pos.x;
            pos.y += unk260->pos.y;
            pos.z += unk260->pos.z;
            if (unk15C != NULL && unk15C->IsInside(&pos, &touch))
            {
                continue;
            }

            CameraBody around(&pos);

            if (func_800718E8(D_800CB61C, &around, 11, &touch, unk15C))
            {
                if (unk15C != NULL)
                {
                    Touch* found = &touch;

                    if (IsOpen(unk15C, found->no))
                    {
                        next = (EdgeCollider*)found->collider;
                        break;
                    }
                }
                else
                {
                    next = (EdgeCollider*)touch.collider;
                    break;
                }
            }
        }
    }
    if (next != NULL)
    {
        func_80066634(next->GetOwner(), next->unk58);
    }
}

inline EdgeCollider** GetFloor(AreaInfo* area, s32 no) { return (EdgeCollider**)(no * 4 + (s32)area->floors); }

/* Give a picture of the camera to a floor */
inline void Scenario::SetFloor(CameraPlace* change, s32 a, s16 b, s32 c, s16 d)
{
    s32 area = change->area;
    s32 picture = change->unk00;
    s32 no = change->no;
    s32 unk08 = change->unk08;
    s32 file = change->file;
    EdgeCollider** place = GetFloor(D_800CA2F4[area], no);

    (*place)->unk59 = picture;
    (*place)->unk5A = unk08;
    (*place)->unk5F = file;
    (*place)->SetOwner(area);
    SetFrom(*place, a, c);
    SetTo(*place, b, d);
    (*place)->Enable();
    spots[0].sector = a;
    spots[0].zoom = b;
    spots[1].sector = c;
    spots[1].zoom = d;
}

/* Turn off the floor with a picture */
inline void DisableFloor(AreaInfo* area, const CameraPlace* place)
{
    s32 picture = place->unk00;
    EdgeCollider** floors = area->floors;
    s32 count = area->floorCount->count;

    for (s32 i = 0; i < count; i++)
    {
        if (floors[i]->unk59 == picture)
        {
            floors[i]->Disable();
            break;
        }
    }
}
/* Turn the camera of a floor to another picture */
void Scenario::func_8005EB9C(const void* from, const void* to, s32 kind)
{
    D_800D84B0 = (CameraPlace*)from;
    D_800D84B4 = (CameraPlace*)to;
    D_800D84C0.unk00 = spots[0].sector;
    D_800D84C0.unk04 = spots[0].zoom;
    D_800D84C0.unk08 = spots[1].sector;
    D_800D84C0.unk0C = spots[1].zoom;

    s32 floor = ((CameraPlace*)from)->unk00;

    DisableFloor(D_800CA2F4[0], (CameraPlace*)from);
    SetFloor((CameraPlace*)to, kind, 60, -1, 60);
    func_8005F998(0, floor);
    unk158 = -1;
    unk15C = NULL;
    unk00 |= 1;
    unk260->unk1D4 |= 0x40000;
    func_80056FA8(*(void**)unk260->unk184, 1);
    D_800C74CC = 0;
    D_800C74D0 = 0;
    func_80044978(0, 16, 0, 40, 0);
    StartFade(0xFF, 0, 30, 0, 8, 2);
    func_8005FAD0(2, -1);
    func_8005AA1C(5, 0);
}

void Scenario::func_8005EDE8()
{
    s32 floor = D_800D84B0->unk00;

    DisableFloor(D_800CA2F4[0], D_800D84B4);

    s32 a = D_800D84C0.unk00;
    s16 b = D_800D84C0.unk04;
    s32 c = D_800D84C0.unk08;
    s16 d = D_800D84C0.unk0C;
    SetFloor(D_800D84B0, a, b, c, d);
    func_8005F998(0, floor);
    unk158 = -1;
    unk15C = NULL;
    unk00 &= ~1;
    unk260->unk1D4 &= ~0x40000;
    func_80056FA8(*(void**)unk260->unk184, 0);
    func_80044978(0, 16, 0, 40, 0);
    StartFade(0xFF, 0, 30, 0, 8, 2);
    func_80065960();
    func_8005AA1C(5, 1);
}

/* Make the player */
void Scenario::func_8005F018(s32 person)
{
    if (person == 0)
    {
        D_800C5640->func_8001CE18(0x35, 0);
    }
    else
    {
        D_800C5640->func_8001CE18(0x35, 1);
    }

    s32 flags = D_800C5640->func_8001CCD4(0x5E4);

    flags &= ~4;
    flags &= ~8;
    D_800C5640->func_8001CD94(0x5E4, flags);

    s32 clothes = IsLoaded(this);
    s32 area = func_80063C58();
    s32 no = func_80063C2C();
    s32 mode = func_80063C00();
    StartPlace* place = GetStart(((AreaData*)D_800CA2F4[area])->places, no);
    s32 sector = place->sector;
    s32 angle = place->angle;
    EnemyParam param;

    param.Clear();
    param.unk00 = 0x5E4;
    EnemyParam* p = &param;

    p->stat.unk00[0] = area;
    p->stat.unk00[4] = 0;
    p->stat.type = mode;
    p->stat.unk00[1] = sector;
    p->stat.unk00[2] = angle;
    p->unk06[0] = func_80064A50();
    p->unk0A = clothes;
    unk260 = (Player*)new MainPlayer(&param, unk48, 8);
    if (D_800C5640->func_8001CB9C(0x698, 10))
    {
        unk260->unk1D4 |= 0x800;
    }
    func_8005F1D8(0);
}

void Scenario::func_8005F1D8(s32 command)
{
    if (command == 0)
    {
        for (s32 i = 0; i < 4; i++)
        {
            unk1DD[i] = -1;
        }
        unk1DC = 0;
        unk1E1 = -1;
    }
    else if (command == 1)
    {
        if (unk260 != NULL)
        {
            if (unk1E1 != GetPlayer()->collider.GetOwner())
            {
                func_8005F1D8(0);
                unk1E1 = GetPlayer()->collider.GetOwner();
            }
            if (unk1DD[unk1DC] != GetPlayer()->unk260)
            {
                unk1DC = (unk1DC + 1) & 3;
                s32 no = GetPlayer()->unk260;

                unk1DD[unk1DC] = no;
            }
        }
    }
}

void Scenario::func_8005F2AC(s32 weapon)
{
    if (weapon == -1)
    {
        weapon = 0x2B;
    }
    D_800C5640->func_8001CE18(0x34, weapon);
    func_80064B38(weapon);

    s32 person = D_800C5640->func_8001CD64(0x35);
    s32 clothes = IsLoaded(this);
    s32 hand = func_8007DA38(weapon);

    func_8005F6E4(person, hand, clothes);
    func_8005F3F8(person, hand, clothes, 1);
    D_800C7FFC = 1;
    while (!func_8005F3F8(person, hand, clothes, 0))
    {
        VSync(0);
        D_800C8000->func_80036E44();
    }
    D_800C7FFC = 0;
}

/* Load the files of the hands and make their models; isStart: 1: only start; result: 1: done */
s32 Scenario::func_8005F3F8(s32 person, s32 hand, s32 clothes, s32 isStart)
{
    s32 result = 0;
    HandFiles* files = &D_800CC698[person][clothes][hand];

    if (isStart == 1)
    {
        D_800D84D2 = 0;
        D_800D84D0 = 0;
        return result;
    }
    switch (D_800D84D2)
    {
    case 0:
        for (s32 i = 0; i < 2; i++)
        {
            if (unk264[i] == -1 && files->files[i] != 0xFF)
            {
                D_800D84D8[D_800D84D0++] = files->files[i];
                unk264[i] = files->files[i];
            }
            else
            {
                D_800D84D8[D_800D84D0++] = 0;
            }
        }
        if (D_800D84D0 > 0)
        {
            D_800CA2E8.info->func_8007DDF4(D_800D84D0, D_800D84D8, 1, (u32*)unk284);
        }
        D_800D84D2++;
        break;
    case 1:
        if (D_800D84D0 > 0)
        {
            if (!D_800CA2E8.info->func_8007DDF4(D_800D84D0, D_800D84D8, 0, (u32*)unk284))
            {
                break;
            }
        }
        D_800D84D2++;
        break;
    case 2:
        if (D_800D84E0 == -1)
        {
            if (files->scene != 0xFF)
            {
                D_800D84E0 = files->scene;
                func_800640F8(D_800D84E0);
                D_800D84D2++;
                break;
            }
        }
        D_800D84D2 = 4;
        break;
    case 3:
        if (D_800D84E0 != -1)
        {
            if (!func_800640BC())
            {
                break;
            }
        }
        D_800D84D2++;
        break;
    case 4:
    {
        s32 id = files->models;
        ModelFile* file = D_800C7664->func_80031CF8(id);

        if (file != NULL)
        {
            D_800D84E4 = id;
            if (file->items != NULL)
            {
                ModelData* model = file->items + file->itemCount;

                while (model > file->items)
                {
                    model--;
                    model->func_80031EDC();
                }
            }
        }
        else
        {
            D_800D84E4 = -1;
        }
        D_800D84D0 = 0;
        result = 1;
        break;
    }
    }
    return result;
}

/* Free what the person had in the hands; hand: the new one, -1: none */
void Scenario::func_8005F6E4(s32 person, s32 hand, s32 clothes)
{
    HandFiles* files = &D_800CC698[person][clothes][hand];

    if (D_800D84E4 != -1)
    {
        ModelFile* file = D_800C7664->func_80031CF8(D_800D84E4);

        if (file != NULL && file->items != NULL)
        {
            ModelData* model = file->items + file->itemCount;

            while (model > file->items)
            {
                model--;
                model->func_80031E68();
            }
        }
        D_800D84E4 = -1;
    }
    if (hand == -1)
    {
        D_800D84D0 = 0;
        for (s32 i = 0; i < 2; i++)
        {
            if (unk264[i] != -1)
            {
                D_800D84D8[D_800D84D0++] = unk264[i];
                unk264[i] = -1;
            }
            else
            {
                D_800D84D8[D_800D84D0++] = 0;
            }
        }
        if (D_800D84E0 != -1)
        {
            func_80064078(D_800D84E0);
            D_800D84E0 = -1;
        }
    }
    else
    {
        D_800D84D0 = 0;
        for (s32 i = 0; i < 2; i++)
        {
            if (unk264[i] != -1 && files->files[i] != unk264[i])
            {
                D_800D84D8[D_800D84D0++] = unk264[i];
                unk264[i] = -1;
            }
            else
            {
                D_800D84D8[D_800D84D0++] = 0;
            }
        }
        if (D_800D84E0 != -1 && D_800D84E0 != files->scene)
        {
            func_80064078(D_800D84E0);
            D_800D84E0 = -1;
        }
    }
    if (D_800D84D0 > 0)
    {
        D_800CA2E8.info->func_8007EE5C(D_800D84D0, D_800D84D8, (s32)unk284);
    }
}

void Scenario::func_8005F998(s32 area, s32 no)
{
    EdgeCollider** floor = GetFloor(D_800CA2F4[area], no);
    s32 a = (*floor)->unk5B;
    s32 picture = (*floor)->unk59;
    s32 file = (*floor)->unk5F;

    spots[0].sector = a;
    spots[0].zoom = GetUnk5C(*floor);
    spots[1].sector = GetUnk5D(*floor);
    spots[1].zoom = GetUnk5E(*floor);
    unk76 = picture;
    D_800CA2EC->func_8007F60C(file);

    CameraInfo* info = &((CameraInfo*)D_800CA2F4[area]->floorCount->places)[picture];

    if (unk160 != NULL)
    {
        unk160->Disable();
    }
    unk160 = D_800CA2F4[area]->walls[info->wall];
    unk160->SetOwner(area);
    unk160->Enable();
}

void Scenario::func_8005FAD0(s32 kind, s32 time)
{
    s32 shape;
    s32 x;
    s32 top;
    s32 bottom;

    switch (kind)
    {
    case 0:
        D_800D84EC = 10;
        x = 160;
        top = 0;
        bottom = 64;
        shape = 2;
        break;
    case 2:
        D_800D84EC = 1;
        x = 40;
        top = 80;
        bottom = 80;
        shape = 15;
        break;
    case 3:
        D_800D84EC = 0;
        x = 160;
        top = 480;
        bottom = 0;
        shape = 15;
        break;
    case 1:
    default:
        D_800D84EC = 10;
        x = 0;
        top = 32;
        bottom = 48;
        shape = 3;
        break;
    }

    s32 old = D_800D84EA;

    if (time >= 0)
    {
        D_800D84EA = time - D_800D84EC;
        if (D_800D84EA <= 0)
        {
            D_800D84EA = 1;
        }
    }
    else
    {
        D_800D84EA = time;
    }
    if (old == 0 || shape != GetFade2()->isVisible)
    {
        SetShape(GetFade2(), shape, x, top, bottom);
        GetFade2()->func_8004EAC4(0, 0xFF, D_800D84EC, -1, GetScreenTable(), 8, 2);
    }
    func_80069CE4();
}

/* Open the scene; isStart: 1: only start; result: 1: done */
s32 Scenario::func_8005FC4C(s32 isStart)
{
    s32 result = 0;

    if (isStart == 1)
    {
        D_800D8490 = 0;
    }
    else
    {
        if (D_800C8014 != NULL)
        {
            D_800C8014->func_80038DF4(1, "OpenScene SW = %d\n", D_800D8490);
        }
        switch (D_800D8490)
        {
        case 2:
            func_80059FD8(1);
        case 0:
        case 1:
            D_800D8490++;
            break;
        case 3:
            if (!func_80059FD8(0))
            {
                break;
            }
            D_800D8490++;
        case 4:
            func_800643C0(D_800C8280[func_80064480()].unk08);
            unk48 = new SceneRoot(unk04);
            D_800CB61C = new CollisionManager;
            unk15C = NULL;
            unk158 = -1;
            unk160 = NULL;
            unk44 = 0;
            D_800D8490++;
        case 5:
            result = 1;
            break;
        }
    }
    return result;
}

/* Load the scene */
void Scenario::func_8005FDD4()
{
    if (unk42 == 1)
    {
        unk42 = 0;
        D_800D8494 = 0;
    }
    if (D_800C8014 != NULL)
    {
        D_800C8014->func_80038DF4(0x8000, "Loading SW = %d, Scene = %d\n", D_800D8494, func_80064480());
    }
    switch (D_800D8494)
    {
    case 0:
        if (unk1A == 1)
        {
            func_8006B880();
            if (D_800CB61C != NULL)
            {
                delete D_800CB61C;
                D_800CB61C = NULL;
            }
        }
        D_800C7654->SetBack(0, 0, 0);
        D_800D8494++;
        break;
    case 3:
        func_8006B57C();
        unk1A = 0;
        D_800CA2E8.Free();
        func_800644B4(unk24);
        SetNextScene(this, -1);
        if (func_80067C2C(this) != -1)
        {
            func_80064450(func_80067C2C(this));
            func_80067C38(this, -1);
        }
        D_800D8494++;
        break;
    case 6:
        D_800C74D4->delay = 0;
        func_8006A77C(0x7C, 4);
        if (unk394 == -1)
        {
            StartFade(0xFF, 0, 15, 0, 8, 2);
            StartTown();
        }
        func_8005A148(1);
        D_800D8496 = 0;
        D_800D8494++;
        break;
    case 7:
        if (!func_8005A148(0))
        {
            break;
        }
        event = 100;
        mode = 0;
        func_8006B930(func_80064480());
        D_800D8494++;
    case 8:
        GetHands();
        if (D_800D849C != -1)
        {
            func_8005F6E4(D_800D849C, D_800D84A4, D_800D84A0);
            if (D_800CA398 != NULL)
            {
                free3(D_800CA398);
            }
            D_800CA398 = NULL;
            D_800D8494++;
            break;
        }
        D_800D8494++;
        break;
    case 11:
        if (unk394 != -1)
        {
            func_80065334(unk394, 0x4E3);
            unk394 = -1;
            StartFade(0xFF, 0, 15, 0, 8, 2);
            StartTown();
        }
        D_800D8494++;
        break;
    case 12:
        func_8006A22C(1);
        D_800D8494++;
    case 13:
        if (func_8006A22C(0))
        {
            D_800D8494++;
        }
        break;
    case 14:
        D_800D8494++;
    case 15:
        if (!(unk00 & 2))
        {
            unk00 |= 2;
            D_800C74D8 = new FileLoader;
            D_800C74D8->func_8003BC08(0x16);
            D_800D8494++;
        }
        else
        {
            D_800D8494 = 21;
        }
        break;
    case 16:
        if (!D_800C74D8->func_8003BB94())
        {
            D_800D8494++;
        }
        break;
    case 17:
        func_8006A9D8(0, 1);
        D_800D8494++;
    case 18:
        if (func_8006A9D8(0, 0))
        {
            func_8006A934(0);
            D_800D8494++;
        }
        break;
    case 19:
        D_800C8000->func_80036E7C(17, 0, 0);
        D_800D8494++;
    case 20:
        if (D_800C8000->func_80036E74())
        {
            D_800D8494++;
            unk2A4->unk1C |= TravelText::eText;
        }
        break;
    case 21:
        func_80067B8C();
        D_800CA398 = malloc3(0x8000);
        GetHands();
        if (D_800D849C == -1)
        {
            D_800D8494 = 23;
        }
        else
        {
            func_8005F3F8(D_800D849C, D_800D84A4, D_800D84A0, 1);
            D_800D8494++;
        }
        break;
    case 22:
        GetHands();
        if (func_8005F3F8(D_800D849C, D_800D84A4, D_800D84A0, 0))
        {
            D_800D8494++;
        }
        break;
    case 23:
        func_8005FC4C(1);
        D_800D8494++;
        break;
    case 24:
        if (func_8005FC4C(0))
        {
            D_800D8494++;
        }
        break;
    case 25:
        func_8006B284(1);
        D_800D8494++;
        break;
    case 26:
        if (func_8006B284(0))
        {
            StartFade(0x40, 0xFF, 4, 0, 8, 2);
            unk2A4->func_8008A7E0();
            D_800D8496 = 0;
            SetDelay(D_800C74D4, 1);
            D_800D8494++;
        }
        break;
    case 27:
        if (D_800D8496++ >= 5)
        {
            func_8006A7A4(0x7C, 0);
            D_800D8494++;
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 9:
    case 10:
        D_800D8494++;
        break;
    case 28:
        StartFade(0x80, 0, 10, 0, 2, 2);
        func_80065238();
        event = 0;
        mode = 0;
        unk10 = -1;
        func_8006B68C();
        func_8006B930(func_80064480());
        unk1A = 1;
        func_800657A0();
        func_80064C04();
        func_80064BD4();
        func_80064AB4();
        func_80064A88();
        func_8008C848(-1, -1, -1, -1);
        func_800657A0();
        D_800C74CC = 0;
        D_800C74D0 = 0;
        SetMode(this, 1, 0);
        if (unk1F4 != NULL)
        {
            new Caption(0, -0x58, 2, 14, (const char**)unk1F4, 60, 0x30, &D_800C8004->table, unk04, 0);
            unk1F4 = NULL;
        }
        func_8006495C(90);
        func_8006A77C(0x7C, 30);
        break;
    }
}

/* A frame of the game */
void Scenario::func_800607A4()
{
    if (func_80044960())
    {
        if (unk168 != 0)
        {
            if (func_800653E8(unk16C, unk170, 0) && unk164 != NULL)
            {
                ((UsedThing*)unk164)->flags |= 1;
            }
            func_80064C04();
        }

        s16 area;
        s16 x;
        s16 y;
        s16 z;
        s16 angle;

        if (unk260 != NULL)
        {
            area = unk260->collider.GetOwner();
            if (IsLoaded(this) == 0 && area != 0)
            {
                Vec3 pos = unk260->pos;

                func_800644F0(&pos, area, &pos, 0);
                area = 0;
                x = pos.x;
                y = pos.y;
                z = pos.z;
            }
            else
            {
                Vec3* pos = &unk260->pos;

                x = pos->x;
                y = pos->y;
                z = pos->z;
            }
            angle = unk260->rot.vy;
        }
        else
        {
            area = 0;
            z = 0;
            y = 0;
            x = 0;
            angle = 0;
        }
        D_800C5640->func_8001CDEC(0x3C, area);
        D_800C5640->func_8001CDEC(0x3E, x);
        D_800C5640->func_8001CDEC(0x40, y);
        D_800C5640->func_8001CDEC(0x42, z);
        D_800C5640->func_8001CDEC(0x854, angle);
        func_80092E94();
        func_80064AB4();
        func_80064A88();
        unk3C8 = 0;
        if (IsPlayerReady() && unk74 == 0)
        {
            if (D_800CA40C->func_800694C0(13))
            {
                func_80065550();
            }
#ifdef PLATFORM_PC
            else if (psx_map_pressed())
            {
                /* the menu, at its map: leaving that goes back to the game */
                D_800C5640->func_8001CE18(0x39, 2);
                D_800C5640->func_8001CDEC(0x8A, func_800643C8());
                func_80060F14();
            }
#endif
            else if (D_800CA40C->func_800694C0(14))
            {
                func_8006138C();
                unk3C8 = 1;
            }
        }
        func_8008C848(-1, -1, -1, -1);
        func_80060C50();
        if (frame == 0)
        {
            D_800CA40C->func_8006958C();
            D_800C7634->func_8002E2C4();
        }
        func_80065760();
        if (frame == 0)
        {
            D_800CA40C->func_8006958C();
            D_800C7634->func_8002E2C4();
        }
        frame++;
    }
}

/* The alarm */
void Scenario::func_80060AB4()
{
    s32 old = unk40;

    switch (old)
    {
    case 0:
        new AlertMark(unk48, 0x11);
        unk40++;
        break;
    case 1:
        if (unk3C > 60)
        {
            unk40++;
        }
        break;
    case 2:
        if (!func_80044960())
        {
            return;
        }
        D_800C7634->func_8002E2C4();
        unk40++;
        break;
    case 3:
        func_80065364(unk38);
        D_800C7634->func_8002E2C4();
        SetMode(this, 1, 0);
        func_80063B0C(0, 0, 3);
        break;
    }
    if (unk40 != old)
    {
        unk3C = 0;
    }
    else
    {
        unk3C++;
    }
}

/* Secret codes of the second pad */
void Scenario::func_80060C50()
{
    PadManager* pads = D_800C7634;
    s32 key = -1;

    if (GetPad(pads, 1)->IsTriggered(0x1000))
    {
        key = 0;
    }
    if (GetPad(pads, 1)->IsTriggered(0x4000))
    {
        key = 1;
    }
    if (GetPad(pads, 1)->IsTriggered(0x8000))
    {
        key = 2;
    }
    if (GetPad(pads, 1)->IsTriggered(0x2000))
    {
        key = 3;
    }
    if (GetPad(pads, 1)->IsTriggered(4))
    {
        key = 4;
    }
    if (GetPad(pads, 1)->IsTriggered(8))
    {
        key = 7;
    }
    if (GetPad(pads, 1)->IsTriggered(0x40))
    {
        key = 8;
    }
    if (GetPad(pads, 1)->IsTriggered(1))
    {
        key = 9;
    }
    if (GetPad(pads, 1)->IsTriggered(0x20))
    {
        key = 10;
    }
    if (GetPad(pads, 1)->IsTriggered(0x80))
    {
        key = 11;
    }
    if (GetPad(pads, 1)->IsTriggered(0x10))
    {
        key = 12;
    }
    if (GetPad(pads, 1)->IsTriggered(0x100))
    {
        key = 14;
    }
    if (key == -1)
    {
        return;
    }
    if (key == 8)
    {
        unk1E2 = 0;
        return;
    }
    if (unk1E2 < 0)
    {
        return;
    }
    if (unk1E2 < 16)
    {
        unk1E3[unk1E2++] = key;
    }

    s32 code = -1;

    for (s32 i = 0;; i++)
    {
        const u8* keys = D_800CA25C[i];

        if (keys == NULL)
        {
            break;
        }
        s32 n = 0;

        while (n <= unk1E2)
        {
            if (keys[n] == 0xFF)
            {
                code = i;
                goto found;
            }
            if ((u8)unk1E3[n] != keys[n])
            {
                break;
            }
            n++;
        }
    }
found:
    if (code == -1)
    {
        return;
    }
    switch (code)
    {
    case 0:
        ((CodeFlags*)&D_800C74E4)->code0 ^= 1;
        break;
    case 1:
        if (unk260 != NULL)
        {
            GetPlayer()->gun->func_8007D794(GetPlayer()->gun->kind);
        }
        break;
    case 2:
        if (GetPlayer() != NULL)
        {
            GetPlayer()->func_80087834(0x1000);
        }
        break;
    case 5:
        if (!D_800C5640->func_8001CB9C(0x698, 11))
        {
            ((CodeFlags*)&D_800C74E4)->code5 ^= 1;
        }
        break;
    case 6:
        unk30 = 1;
        break;
    case 3:
        code = -1;
        break;
    case 4:
        code = -1;
        break;
    case 7:
        code = -1;
        break;
    case 8:
        code = -1;
        break;
    }
    if (code != -1)
    {
        PlaySound(10);
    }
    unk1E2 = -1;
}

/* Load the program of the menu, 1: done */
inline s32 LoadMenu(FileLoader* loader, s32 isStart)
{
    return D_800C74D4->func_8002B110(loader, 1, "MENU", D_80012FD8, isStart);
}

/* The menu of the items */
s32 Scenario::func_80060F14()
{
    CountCaptions();
    func_80044978(0, 16, 0, 40, 0);
    DrawSync(0);
    if (IsLoaded(this) == 0)
    {
        D_800CA2EC->func_8007F488();
    }
    func_8006AAC8(0);
    if (IsLoaded(this) == 1)
    {
        func_8006AAC8(2);
    }
    if (IsLoaded(this) == 1)
    {
        func_80061600(0);
    }
    func_80065688();

    s32 old = func_80064B0C();

    if (D_800C5640->func_8001CB9C(0x698, 10))
    {
        func_80064B38(2);
        old = 2;
    }
    ChangeFlags(&D_800C8004->objects, 8, 2);
    D_800C7654->Hide();
    D_800CC5FC->func_8007AD4C();

    s32 isLoaded = 0;
    s32 isStart = 1;

    while (1)
    {
        if (isLoaded)
        {
            break;
        }
        isLoaded = LoadMenu(D_800CA2E8.info->loader, isStart);
        isStart = 0;
    }

    s32 time = func_800649F8();
    s32 frames = VSync(-1);

    if (D_800CA398 != NULL)
    {
        free3(D_800CA398);
    }
    D_800CA398 = NULL;

    GameMenu* menu = new GameMenu();

    menu->func_8001FD9C();
    delete menu;
    func_80067B8C();
    D_800CA398 = malloc3(0x8000);
    frames = VSync(-1) - frames;
    frames /= 2;
    func_800649CC(time + frames);
    D_800C74D8->func_8003BAD4();
    D_800CC5FC->func_8007ACD0();
    func_8006A740();
    DrawSync(0);
    D_800C7654->Show();
    ChangeFlags(&D_800C8004->objects, 2, 8);

    s32 weapon = func_80064B0C();

    if (weapon != old)
    {
        if (weapon == 2)
        {
            weapon = 0x2B;
            unk260->unk1D4 |= 0x800;
            D_800C5640->func_8001CC54(0x698, 10);
        }
        else
        {
            unk260->unk1D4 &= ~0x800;
            D_800C5640->func_8001CADC(0x698, 10);
        }
        func_8005F2AC(weapon);
    }
    if (func_80064AE0() == 3)
    {
        func_8008C564();
        func_80064AB4();
        func_80063BA0();
    }
    func_80065618();
    func_8006A9D8(0, 1);
    while (!func_8006A9D8(0, 0))
    {
    }
    if (IsLoaded(this) == 1)
    {
        func_8006A9D8(2, 1);
        while (!func_8006A9D8(2, 0))
        {
        }
    }
    if (IsLoaded(this) == 1)
    {
        func_80061690(0);
    }
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    unk390 = 0;
    func_8005FAD0(3, 1);
    return 0;
}

/* The options */
s32 Scenario::func_8006138C()
{
    PlaySound(9);
    CountCaptions();
    DrawSync(0);
    if (IsLoaded(this) == 0)
    {
        D_800CA2EC->func_8007F488();
    }
    if (IsLoaded(this) == 1)
    {
        func_80061600(0);
    }
    func_800655E4();
    HidePlaces(D_800C8004);
    D_800CC5FC->func_8007AD4C();

    OptionScreen* screen = new OptionScreen(D_800C74D8);

    screen->func_8001FD9C();
    delete screen;
    D_800C74D8->func_8003BAD4();
    D_800CC5FC->func_8007ACD0();
    func_8006A740();
    ShowPlaces(D_800C8004);
    func_800655B0();
    if (IsLoaded(this) == 1)
    {
        func_80061690(0);
    }
    D_800CA40C->func_800695F8((s32)D_800C74E4.keyType);
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    return 0;
}

void Scenario::func_80061600(s32 command)
{
    s32 kind = func_8006AD3C();

    switch (command)
    {
    case 0:
        if (unk2A8 != NULL && D_800C5640->func_8001CD64(0x6A0) != 2)
        {
            func_800DACB0(unk2A8->unk58);
        }
        func_8006AC88(kind, 1);
        break;
    case 1:
        if (unk2A8 != NULL && D_800C5640->func_8001CD64(0x6A0) != 2)
        {
            func_800DACB0(unk2A8->unk58);
        }
        func_8006AC88(kind, 1);
        break;
    default:
        if (unk2A8 != NULL && D_800C5640->func_8001CD64(0x6A0) != 2)
        {
            func_800DACB0(unk2A8->unk58);
        }
        func_8006AC88(kind, 1);
        break;
    }
}

void Scenario::func_80061690(s32 command)
{
    s32 kind = func_8006AD3C();

    if (command == 0)
    {
        func_8006AB3C(kind, 1, 1);
        while (!func_8006AB3C(kind, 1, 0))
        {
        }
    }
    else if (command == 1)
    {
        func_8006AB3C(kind, 1, 1);
        while (!func_8006AB3C(kind, 1, 0))
        {
        }
    }
    else
    {
        func_8006AB3C(kind, 1, 1);
        while (!func_8006AB3C(kind, 1, 0))
        {
        }
    }
    if (unk2A8 != NULL && D_800C5640->func_8001CD64(0x6A0) != 2)
    {
        func_800DAD20(unk2A8->unk58, kind);
    }
}

/* Show a message, the result is the answer */
s32 Scenario::func_800617B8(const char* const* text, s32 kind)
{
    DrawSync(0);
    AddFlags(&D_800C8004->objects, 8);
    ClearFlags(&D_800C8004->front, 2);
    AddFlags(&D_800C8004->table, 8);
    AddFlags(&D_800C8004->back, 8);

    s32 frames = VSync(-1);
    MessageScreen* screen = new MessageScreen((const char**)text, kind);

#ifdef PLATFORM_PC
    nd_wide_next = 1; /* the game is still there behind it */
#endif
    screen->func_8001FD9C();
    delete screen;
    frames = VSync(-1) - frames;
    func_8006495C(frames / 2);
    DrawSync(0);
    ClearFlags(&D_800C8004->objects, 8);
    AddFlags(&D_800C8004->front, 2);
    ClearFlags(&D_800C8004->table, 8);
    ClearFlags(&D_800C8004->back, 8);
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    return D_800CA410;
}

/* Play a movie; scene: the sounds after it, -2: none; options 1: the picture stays white, 4: keep the picture before it, 8: the one after it */
void Scenario::func_80061954(s32 no, s32 scene, s32 options)
{
    CountCaptions();
    if (!(options & 0x100))
    {
        D_800C8000->func_80036B7C();
    }
    if (!(options & 0x200))
    {
        D_800C8000->func_80036AEC();
    }
    func_80044978(0, 26, 0, 20, 0);
    if (!(options & 0x20))
    {
        if (IsLoaded(this) == 0)
        {
            D_800CA2EC->func_8007F488();
        }
    }
    if (!(options & 4))
    {
        if (!(options & 0x80))
        {
            if (IsLoaded(this) == 1)
            {
                func_80061600(1);
            }
        }
        func_8006AAC8(0);
        StoreImage(&D_800CA2B4, (u_long*)PSX_WORK(0x8011B000));
        MoveImage(&D_800CA2BC, D_800CA2C4.x, D_800CA2C4.y);
        MoveImage(&D_800CA2CC, D_800CA2D4.x, D_800CA2D4.y);
        DrawSync(0);
    }
    VSync(2);
    DrawSync(0);
    ChangeFlags(&D_800C8004->objects, 8, 2);
    ChangeFlags(&D_800C8004->table, 8, 2);
    ChangeFlags(&D_800C8004->back, 8, 2);
    VSync(20);

    u32 color = *(u32*)&D_800C7654->back;

    D_800C7654->SetBackColor(0);
    D_800C7654->Hide();

    RECT area;

    area.x = 0;
    area.y = 0;
    area.w = 320;
    area.h = 240;
    func_8002DB28(&area, 0, 0, 0);
    if (unk398 >= 2)
    {
        VSync(unk398);
    }

    s32 frames = VSync(-1);

    if (D_800CA398 != NULL)
    {
        free3(D_800CA398);
    }
    D_800CA398 = NULL;

    MovieTask* movie = new MovieTask(no, options);

    movie->func_8001FD9C();
    delete movie;
    func_80067B8C();
    D_800CA398 = malloc3(0x8000);
    if (unk39C >= 2)
    {
        VSync(unk39C);
    }
    frames = VSync(-1) - frames;
    func_8006495C(frames / 2);
    if (!(options & 8))
    {
        s32 isLoud = ((u32)options >> 10) & 1;

        LoadImage(&D_800CA2B4, (u_long*)PSX_WORK(0x8011B000));
        MoveImage(&D_800CA2C4, D_800CA2BC.x, D_800CA2BC.y);
        MoveImage(&D_800CA2D4, D_800CA2CC.x, D_800CA2CC.y);
        func_8006A9D8(0, 1);
        while (!func_8006A9D8(0, 0))
        {
        }
        if (isLoud == 1)
        {
            func_8006A934(0);
        }
        DrawSync(0);
    }
    if (scene != -2)
    {
        func_8006A168(scene, 1);
    }
    if (D_800C5640->func_8001CD64(0x85B) == 0)
    {
        if (unk306 != -1)
        {
            D_800C8000->func_8003631C(unk306, 0);
        }
    }
    if (!(options & 0x300))
    {
        D_800C8000->func_80036998(60, 0x7F);
    }
    if (!(options & 0x200))
    {
        D_800C8000->func_800369C4();
    }
    if (!(options & 0x48))
    {
        if (IsLoaded(this) == 1)
        {
            func_80061690(1);
        }
    }
    DrawSync(0);
    ChangeFlags(&D_800C8004->back, 2, 8);
    ChangeFlags(&D_800C8004->table, 2, 8);
    ChangeFlags(&D_800C8004->objects, 2, 8);
    D_800C7654->SetBackColor(color);
    D_800C7654->Show();
    if (!(options & 1))
    {
        StartFade(0xFF, 0, 30, 0, 0, 2);
    }
    else
    {
        D_800D84EA = 0;
        StartFade(0xFF, 0xFF, 1, 1, 0, 2);
    }
    unk398 = 0;
    unk39C = 0;
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    unk390 = 0;
}

/* Another screen, such as the lock of a door; options 1: without the sound, 2: the music goes on */
s32 Scenario::func_80061F14(s32 type, s32 no, s32 options)
{
    if (!(options & 1))
    {
        PlaySound(9);
    }
    CountCaptions();
    func_80044978(0, 16, 0, 40, 0);
    DrawSync(0);
    if (!(options & 2))
    {
        func_8006A614();
    }
    if (IsLoaded(this) == 0)
    {
        D_800CA2EC->func_8007F488();
    }
    if (IsLoaded(this) == 1)
    {
        func_80061600(2);
    }
    ChangeFlags(&D_800C8004->objects, 8, 2);
    ChangeFlags(&D_800C8004->table, 8, 2);
    ChangeFlags(&D_800C8004->back, 8, 2);
    D_800C7654->Hide();

    s32 frames = VSync(-1);

    D_800CC5FC->func_8007AD4C();
    if (D_800CA398 != NULL)
    {
        free3(D_800CA398);
    }
    D_800CA398 = NULL;

    s32 result = func_8006BCE0(type, no);

    func_80067B8C();
    D_800CA398 = malloc3(0x8000);
    D_800CC5FC->func_8007ACD0();
    frames = VSync(-1) - frames;
    func_8006495C(frames / 2);
    DrawSync(0);
    D_800C7654->Show();
    ChangeFlags(&D_800C8004->back, 2, 8);
    ChangeFlags(&D_800C8004->table, 2, 8);
    ChangeFlags(&D_800C8004->objects, 2, 8);
    if (IsLoaded(this) == 1)
    {
        func_80061690(2);
    }
    func_8006A650();
    func_8005FAD0(3, 1);
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    unk390 = 0;
    return result;
}

s32 Scenario::func_80062204()
{
    s32 result = 0;

    if (IsTalkEnd())
    {
        if (unk260 != NULL && GetPlayer()->unk248 != 0)
        {
            GetPlayer()->unk248 = 0;
            result = 1;
        }
    }
    return result;
}

s32 Scenario::func_80062298(ColliderBase* collider, s32 door, s32 area, s32 used)
{
    s32 result = 0;
    DoorPlace* place = GetDoor(area, door, 0);
    s16 angle = place->angle;
    s32 sector = place->sector;
    s16 radius = place->radius;

    if (abs(func_80093490(angle, collider->GetAngle())) < 0x200)
    {
        ShortPos* p = func_800646FC(area, sector);
        Vec3 pos;

        pos.Set(p->x, p->y, p->z);
        if (area != collider->GetOwner())
        {
            func_800644F0(&pos, area, &pos, collider->GetOwner());
        }
        if (collider->GetSquaredDepth(&pos, radius) != -1)
        {
            SetUsed(used);
            unk1D0 = door;
            unk1CC = area;
            if (door != unk1B0 || area != unk1AC)
            {
                result = 1;
            }
            else
            {
                result = 2;
            }
        }
    }
    return result;
}

s32 Scenario::func_80062458(ColliderBase* collider, s32 door, s32 area, s32 used)
{
    s32 result = 0;
    DoorPlace* place = GetDoor(area, door, 0);
    s32 sector = place->sector;
    s16 radius = place->radius;
    ShortPos* p = func_800646FC(area, sector);
    Vec3 pos;

    pos.Set(p->x, p->y, p->z);
    if (area != collider->GetOwner())
    {
        func_800644F0(&pos, area, &pos, collider->GetOwner());
    }

    Vec3 own;
    Vec3 own2;
    Vec3 to;
    s16 angle = func_8008F974(own = (own2 = collider->GetPos()), to = pos);

    if (abs(func_80093490(angle, collider->GetAngle())) < 0x200)
    {
        if (collider->GetSquaredDepth(&pos, radius) != -1)
        {
            SetUsed(used);
            unk1D0 = door;
            unk1CC = area;
            if (door != unk1B0 || area != unk1AC)
            {
                result = 1;
            }
            else
            {
                result = 2;
            }
        }
    }
    return result;
}

s32 Scenario::func_800626A0(ColliderBase* collider, s32 door, s32 area, s32 used)
{
    s32 result = 0;

    if (area == collider->GetOwner())
    {
        DoorPlace* place = GetDoor(area, door, 0);
        s32 sector = place->sector;
        s16 radius = place->radius;
        ShortPos* p = func_800646FC(area, sector);
        Vec3 pos;

        pos.Set(p->x, p->y, p->z);
        if (area != collider->GetOwner())
        {
            func_800644F0(&pos, area, &pos, collider->GetOwner());
        }
        if (collider->GetSquaredDepth(&pos, radius) != -1)
        {
            SetUsed(used);
            unk1C8 = door;
            unk1C4 = area;
            if (door != unk1A8 || area != unk1A4)
            {
                result = 1;
            }
            else
            {
                result = 2;
            }
        }
    }
    return result;
}

s32 Scenario::func_8006281C(ColliderBase* collider, s32 door, s32 area, s32 isFacing, s32 used)
{
    s32 result = 0;

    if (area == collider->GetOwner())
    {
        DoorPlace* place = GetDoor(area, door, 2);
        s32 sector = place->sector;
        s16 angle = place->angle;
        s16 radius = place->radius;
        ShortPos* p = func_800646FC(area, sector);
        Vec3 pos;

        pos.Set(p->x, p->y, p->z);
        if (collider->func_80070698(&pos, angle, radius) != -1)
        {
            s32 isRight = 1;

            if (isFacing == 1)
            {
                isRight = (u16)func_80093490(collider->GetAngle(), angle) < 0x800;
            }
            if (isRight)
            {
                func_80067D78(1, 0xFF, "ON LINE SW\n");
                SetUsed(used);
                unk1D8 = door;
                unk1D4 = area;
                if (door != unk1B8 || area != unk1B4)
                {
                    result = 1;
                }
                else
                {
                    result = 2;
                }
            }
        }
    }
    return result;
}

void Scenario::func_800629E0()
{
    if (D_800CA2DC == -1)
    {
        return;
    }
    s32 step;

    switch (step = unk44)
    {
    case 0:
        if (D_800CA2E2 != -1)
        {
            DoorPlace* place = &((DoorPlace*)((AreaData*)D_800CA2F4[D_800CA2E1])->shapes->lists[0])[D_800CA2E2];
            s16 angle = place->angle;
            SVec point;
            Vec3 pos;

            point.Copy((SVec*)func_800646FC(D_800CA2E1, place->sector));
            pos.z = point.vz;
            pos.x = point.vx;
            pos.y = point.vy;
            Player* player = unk260;
            s32 newArea = D_800CA2E1;
            player->nextArea = newArea;
            D_800D84A8 = 0;
            D_800D84AA = 30;
            unk260->nextPos = pos;
            unk260->nextAngle = angle;
            switch (D_800CA2DF)
            {
            case 0:
                GetPlayer()->func_80087794(0x15);
                break;
            case 1:
                break;
            case 5:
                GetPlayer()->func_80087794(0xF);
                D_800D84A8 = 20;
                D_800D84AA = 45;
                break;
            case 4:
            case 6:
                GetPlayer()->func_80087794(0xE);
                D_800D84A8 = 30;
                break;
            case 7:
                GetPlayer()->func_80087794(0xF);
                D_800D84A8 = 20;
                break;
            case 2:
            case 3:
            case 8:
                GetPlayer()->func_80087794(6);
                break;
            case 9:
                GetPlayer()->func_80087794(0x2A);
                D_800D84A8 = 20;
                D_800D84AA = 40;
                break;
            }
            unk44 = 1;
        }
        else
        {
            StartScene();
            D_800D84A8 = 0;
            D_800D84AA = 0;
            func_8006A7A4(0x7C, 1);
            StartFade(0xFF, 0xFF, 4, 0, 2, 2);
            SetMode(this, 0, 0);
        }
        break;
    case 1:
        break;
    case 2:
        if (D_800D84A8-- <= 0)
        {
            func_8006A7A4(0x7C, D_800D84AA);
            StartFade(0, 0xFF, 30, 0x40, 2, 2);
            unk44 = 3;
        }
        break;
    case 3:
        if (D_800D84AA-- <= 0)
        {
            StartScene();
            SetMode(this, 0, 0);
        }
        break;
    }
}

void Scenario::func_80062E08(s32 area, s32 sector, s32 angle)
{
    if (unk260 != NULL)
    {
        SVec place;
        Vec3 pos;

        place.Copy((SVec*)D_800CA2F4[area]->finder->list->points[sector]);
        pos.z = place.vz;
        pos.x = place.vx;
        pos.y = place.vy;
        unk260->nextArea = area;
        GetPlayer()->func_80086D00();
        unk260->nextPos = pos;
        unk260->nextAngle = angle;
        GetPlayer()->func_80086D14();
    }
}

/* Make an enemy, or count it if there was no memory */
void Scenario::func_80062EF8(s32 no, s32 weapon, s32 flag)
{
    EnemyParam param;
    EnemyParam* p = &param;

    param.Clear();

    s32 flags = (s16)D_800C5640->func_8001CCD4(flag);

    flags &= ~4;
    flags &= ~8;
    D_800C5640->func_8001CD94(flag, flags);
    param.unk00 = flag;
    p->unk06[1] = D_800C5640->func_8001CD34(unk08);
    p->stat.unk00[0] = weapon;
    p->unk06[0] = D_800C74E4.unk0_4;
    p->unk0A = IsLoaded(this);
    p->no = no;
    if (func_80058C2C(p, unk48, 14) == 0)
    {
        s16 count = D_800C5640->func_8001CD34(0x26);
        s16 most = 0x7FFE;

        if (count <= most)
        {
            count++;
        }
        D_800C5640->func_8001CDEC(0x26, count);
    }
}

const s16* Scenario::func_80063054()
{
    s32 no = -1;

    if (D_800C8000->banks[5] != NULL)
    {
        s32 file = D_800C8000->banks[5]->no;
        s16 place = file - 23;

        switch (place)
        {
        case 51:
            no = 0;
            break;
        case 52:
            no = 1;
            break;
        case 33:
            no = 2;
            break;
        case 34:
            no = 3;
            break;
        case 35:
            no = 4;
            break;
        case 36:
            no = 5;
            break;
        case 37:
            no = 6;
            break;
        case 38:
            no = 7;
            break;
        case 39:
            no = 8;
            break;
        case 0:
            no = 9;
            break;
        default:
            no = -1;
            break;
        }
    }

    const s16* sounds;

    if (no == -1)
    {
        no = IsLoaded(this) != 0;
        sounds = D_80015FB4[no];
    }
    else
    {
        sounds = D_80015FD4[no];
    }
    return sounds;
}

inline s32 IsEnemy2(ColliderBase* c)
{
    s32 kind = c->kind;
    s32 result = 0;

    if (kind == 2)
    {
        result = 1;
    }
    else if (kind == 3)
    {
        result = 1;
    }
    return result;
}

void Scenario::func_80063160()
{
    ColliderBase* first = (ColliderBase*) D_800CB61C->colliders->GetFirst();
    ColliderBase* node = first;
    s32 count = 0;
    s32 flag;

    if (node != NULL)
    {
        do
        {
            if (IsEnemy2(node))
            {
                flag = node->unk14;

                if (flag != 0)
                {
                    enemies[count] = flag;
                    enemyStates[count] = (D_800C5640->func_8001CCD4(flag) >> 8) & 0xF;
                    count++;
                }
                if (count >= 15)
                {
                    func_80067D50(1, "Scenario::ENEMY ACTIVE ERROR\n");
                    break;
                }
            }
            node = (ColliderBase*)node->prev;
        } while (node != first);
    }
    enemies[count] = 0;

    s32 i = 0;

    while (1)
    {
        flag = enemies[i];
        if (flag == 0)
        {
            break;
        }
        D_800C5640->func_8001CD94(flag, D_800C5640->func_8001CCD4(flag) & ~0xF00);
        i++;
    }
}

extern "C"
{

/* Where a thing of a size is on the screen; result: 1: it is in front of the camera */
s32 func_800632A8(Vec3* pos, s16 width, s16 height, RECT* out, s32* depth)
{
    s32 result = 0;
    s16 screen;
    DVECTOR xy;
    Matrix m;
    s32 flag;

    screen = GetScreenDistance();
    m.Identity();
    m.SetTrans(pos);
    gte_SetRotMatrix(&D_800C8004->view);
    gte_SetTransMatrix(&D_800C8004->view);
    func_8004DF6C(&D_800C8004->view, *(Vec3*)m.t);
    func_8002FBF8(&m);
    func_80067C88(0, 0);
    gte_rtps();
    gte_stsxy(&xy);
    gte_wait();
    gte_stsz(depth);
    gte_stflg(&flag);
    if (flag >= 0 && *depth > 16)
    {
        s32 scale = (screen << 16) / *depth;
        s32 half = (scale * width) >> 16;

        out->x = xy.vx - half;
        out->y = xy.vy;
        out->w = half << 1;
        out->h = (scale * height) >> 16;
        result = 1;
    }
    return result;
}

void func_80063464(ObjList* list, RECT* area, s32 kind, CVECTOR color, s32 isFilled) {}

}

void Scenario::func_8006346C()
{
    for (s32 i = 0; enemies[i] != 0; i++)
    {
        s32 flag = enemies[i];
        s32 state = enemyStates[i];

        D_800C5640->func_8001CD94(flag, (D_800C5640->func_8001CCD4(flag) & ~0xF00) | (state & 0xF) << 8);
    }
}

void Scenario::func_80063500(s32 id)
{
    if (id != 0)
    {
        s32 n = GetNibble(id, 4) + 1;

        if (n > 15)
        {
            n = 15;
        }
        SetHigh(id, n);
    }

    AddCount(1);
}

void Scenario::func_800635D0(s32 id)
{
    if (id != 0)
    {
        s32 n = GetNibble(id, 4) + 1;

        if (n > 15)
        {
            n = 15;
        }
        SetHigh(id, n);
    }
}

void Scenario::func_80063664(s32 id)
{
    if (id != 0)
    {
        s32 n = GetNibble(id, 8);

        SetThird(id, n - 1);
    }
}

void Scenario::func_800636E8(s32 id)
{
    if (id != 0)
    {
        s32 n = GetNibble(id, 8);

        SetThird(id, n + 1);
    }
}

s32 Scenario::func_8006376C(s32 no)
{
    s32 id = D_800CA2E4->unk17C + no * 2;

    return GetNibble(id, 8);
}

s32 Scenario::func_800637A8(s32 id) { return GetNibble(id, 8); }

void Scenario::func_800637D4(s32 no, s32 n)
{
    s32 id = D_800CA2E4->unk17C + no * 2;

    if (n > 15)
    {
        n = 15;
    }
    SetHigh(id, n);
}

void Scenario::func_8006385C(s32 id, s32 n)
{
    if (n > 15)
    {
        n = 15;
    }
    SetHigh(id, n);
}

s32 Scenario::func_800638D4(s32 no)
{
    s32 id = D_800CA2E4->unk17C + no * 2;

    return GetNibble(id, 4);
}

s32 Scenario::func_80063910(s32 id) { return GetNibble(id, 4); }

s32 Scenario::func_8006393C(s32 no, s32 a, s32 b)
{
    s32 result = 0;
    s32 id = D_800CA2E4->unk17C + no * 2;

    if (func_80063910(id) < a)
    {
        result = func_800637A8(id) < b;
    }
    return result;
}

void Scenario::func_800639C0(s32 no)
{
    s32 id = D_800CA2E4->unk17C + no * 2;

    s32 old = D_800C5640->func_8001CCD4(id);

    D_800C5640->func_8001CD94(id, old | 4);
    func_8006385C(id, func_80063910(id) + 1);
}

void Scenario::func_80063A48(s32 no, s32 b) { func_80062EF8(no, b, D_800CA2E4->unk17C + no * 2); }

s32 Scenario::func_80063A78(s32 n) { return unk1E1 == n; }

s32 Scenario::func_80063A8C()
{
    s32 kind = -1;

    if (GetPlayer() != NULL)
    {
        ColliderBase* body = GetPlayer()->func_800847B0();

        if (body != NULL)
        {
            kind = body->kind;
        }
    }
    return kind;
}

void Scenario::func_80063AD4(s32 n)
{
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk200 = n;
        GetPlayer()->func_80087794(2);
    }
}

void Scenario::func_80063B0C(s32 time, s32 motion, s32 mode)
{
    if (GetPlayer() != NULL)
    {
        GetPlayer()->lockTime = time;
        GetPlayer()->unk200 = motion;
        GetPlayer()->lockedMode = mode;
        GetPlayer()->func_80087794(40);
    }
}

void Scenario::func_80063B5C(s32 a, s32 b)
{
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk204 = a;
        GetPlayer()->unk206 = b;
        GetPlayer()->func_80087794(0);
    }
}

void Scenario::func_80063BA0()
{
    if (GetPlayer() != NULL)
    {
        GetPlayer()->func_80087794(24);
    }
}

s32 Scenario::func_80063BD0(ColliderBase* collider) { return GetPlayer() != NULL ? GetPlayer()->func_800868F8(collider) : 0; }

s32 Scenario::func_80063C00() { return D_800C5640->func_8001CD34(0x36); }

s32 Scenario::func_80063C2C() { return D_800C5640->func_8001CD34(0x852); }

s32 Scenario::func_80063C58() { return D_800C5640->func_8001CD34(0x18); }

void Scenario::func_80063C84(s32 n) { D_800C5640->func_8001CDEC(0x36, n); }

void Scenario::func_80063CB4(s32 n) { D_800C5640->func_8001CDEC(0x852, n); }

void Scenario::func_80063CE4(s32 n) { D_800C5640->func_8001CDEC(0x18, n); }

s32 Scenario::func_80063D14()
{
    s32 isEnded;

    if (D_800CA39C != NULL)
    {
        isEnded = D_800CA39C->func_8003AE74();
    }
    else
    {
        isEnded = 1;
    }
    return isEnded;
}

void Scenario::func_80063D4C(s32 n)
{
    if (D_800CA39C != NULL)
    {
        D_800CA39C->func_8003AE88();
        D_800CA39C = NULL;
    }
}

void Scenario::func_80063D84(s32 no, s32 n)
{
    if (D_800CA39C != NULL)
    {
        D_800CA39C->func_8003AE10(0);
    }
    D_800CA39C = new MusicTask(no, n, unk04, 0);
    D_800CA39C->func_8003AE58(n);
}

void Scenario::func_80063E08(Voice* voice)
{
    if (voice->no != -1)
    {
        func_8003A098(voice->no);
    }
    voice->no = -1;
}

void Scenario::func_80063E4C(s32 sound, Voice* voice, s32 area, Vec3* const pos, s32 flags)
{
    s16 left;
    s16 right;

    func_8005A364(area, pos, 0x1000, &left, &right, flags & ~1, 0);
    D_800C8000->func_80035F74(sound, voice, left, right);
}

void Scenario::func_80063ECC(s32 sound, s32 area, Vec3* pos, s32 n)
{
    s16 left;
    s16 right;

    func_8005A364(area, pos, 0x1000, &left, &right, 0, n);
    D_800C8000->func_80035E40(sound, left, right);
}

void Scenario::func_80063F30(s32 sound, s32 area, Vec3* pos)
{
    s16 left;
    s16 right;

    func_8005A364(area, pos, 0x1000, &left, &right, 0, 0);
    D_800C8000->func_80035E40(sound, left, right);
}

void Scenario::func_80063F90(s32 sound, s16 volume, s32 area, Vec3* const pos)
{
    s16 left;
    s16 right;

    func_8005A364(area, pos, volume, &left, &right, 1, 0);
    D_800C8000->func_80035E40(sound, left, right);
}

void Scenario::func_80063FF8(s32 sound, Voice* voice) { D_800C8000->func_80035D24(sound, voice); }

void Scenario::func_80064020(s32 sound, s32 volume) { D_800C8000->func_80035E40(sound, volume, volume); }

void Scenario::func_80064050(s32 sound) { D_800C8000->func_80035C20(sound); }

void Scenario::func_80064078(s32 n) { D_800C8000->func_80036E6C(n); }

s32 Scenario::func_800640BC() { return D_800C8000->func_80036E74(); }

void Scenario::func_800640F8(s32 n) { D_800C8000->func_80036E7C(n, 0, 0); }

void Scenario::func_8006413C(s32 n) { D_800C8000->func_800365F0(n); }

void Scenario::func_80064168(s32 no, s32 time, s32 volume) { D_800C8000->func_800362C8(no, time, volume); }

void Scenario::func_8006419C(s32 no, s32 time)
{
    if (no != -1)
    {
        D_800C8000->func_8003631C(no, time);
    }
}

void Scenario::func_800641D0(s32 no, s32 time, s32 volume)
{
    if (no != -1)
    {
        D_800C8000->func_8003636C(no, time, volume);
    }
}

s32 Scenario::func_8006420C(s32 no)
{
    s32 result = 0;

    if (no != -1)
    {
        result = D_800C8000->func_800364F4(no);
    }
    return result;
}

s32 Scenario::func_80064244(s32 no, s32 second)
{
    if (no != -1)
    {
        return D_800C8000->func_80036550(no, second);
    }
}

s32 Scenario::func_80064274(s32 no)
{
    s32 result = 0;

    if (no != -1)
    {
        result = D_800C8000->func_80036598(no);
    }
    return result;
}

s32 Scenario::func_800642AC(s32 no)
{
    s32 result = 0;

    if (no != -1)
    {
        result = D_800C8000->func_800365B0(no);
    }
    return result;
}

void Scenario::func_800642E4(s32 no)
{
    if (no != -1)
    {
        D_800C8000->func_80036E54(no);
    }
}

s32 Scenario::func_80064334() { return D_800C8000->func_80036E5C(); }

void Scenario::func_80064370(s32 no)
{
    if (no != -1)
    {
        D_800C8000->func_80036E64(no, 0);
    }
}

void Scenario::func_800643C0(s32 n) { unk0C = n; }

s32 Scenario::func_800643C8() { return D_800C5640->func_8001CD34(0x16); }

void Scenario::func_800643F4(s32 n) { D_800C5640->func_8001CDEC(0x16, n); }

s32 Scenario::func_80064424() { return D_800C5640->func_8001CD34(0x14); }

void Scenario::func_80064450(s32 n) { D_800C5640->func_8001CDEC(0x14, n); }

s32 Scenario::func_80064480() { return D_800C5640->func_8001CD34(unk08); }

void Scenario::func_800644B4(s32 n) { D_800C5640->func_8001CDEC(unk08, n); }

void Scenario::func_800644E8(s32 n) { unk08 = n; }

void Scenario::func_800644F0(Vec3* pos, s32 area, Vec3* out, s32 newArea)
{
    D_800CB61C->func_80075BD4(pos, area, out, newArea);
}

void Scenario::func_80064524(Matrix* m, s32 area, Matrix* out, s32 newArea)
{
    D_800CB61C->func_800758C4(m, area, out, newArea);
}

void Scenario::func_80064558(Vec3* pos, Vec3* out, s32 area) { func_80075D60(D_800CB61C, pos, out, area); }

void Scenario::func_80064580(MATRIX* m, MATRIX* out, s32 area) { D_800CB61C->func_80075E7C(m, out, area); }

void Scenario::func_800645A8(Vec3* pos, Vec3* out, s32 area) { func_80075FCC(D_800CB61C, pos, out, area); }

void Scenario::func_800645D0(MATRIX* m, MATRIX* out, s32 area) { D_800CB61C->func_80076044(m, out, area); }

s32 Scenario::func_800645F8(s32 area, s32 sector, s32 no) { return ((RoutePlace*)D_800CA2F4[area]->finder->list->points[sector])->links[no].no; }

s32 Scenario::func_80064644(s32 area, s32 sector) { return D_800CA2F4[area]->finder->nodes[sector].unk0A; }

s32 Scenario::func_8006467C(s32 area, s32 sector) { return D_800CA2F4[area]->finder->nodes[sector].kind; }

s32 Scenario::func_800646B4(s32 area, s32 sector) { return ((RoutePlace*)D_800CA2F4[area]->finder->list->points[sector])->count; }

ShortPos* Scenario::func_800646FC(s32 area, s32 sector) { return D_800CA2F4[area]->finder->list->points[sector]; }

inline void Link(RouteNode* node, s32 a, s32 b) { node->kind = a; node->unk0A = b; node->unk08 |= 1; }
void Scenario::func_8006473C(s32 area, s32 sector, s32 toArea, s32 to)
{
Link(&D_800CA2F4[area]->finder->nodes[sector], toArea, to);
Link(&D_800CA2F4[toArea]->finder->nodes[to], area, sector);
}

s32 Scenario::func_800647BC(s32 n) { return n + 0x5E8; }

s32 Scenario::func_800647C4(s32 a, s32 b) { return a + b; }

s32 Scenario::func_800647CC(s32 n) { return D_800CA2E4->unk180 + n; }

s32 Scenario::func_800647E4(s32 n) { return D_800CA2E4->unk17C + n * 2; }

s32 Scenario::func_80064800(s32 n)
{
    s16 count = D_800C5640->func_8001CD34(0x24);

    if (count <= 0x7FFF - n)
    {
        count += n;
    }
    D_800C5640->func_8001CDEC(0x24, count);
    return count;
}

s32 Scenario::func_8006487C(s32 n)
{
    s32 count = D_800C5640->func_8001CD04(0x2C);

    if (0x7FFFFFFF - n >= count)
    {
        count += n;
    }
    D_800C5640->func_8001CDC0(0x2C, count);
    return count;
}

s32 Scenario::func_800648EC(s32 n)
{
    s32 count = D_800C5640->func_8001CD04(0x28);

    if (0x7FFFFFFF - n >= count)
    {
        count += n;
    }
    D_800C5640->func_8001CDC0(0x28, count);
    return count;
}

s32 Scenario::func_8006495C(s32 n)
{
    s32 max = 0xA4CB62;

    s32 count = D_800C5640->func_8001CD04(0x20) + n;

    if (count > max)
    {
        count = 0xA4CB62;
    }
    D_800C5640->func_8001CDC0(0x20, count);
    return count;
}

void Scenario::func_800649CC(s32 n) { D_800C5640->func_8001CDC0(0x20, n); }

s32 Scenario::func_800649F8() { return D_800C5640->func_8001CD04(0x20); }

void Scenario::func_80064A20(s32 n) { D_800C5640->func_8001CDEC(0x1C, n); }

s32 Scenario::func_80064A50() { return D_800C74E4.unk0_4; }

s32 Scenario::func_80064A68(s32 item) { return func_8008C6E4(item); }

void Scenario::func_80064A88() { D_800C5640->func_8001CE18(0x5BC, -1); }

void Scenario::func_80064AB4() { D_800C5640->func_8001CE18(0x89, -1); }

s32 Scenario::func_80064AE0() { return D_800C5640->func_8001CD64(0x89); }

s32 Scenario::func_80064B0C() { return D_800C5640->func_8001CD64(0x88); }

void Scenario::func_80064B38(s32 n) { D_800C5640->func_8001CE18(0x88, n); }

s32 Scenario::func_80064B68() { return D_800C5640->func_8001CD64(0x35); }

void Scenario::func_80064B94(s32 n) { D_800C5640->func_8001CE18(0x35, n); }

void Scenario::func_80064BC4(s32 n)
{
    unk198 = 1;
    unk194 = n;
}

void Scenario::func_80064BD4() { unk194 = unk198 = 0; }

void Scenario::func_80064BE0(ColliderBase* item)
{
    unk168 = 1;
    unk164 = item;
    unk16C = ((BoxCollider*)item)->unk56;
    unk170 = ((BoxCollider*)item)->unk58;
}

void Scenario::func_80064C04()
{
    unk168 = 0;
    unk164 = NULL;
    unk16C = -1;
    unk170 = 0;
}

/* Another mode of the scenario */
void Scenario::func_80064C1C(s32 a, s32 b, s32 c)
{
    D_800CA2E2 = -1;
    D_800CA2E1 = 0;
    D_800CA2DC = a;
    D_800CA2DD = b;
    D_800CA2DE = c;
    D_800CA2DF = -1;
    D_800CA2E0 = 3;
    SetMode(this, 3, 0);
}

void Scenario::func_80064CD0(const s32 a, const s32 b, const s32 c, const s32 d, const s32 e, const s32 f, const s32 g)
{
    D_800CA2DC = a;
    D_800CA2DD = b;
    D_800CA2DE = c;
    D_800CA2E2 = e;
    D_800CA2E1 = g;
    D_800CA2DF = d;
    D_800CA2E0 = f;
    SetMode(this, 3, 0);
}

void Scenario::func_80064D8C(const void* data) { unk1F4 = data; }

s32 Scenario::func_80064D94(s32 door, s32 area, s32 n)
{
    return func_8006281C(&GetPlayer()->collider, door, area, 0, n);
}

s32 Scenario::func_80064DD0(s32 door, s32 area) { return func_8006281C(&GetPlayer()->collider, door, area, 0, 0); }

s32 Scenario::func_80064E08(s32 door, s32 area) { return func_8006281C(&GetPlayer()->collider, door, area, 1, 0); }

void Scenario::func_80064E44()
{
    unk1B8 = unk1D8;
    unk1B4 = unk1D4;
    unk1D8 = -1;
    unk1D4 = -1;
}

s32 Scenario::func_80064E64(s32 a, s32 b) { return func_800626A0(&GetPlayer()->collider, a, b, 0); }

void Scenario::func_80064E98()
{
    unk1A8 = unk1C8;
    unk1A4 = unk1C4;
    unk1C8 = -1;
    unk1C4 = -1;
}

s32 Scenario::func_80064EB8(s32 a, s32 b, s32 c) { return func_80062458(&GetPlayer()->collider, a, b, c); }

s32 Scenario::func_80064EF0(s32 door, s32 area, s32 c) { return func_80062298(&GetPlayer()->collider, door, area, c); }

s32 Scenario::func_80064F28(s32 door, s32 area) { return func_80062298(&GetPlayer()->collider, door, area, 0); }

void Scenario::func_80064F5C()
{
    unk1B0 = unk1D0;
    unk1AC = unk1CC;
    unk1D0 = -1;
    unk1CC = -1;
}

s32 Scenario::func_80064F7C(s32 a, s32 b, s32 c)
{
    s32 result = 0;

    if (func_80062458(&GetPlayer()->collider, a, b, c))
    {
        if (func_80062204())
        {
            unk390 = 0;
            unk1C0 = a;
            unk1BC = b;
            if (a != unk1A0 || b != unk19C)
            {
                result = 1;
            }
            else
            {
                result = 2;
            }
        }
    }
    return result;
}

s32 Scenario::func_8006501C(s32 a, s32 b)
{
    s32 result = 0;

    if (func_80062458(&GetPlayer()->collider, a, b, 0))
    {
        if (func_80062204())
        {
            unk390 = 0;
            unk1C0 = a;
            unk1BC = b;
            if (a != unk1A0 || b != unk19C)
            {
                result = 1;
            }
            else
            {
                result = 2;
            }
        }
    }
    return result;
}

s32 Scenario::func_800650BC(s32 a, s32 b, s32 c)
{
    s32 result = 0;

    if (func_80062298(&GetPlayer()->collider, a, b, c))
    {
        if (func_80062204())
        {
            unk390 = 0;
            unk1C0 = a;
            unk1BC = b;
            if (a != unk1A0 || b != unk19C)
            {
                result = 1;
            }
            else
            {
                result = 2;
            }
        }
    }
    return result;
}

s32 Scenario::func_8006515C(s32 a, s32 b)
{
    s32 result = 0;

    if (func_80062298(&GetPlayer()->collider, a, b, 0))
    {
        if (func_80062204())
        {
            unk390 = 0;
            unk1C0 = a;
            unk1BC = b;
            if (a != unk1A0 || b != unk19C)
            {
                result = 1;
            }
            else
            {
                result = 2;
            }
        }
    }
    return result;
}

void Scenario::func_800651FC()
{
    unk1A0 = unk1C0;
    unk19C = unk1BC;
    unk1C0 = -1;
    unk1BC = -1;
}

void Scenario::func_8006521C()
{
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk248 = 0;
    }
}

void Scenario::func_80065238()
{
    unk19C = -1;
    unk1A0 = -1;
    unk1A4 = -1;
    unk1A8 = -1;
    unk1AC = -1;
    unk1B0 = -1;
    unk1B4 = -1;
    unk1B8 = -1;
    unk1BC = -1;
    unk1C0 = -1;
    unk1C4 = -1;
    unk1C8 = -1;
    unk1CC = -1;
    unk1D0 = -1;
    unk1D4 = -1;
    unk1D8 = -1;
}

s32 Scenario::func_80065280(s32 n)
{
    D_800C8000->func_80035C20(9);
    D_800C5640->func_8001CE18(0x39, 5);
    D_800C5640->func_8001CDEC(0x8A, -0x100);
    func_80064A20(n);
    func_80063160();
    func_80060F14();
    func_8006346C();
    if (GetPlayer() != NULL)
    {
        GetPlayer()->unk248 = 0;
    }
    D_800CA40C->func_8006958C();
    return 1;
}

void Scenario::func_80065334(s32 a, s32 b) { func_80061954(a, -2, b); }

void Scenario::func_80065358(s32 a, s32 b)
{
    unk398 = a;
    unk39C = b;
}

s32 Scenario::func_80065364(s32 n)
{
    s32 no;

    D_800C5640->func_8001CE18(0x39, 3);
    if (n == -1)
    {
        no = func_800643C8();
    }
    else
    {
        no = n;
    }
    D_800C5640->func_8001CDEC(0x8A, no);
    func_80060F14();
    return 1;
}

s32 Scenario::func_800653E8(s32 item, s32 a, s32 b)
{
    s32 result;

    D_800C8000->func_80035C20(0x19);
    if (item < 0x44)
    {
        D_800C5640->func_8001CE18(0x39, 1);
        D_800C5640->func_8001CE18(0x85A, b);
        D_800C5640->func_8001CDEC(0x8A, ((item & 0xFF) << 8) | (a & 0xFF));
        func_80060F14();
        result = D_800C5640->func_8001CD34(0x8A) >> 8 == -1;
    }
    else
    {
        D_800C5640->func_8001CE18(0x39, 4);
        D_800C5640->func_8001CDEC(0x8A, item);
        func_80060F14();
        result = 1;
    }
    return result;
}

void Scenario::func_800654F0()
{
    D_800C5640->func_8001CE18(0x39, 6);
    D_800C5640->func_8001CDEC(0x8A, func_800643C8());
    func_80060F14();
}

void Scenario::func_80065550()
{
    D_800C5640->func_8001CE18(0x39, 0);
    D_800C5640->func_8001CDEC(0x8A, func_800643C8());
    func_80060F14();
}

void Scenario::func_800655B0()
{
    LoadImage(&D_800CA2AC, (u_long*)PSX_WORK(0x8012B000));
    DrawSync(0);
}

void Scenario::func_800655E4()
{
    StoreImage(&D_800CA2AC, (u_long*)PSX_WORK(0x8012B000));
    DrawSync(0);
}

void Scenario::func_80065618()
{
    LoadImage(&D_800CA28C, (u_long*)PSX_WORK(0x80127000));
    LoadImage(&D_800CA294, (u_long*)PSX_WORK(0x80130600));
    LoadImage(&D_800CA29C, (u_long*)PSX_WORK(0x80139C00));
    LoadImage(&D_800CA2A4, (u_long*)PSX_WORK(0x80139E00));
    DrawSync(0);
}

void Scenario::func_80065688()
{
    StoreImage(&D_800CA28C, (u_long*)PSX_WORK(0x80127000));
    StoreImage(&D_800CA294, (u_long*)PSX_WORK(0x80130600));
    StoreImage(&D_800CA29C, (u_long*)PSX_WORK(0x80139C00));
    StoreImage(&D_800CA2A4, (u_long*)PSX_WORK(0x80139E00));
    DrawSync(0);
}

void Scenario::func_800656F8()
{
    LoadImage(&D_800CA284, (u_long*)PSX_WORK(0x80117000));
    DrawSync(0);
}

void Scenario::func_8006572C()
{
    StoreImage(&D_800CA284, (u_long*)PSX_WORK(0x80117000));
    DrawSync(0);
}

void Scenario::func_80065760()
{
    if (unk1A == 1)
    {
        func_8006C354();
        func_8006B750();
    }
}

void Scenario::func_800657A0() { unk1E2 = -1; }

void Scenario::func_800657AC()
{
    if (unk1A == 1)
    {
        func_8006B880();
        if (D_800CB61C != NULL)
        {
            delete D_800CB61C;
            D_800CB61C = NULL;
        }
    }
}

s32 Scenario::func_800657FC()
{
    switch (unk34)
    {
    case 0:
        func_8005FDD4();
        break;
    case 1:
        func_800607A4();
        break;
    case 3:
        func_800629E0();
        break;
    case 4:
        func_80060AB4();
        break;
    }
    func_80069DA4();
    func_8006A6B8();
    return unk30;
}

s32 Scenario::func_800658A8() { return ((s32*)&D_800C8004->fade2)[0x9F] == -1; }

void Scenario::func_800658C8()
{
    if (D_800D84EA > 0)
    {
        D_800D84EA--;
        if (D_800D84EA == 0)
        {
            EndFade(this);
            D_800D84EA = -D_800D84EC;
        }
    }
}

void Scenario::func_80065960()
{
    func_80069D04();
    GetFade2()->func_8004EB64(0xFF, 0, D_800D84EC, 0, GetScreenTable(), 8, 2);
}

void Scenario::func_800659BC()
{
    D_800D84EC = 0;
    D_800D84EA = 0;
    D_800D84EE = 0;
}

void Scenario::func_800659D8()
{
    unk174 = 0;
    unk17A = 0;
    unk176 = 0;
    unk178 = 0;
}

void Scenario::func_800659EC(const char** lines, s32 duration)
{
    new StageCaption(NULL, 0, lines, duration, unk48, 3);
}

void Scenario::func_80065A54(void* text, s8* result)
{
    new MessageTask(1, 0, (const char**)text, &D_800C8004->table, 4, unk48, 3, (u8*)result);
}

void Scenario::func_80065AD4(const char* const* text, s32 wait)
{
    new MessageTask(2, 0, (const char**)text, wait, &D_800C8004->table, 4, unk48, 3, NULL);
}

s32 Scenario::func_80065B58() { return D_800C74CC != D_800C74D0; }

s32 Scenario::func_80065B78() { return D_800C74C8; }

void Scenario::func_80065B88()
{
    D_800C74CC = 0;
    D_800C74D0 = 0;
}

s32 Scenario::func_80065B9C(s32 n)
{
    s32 result = 0;

    if (n == 0)
    {
        result = (s32) new Ending;
    }
    return result;
}

void Scenario::func_80065BCC(s32 kind, s32 area, Vec3* pos, s32 pri, s32 no, s32 unused)
{
    new Effect(GetObjects(), kind, pri, 0x11, area, no, *pos);
}

void Scenario::func_80065C70(s32 a, s32 b, s32 c)
{
    func_8007C2CC(unk48, 0x11, a, func_80064480(), b, c);
}

void Scenario::func_80065CD4(s32 no, s32 b, s32 c)
{
    func_80090F8C(unk48, 0x11, no, D_800C8280[func_80064480()].unk01 == 0 ? func_80064480() : func_8006AD3C(), b, c);
}

void Scenario::func_80065D78(s32 flag) { D_800C5640->func_8001CE18(flag, D_800C5640->func_8001CD64(flag) & ~0x10); }

void Scenario::func_80065DC8(s32 flag) { D_800C5640->func_8001CE18(flag, D_800C5640->func_8001CD64(flag) | 0x10); }

s32 Scenario::func_80065E14(s32 flag)
{
    s32 result;

    if (D_800C5640->func_8001CD64(0x69C) != 1)
    {
        result = !(D_800C5640->func_8001CD64(flag) & 1);
    }
    else
    {
        result = 0;
    }
    return result;
}

void Scenario::func_80065E7C(s32 flag) { D_800C5640->func_8001CE18(flag, D_800C5640->func_8001CD64(flag) & ~1); }

void Scenario::func_80065ECC(s32 flag) { D_800C5640->func_8001CE18(flag, D_800C5640->func_8001CD64(flag) | 1); }

void Scenario::func_80065F18(s32 kind, s32 value, s32 flag)
{
    func_800932FC(unk48, 0xC, kind, func_80064480(), value, flag);
}

s32 Scenario::func_80065F7C(s32 kind, s32 count, s32 sector, const s32 area, s32 flag, const s32 state)
{
    SVec rot;
    Vec3 pos;
    ShortPos* p;

    rot.Set(0, 0, 0);
    p = func_800646FC(area, sector);
    pos.Set(p->x, p->y, p->z);
    return PutPickup(kind, count, &pos, &rot, area, flag, state);
}

s32 Scenario::func_80066038(s32 kind, s32 count, Vec3* pos, const s32 area, s32 flag, const s32 state)
{
    SVec rot;

    rot.Set(0, 0, 0);
    return PutPickup(kind, count, pos, &rot, area, flag, state);
}

s32 Scenario::func_800660DC(s32 kind, s32 count, Vec3* pos, SVec* rot, s32 area, s32 flag, s32 state)
{
    return PutPickup(kind, count, pos, rot, area, flag, state);
}

void Scenario::func_80066174(s32 no) { ScriptEnemy::func_8008C338(no); }

s32 Scenario::func_80066194(s32 no) { return ScriptEnemy::func_8008C350(no); }

void Scenario::func_800661B4(s32 no, const char* const* text) { ScriptEnemy::func_8008C368(no, (ScriptEnemy*)text); }

void Scenario::func_800661D8(s32 file)
{
    if (file != 0)
    {
        s32 old = D_800C5640->func_8001CCD4(file);

        D_800C5640->func_8001CD94(file, old | 4);
    }
}

void Scenario::func_8006622C(s32 no, const char* const* text, s32 kind, s32 file, s32 pos)
{
    EnemyParam param;
    EnemyParam* p = &param;

    p->Clear();
    if (file != 0)
    {
        s32 old = D_800C5640->func_8001CCD4(file);

        old &= ~4;
        D_800C5640->func_8001CD94(file, old & ~8);
    }
    p->unk00 = file;
    p->unk06[1] = func_80064480();
    p->stat.unk00[0] = kind;
    p->unk06[0] = func_80064A50();
    p->unk0A = IsLoaded(this);
    p->no = no;
    func_8008A9A0(p, unk48, 0xE, (Vec3*)pos);
    func_800661B4(no, text);
}

void Scenario::func_8006635C(s32 isShown)
{
    s32 isOutside = 0;

    if (D_800C8280[func_80064480()].unk01 == 1)
    {
        isOutside = func_80064480() != 33;
    }
    if (isOutside && D_800D84E8 != 0 && unk2A8 != NULL)
    {
        if (isShown == 1)
        {
            unk2A8->unk58->flags |= 8;
        }
        else
        {
            unk2A8->unk58->flags &= ~8;
        }
    }
}

void Scenario::func_80066434(s32 a, s32 b)
{
    if (unk2A8 != NULL)
    {
        if (a == 0)
        {
            func_800DBD10(unk2A8);
        }
        else
        {
            func_800DBC9C(unk2A8);
        }
    }
}

void Scenario::func_8006647C(s32 kind)
{
    unk2A8 = (OutsideView*)new Outside(unk48, kind);
    D_800D84E8 = (unk2A8->unk58->flags >> 3) & 1;
}

inline s32 GetWalls() { return (s32)D_800CA2EC->unk18; }
void Scenario::func_800664DC(s32 shape) { new StageWalls(shape, GetWalls(), unk48, 4); }

void Scenario::func_80066534(s32 isReset)
{
    D_800CA2EC->func_8007F488();
    if (isReset == 1)
    {
        unk15C = NULL;
        unk158 = -1;
    }
}

void Scenario::func_80066580()
{
    SceneFiles* files = &D_800CA2E8;

    while (!files->data->func_8007F414())
    {
        VSync(0);
    }
    files->data->func_8007F174();
    D_800CC5FC->func_8007A30C(files->data->cameraData, files->data->cameraBuffer, unk76);
    D_800CC5FC->func_8007AF8C(2);
    files->data->func_8007F55C();
    unk75 = unk76;
    func_8005AA1C(2, 0);
}

void Scenario::func_80066634(s32 area, s32 sector)
{
    s32 picture = D_800CA2F4[area]->floors[sector]->unk59;
    s32 file = D_800CA2F4[area]->floors[sector]->unk5F;

    unk77 = picture;
    D_800CA2EC->func_8007F60C(file);
}

void Scenario::func_80066694()
{
    s32 i = 0;

    while (1)
    {
        if (i >= 2)
        {
            break;
        }
        if (unk284[i] != NULL)
        {
            free3(unk284[i]);
        }
        unk264[i] = -1;
        unk284[i] = NULL;
        i++;
    }
}

void Scenario::func_80066704()
{
    D_800D84E0 = D_800D84E4 = -1;
    for (s32 i = 0; i < 2; i++)
    {
        unk264[i] = -1;
    }
    unk284[0] = malloc3(0x972C);
    unk284[1] = malloc3(0x86C4);
}

s32 Scenario::func_8006676C(s32 a, s32 b, s32 c, s32 d)
{
    s32 start = unk1DC - 3;

    if (a != -1)
    {
        while (d == -1)
        {
            d = c;
            c = b;
            b = a;
            a = -1;
        }
    }
    if ((unk1DD[start & 3] == a || a == -1) && (unk1DD[(start + 1) & 3] == b || b == -1) &&
        (unk1DD[(start + 2) & 3] == c || c == -1) && (unk1DD[(start + 3) & 3] == d || d == -1))
    {
        return 1;
    }
    return 0;
}

s32 Scenario::func_80066840() { return GetPlayer()->unk260; }

void Scenario::func_80066854()
{
    s32 old = D_800C5640->func_8001CCD4(0x5E4);

    D_800C5640->func_8001CD94(0x5E4, old | 4);
    if (GetPlayer() != NULL)
    {
        delete GetPlayer();
        unk260 = NULL;
    }
}

void Scenario::func_800668D4(s32 n) { D_800CC5FC->darkParts = n; }

void Scenario::func_800668E4(s32 no, s32 n) { D_800CC5FC->unk108[no] = n; }

void Scenario::func_800668FC(s32 r, s32 g, s32 b)
{
    Panorama* panorama = D_800CC5FC->panorama;

    if (panorama != NULL)
    {
        panorama->r = r;
        panorama->g = g;
        panorama->b = b;
    }
}

s32 Scenario::func_8006692C() { return D_800CC5FC->func_8007AE8C(); }

void Scenario::func_80066954(s32 isSlow) { D_800CC5FC->func_8007AE98(isSlow); }

void Scenario::func_8006697C(s32 kind, s16 time, s16 level, s16 step)
{
    D_800CC5FC->func_8007AED4(kind, time, level, step);
}

void Scenario::func_800669B8(s32 n) { unk3BA = n; }

void Scenario::func_800669C0(s32 area, s32 sector, s32 unused, s16 time, s32 n)
{
    ShortPos* p = func_800646FC(area, sector);
ShortPos* q = p;
    s32 x;
    s32 y;
    s32 z;

    if (area != unk7A)
    {
        Vec3 place;
        Vec3 from;

        from.Set(p->x, p->y, p->z);
        func_800644F0(&from, area, &place, unk7A);
        x = place.x;
        y = place.y;
        z = place.z;
    }
    else
    {
        x = q->x;
        y = q->y;
        z = q->z;
    }
    if (D_800CC5FC != NULL)
    {
        unk3A8.x = x;
        unk3A8.y = y;
        unk3A8.z = z;
        unk3B8 = time;
        unk3B4 = n;
        unk3BA = D_800C9FA0;
    }
}

void Scenario::func_80066A9C(s32 x, s32 y, s32 z, s32 unused, s16 time, s32 n)
{
    if (D_800CC5FC != NULL)
    {
        unk3A8.x = x;
        unk3A8.y = y;
        unk3A8.z = z;
        unk3B8 = time;
        unk3B4 = n;
        unk3BA = D_800C9FA0;
    }
}

void Scenario::func_80066ADC(s32 time, s32 n)
{
    unk3B8 = time;
    unk3B4 = n;
}

s32 Scenario::func_80066AE8(s32 n)
{
    SetCameraMode(D_800CA3B8, n);
    return D_800CA3B8;
}

void Scenario::func_80066BD0(s32 newMode, s32 n)
{
    ChangeCameraMode(newMode, n);
}

void Scenario::func_80066CC4(s32 newMode, s32 n)
{
    SetCameraMode(newMode, n);
}

void Scenario::func_80066DA0(const s16* path, s32 length, s32 wait, s32 endWait, s32 angle, s32 unused)
{
    Vec3 pos;

    pos.Set(0, 0, 0);
    StartPath(path, length, wait, endWait, angle, &pos);
}

void Scenario::func_80066E94(const s16* path, s32 length, s32 wait, s32 endWait, s32 angle, Vec3* pos, s32 unused)
{
    StartPath(path, length, wait, endWait, angle, pos);
}

void Scenario::func_80066F7C(s32 no, s32 area)
{
    EdgeCollider** floors = D_800CA2F4[area]->floors;
    s32 count = D_800CA2F4[area]->floorCount->count;

    for (s32 i = 0; i < count; i++)
    {
        if (floors[i]->unk59 == no)
        {
            floors[i]->Disable();
            break;
        }
    }
}

void Scenario::func_80066FFC(const void* data, s32 a, s32 b, const s32 c, const s32 d)
{
    const CameraPlace* place = (const CameraPlace*)data;
    s32 area = place->area;
    s32 picture = place->unk00;
    s32 unk08 = place->unk08;
    s32 file = place->file;
    s32 no = place->no;
    no <<= 2;
    EdgeCollider** floor = (EdgeCollider**)(no + (s32)D_800CA2F4[area]->floors);

    (*floor)->unk59 = picture;
    (*floor)->unk5A = unk08;
    (*floor)->unk5F = file;
    (*floor)->SetOwner(area);
    SetFirst(*floor, a, c);
    SetSecond(*floor, b, d);
    (*floor)->Enable();
    spots[0].sector = a;
    spots[0].zoom = b;
    spots[1].sector = c;
    spots[1].zoom = d;
}

void Scenario::func_800670AC()
{
    if (D_800CC5FC != NULL)
    {
        D_800CC5FC = NULL;
    }
}

void Scenario::func_800670CC(s32 mode)
{
    D_800CC5FC = new PlayCamera(unk48, 10, 0x100);
    if (D_800CC5FC != NULL)
    {
        func_80066CC4(mode, -1);
        func_8005AA1C(0, 0);
    }
}

void Scenario::func_80067140(s32 area, s32 door, s32 c, s32 d)
{
    unk24 = area;
    func_80063CE4(c);
    func_80063CB4(door);
    func_80063C84(d);
    unk42 = 1;
}

void Scenario::func_800671A4()
{
    s32 i = 0;

    while (1)
    {
        if (i >= 32)
        {
            break;
        }
        if (D_800CA2F4[i] != NULL)
        {
            delete (Area*)D_800CA2F4[i];
            D_800CA2F4[i] = NULL;
        }
        i++;
    }
}

s32 Scenario::func_80067208(s32 model, s32 area)
{
    if (area >= 32)
    {
        return 0;
    }

    AreaFile* file = NULL;

    if (model != -1)
    {
        HitModelRef ref;

        LoadRef(&ref, D_800CA5B4, model);
        file = (AreaFile*)ref.info->data;
    }
    D_800CA2F4[area] = (AreaInfo*) new Area(area, file);
    return 1;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/scenario", func_80067208__8Scenarioii);
}

s32 Scenario::func_800672E8(s32 no, s32 b, s32 flag)
{
    new AmbientSound(GetObjects(), 0x11, func_80064480(), no, b, flag);
    return 1;
}

void Scenario::func_80067370(s32 n, Vec3* pos, SVec* rot)
{
    unk192 = n;
    unk184.Set(pos);
    unk190 = rot->vy;
}

void Scenario::func_800673A4()
{
    if (unk48 != NULL)
    {
        ((WaitPage*)unk48)->Close(2);
        unk48 = NULL;
        unk260 = NULL;
    }
}

void Scenario::func_800673E8(s32 n)
{
    SetMode(this, 4, n);
}

s32 Scenario::func_80067460() { return unk34; }

s8 Scenario::func_8006746C() { return D_800C5640->func_8001CD64(0x872); }

void Scenario::func_80067498(s32 n) { D_800C5640->func_8001CE18(0x872, n); }

s16 Scenario::func_800674C8(s16 n)
{
    s16 energy = D_800C5640->func_8001CD34(0x32) + n;

    if (energy < 0)
    {
        energy = 0;
    }
    else if (energy > 0x1000)
    {
        energy = 0x1000;
    }
    D_800C5640->func_8001CDEC(0x32, energy);
    return energy;
}

s16 Scenario::func_80067544() { return D_800C5640->func_8001CD34(0x32); }

void Scenario::func_80067570(s32 n) { D_800C5640->func_8001CDEC(0x32, n); }

s32 Scenario::func_800675A0()
{
    s32 count = D_800C5640->func_8001CD64(0x6A1);

    return ((s8*)D_800C5640->func_8001CE44(0x5C0))[count - 1];
}

void Scenario::func_800675E8(s32 n)
{
    s32 count = D_800C5640->func_8001CD64(0x6A1);

    ((s8*)D_800C5640->func_8001CE44(0x5C0))[count] = n;
    count++;
    D_800C5640->func_8001CE18(0x6A1, count);
}

void Scenario::func_8006765C() { func_8008C848(-1, -1, -1, -1); }

void Scenario::func_80067688(s32 a, s32 b, s32 c, s32 d) { func_8008C848(a, b, c, d); }

void Scenario::func_800676B8()
{
    func_8006B57C();
    unk1A = 0;
    D_800CA2E8.Free();
}

s32 Scenario::func_8006771C(s32 area, s32 pri, MATRIX* m, Resource* model)
{
    s16 radius = func_80067C98(model)->radius;
    SVec center;

    SVec* from = (SVec*)func_80067C98(model)->center; center.vz = from->vz; *(s32*)&center.vx = *(s32*)&from->vx;
    return func_80059BC0(area, pri, m, radius, (s32)&center, 0);
}

s32 Scenario::func_800677C0(s32 area, s32 pri, MATRIX* m, s32 radius, s32 center)
{
    return func_80059BC0(area, pri, m, (s16)radius, center, 0);
}

s32 Scenario::func_800677F0(s32 area, s32 pri, MATRIX* m, Resource* model, s32 flag)
{
    s16 radius = func_80067C98(model)->radius;
    SVec center;

    center.Copy((SVec*)func_80067C98(model)->center);
    return func_80059BC0(area, pri, m, radius, (s32)&center, flag);
}

s32 Scenario::func_800678A0(s32 area, s32 pri, Vec3* pos, const s16 radius, s32 center, const s32 flag)
{
    Matrix m;

    m.Identity();
    *(Vec3*)m.t = *pos;
    return func_80059BC0(area, pri, &m, radius, center, flag);
}

s16 Scenario::func_80067920(s32 area, MATRIX* m) { return IsAway(area, (Vec3*)m->t); }

s32 Scenario::func_80067A00(s32 area, Vec3* pos) { return IsAway(area, pos); }

s32 Scenario::func_80067AD4(s32 unused, s32 no)
{
    Panorama* panorama = D_800CC5FC->panorama;
    s32 result = 0;

    if (panorama != NULL && panorama->loaded && no < panorama->data->partCount)
    {
        PanoramaPart* part = panorama->func_80089C70(no);

        if (part != NULL)
        {
            result = part->depth;
            result |= 0x80000000;
        }
    }
    return result;
}

s32 Scenario::func_80067B58() { return D_800C8280[func_80064480()].unk01; }

void func_80067B8C(void)
{
    if (D_800CA398 != NULL)
    {
        free3(D_800CA398);
    }
    D_800CA398 = NULL;
}

extern "C"
{

s32 func_80067C2C(Scenario* scenario) { return scenario->unk10; }

void func_80067C38(Scenario* scenario, s16 n) { scenario->unk10 = n; }

Bone* func_80067C40(BoneList* list, s32 no) { return &list->bones[no]; }

/* Vertex of the GTE */
void func_80067C88(u32 xy, u32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

ModelData* func_80067C98(Resource* model) { return model->info; }

/* Move the matrix of the GTE */
void func_80067CA4(const Vec3* v)
{
    gte_ldlvl(v);
    gte_rtirtr();
    gte_SetGteTrans();
}

void func_80067CDC(RefPtr<RefObj>* ref) { ref->Clear(); }

/* Messages of the debug version */
s32 func_80067D50(s32 isStopping, const char* text, ...) {}

s32 func_80067D64(s32 mask, const char* text, ...) {}

s32 func_80067D78(s32 mask, s32 color, const char* text, ...) {}

} // extern "C"

/* Sounds of the enemies for the kinds of areas and for the voices */
extern const s16 D_80015FB4[2][8] = {
    154, 154, 154, 154, 154, 154, 154, 154,
    155, 155, 155, 155, 155, 155, 155, 155,
};
extern const s16 D_80015FD4[10][8] = {
    570, 571, 572, 154, 570, 571, 572, 154,
    573, 574, 575, 154, 573, 574, 575, 154,
    576, 577, 578, 154, 576, 577, 578, 154,
    579, 580, 581, 154, 579, 580, 581, 154,
    582, 583, 584, 154, 582, 583, 584, 154,
    585, 586, 587, 154, 585, 586, 587, 154,
    588, 589, 590, 154, 588, 589, 590, 154,
    591, 592, 593, 154, 591, 592, 593, 154,
    594, 595, 596, 154, 594, 595, 596, 154,
    597, 598, 599, 154, 597, 598, 599, 154,
};

/* Volume of a sound in the areas around */
extern const s16 D_80016074[8] = {
    4000, 3000, 2000, 1600, 4096, 4096, 1024, 1616,
};
extern const s16 D_80016084[6] = {
    0, 512, -768, 0, -640, -64,
};
