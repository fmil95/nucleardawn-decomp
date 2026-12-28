#ifndef GL_22_H
#define GL_22_H

#include "game.h"
#include "node_list.h"
#include "stage.h"

struct MissileStart {
    s32 x, y, z;
    s16 delay;
    s16 unk0E;
};

/* Not a RefObj; func_800C31CC is its destructor */
class Effect {
public:
    u8 unk00[0x9C];

    Effect(s32, s32);
    ~Effect();
    void* operator new(size_t size) { return malloc3(size); }
    void func_800C3100(s32, MATRIX matrix, s32);
};

/* Task that launches and steers a missile-like model */
class Missile : public Task {
public:
    Ref<Model> model;
    DrawObj obj;
    SpawnParam param;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 speed;
    s32 state;
    s32 count;
    s32 delay;
    s32 done;
    Vec3 smokePos;
    Vec3 pos;
    Vec3 unk90;
    SVec rot;
    SVec rotOffset;
    MATRIX unkAC;
    Effect* light;

    Missile(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~Missile();
    s32 IsStarted();
};

/* Work of the two particle callbacks below */
struct ParticleWork {
    u8 unk00[0x47];
    u8 step;
    u8 unk48[0xA];
    s16 scale;
    u8 unk54[0x15];
    s8 unk69;
    u8 unk6A[0xA];
    s32 unk74;
    s32 unk78;
    s32 unk7C;
};

struct FlashWork {
    u8 unk00[0x2C];
    s32 unk2C;
    s8 unk30;
    s32 unk34;
    Vec3 size;
};

/* Smoke puff task */
class Smoke : public Task {
public:
    u8 unk1C[0x58];

    Smoke(Task* parent, s32 kind, s32, u16 id, s32, s32, Vec3 pos);
};

struct SoundTable {
    void func_80040210(s32 id); /* play */
};


extern MissileStart D_800E2D98[];
extern EnemyInfo D_800E2D64[];
extern SoundTable* D_800C8978;
extern s8 D_800CA388;
extern Vec3 D_800CA38C;

extern s32 D_800E2DF8;
extern s32 D_800E2DFC;

extern "C" {
void func_800DEC24(void);
void func_800DF910(void);
void func_800DFBF4(void);
s32 func_800E1928(void);
inline void func_800E2C60(void);
s32 func_800E1804(EnemyParam* param);
Missile* func_800E2B54(s32 unused, s16 a1, s16 a2, s16 type, s32 flag, Task* parent, s32 id);
void func_800E1914(s32 level, const char* format, ...);
void func_800E21BC(ParticleWork* work);
s32 func_800E223C(FlashWork* work);
void func_8009B7F4(s32, s32, s32, Vec3*, s32, s32, s32);
}

#endif /* GL_22_H */
