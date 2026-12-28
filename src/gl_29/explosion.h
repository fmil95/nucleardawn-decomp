#ifndef GL_29_EXPLOSION_H
#define GL_29_EXPLOSION_H

#include "game.h"

/* Effects of the main executable */
class Fireball : public Task {
public:
    u8 unk1C[0xB4];

    Fireball(Task* parent, s32 id, s32, Vec3* pos, s32, s32 kind, s32 area);
    void* operator new(size_t size) { return malloc3(size); }
};

class Fragment : public Task {
public:
    u8 unk1C[0x90];

    Fragment(Task* parent, s32 id, s32, MATRIX* m, s32 kind, s32 area);
    void* operator new(size_t size) { return malloc3(size); }
};

class SmokeColumn : public Task {
public:
    u8 unk1C[0x7D4];

    SmokeColumn(Task* parent, s32 id, s32 area, Vec3* pos, s32, s32);
    void* operator new(size_t size) { return malloc3(size); }
};

class Smoke : public Task {
public:
    u8 unk1C[0x58];

    Smoke(Task* parent, s32 kind, s32, u16 id, s32 area, s32, Vec3 pos);
};

/* Object that explodes */
class Explosive {
public:
    u8 unk00[0x28];
    s32 unk28;
    s32 id;
    s32 area;
    Task* parent;
    Vec3 pos;

    s32 Explode();
    s32 Burn();
    s32 Flash();
    s32 Smoke();
};

#endif /* GL_29_EXPLOSION_H */
