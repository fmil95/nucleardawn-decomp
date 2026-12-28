#ifndef GL_27_HELICOPTER_H
#define GL_27_HELICOPTER_H

#include "enemy.h"

inline void* operator new(size_t size) { return malloc3(size); }

inline void operator delete(void* ptr) {
    if (ptr != NULL) {
        free3(ptr);
    }
}

class Motion;

struct EnemyState {
    EnemyWork* work;
    s32 unk04;
    s32 energy;
};

struct FlyVec : public SVECTOR {
    void Set(s32 x, s32 y, s32 z) {
        vx = x;
        vy = y;
        vz = z;
    }
    void Copy(const FlyVec* v) {
        vz = v->vz;
        *(s32*)&vx = *(const s32*)&v->vx;
    }
    void Add(const FlyVec* v) {
        vx += v->vx;
        vy += v->vy;
        vz += v->vz;
    }
    void Sub(const FlyVec* a, const FlyVec* b) {
        vx = a->vx - b->vx;
        vy = a->vy - b->vy;
        vz = a->vz - b->vz;
    }
    void SetTrans(const MATRIX* m) {
        vx = m->t[0];
        vy = m->t[1];
        vz = m->t[2];
    }
    s16 GetX() const { return vx; }
    s16 GetY() const { return vy; }
    s16 GetZ() const { return vz; }
    s32 X() const { return vx; }
    s32 Y() const { return vy; }
    s32 Z() const { return vz; }
};

class BoxCollider : public ColliderBase {
public:
    s16 angle;
    u8 unk56[6];

    void SetBox(s32 area, s32 newTop, s32 newBottom) {
        top = newTop;
        bottom = newBottom;
        unk2C = 0;
        SetOwner(area);
    }
    void SetPos(const FlyVec* v) {
        pos.x = v->GetX();
        pos.y = v->GetY();
        pos.z = v->GetZ();
    }
    void SetTurn(s16 n) { angle = n; }
    BoxCollider();
    virtual ~BoxCollider();
};

class Helicopter : public Task {
public:
    enum { MODELS = 3, OBJECTS = 6 };

    Ref<Model> models[MODELS]; /* body, rotors */
    DrawObj objects[OBJECTS];
    FlyVec pos;
    FlyVec rot;
    Voice voice;
    s32 no;
    BoxCollider collider;
    Motion* motion;
    u16 maxEnergy;
    u16 energy;
    u16 time;

    Helicopter(Task* parent, s32 id, EnemyParam* param, EnemyState* state);
    virtual s32 Update();
    virtual ~Helicopter();

    Motion* NewPatrol();
    void Move();
    void CreateModels(Model* parent);
};

/* What the helicopter does; the next one follows when it is over */
class Motion {
public:
    Motion* next;
    FlyVec move; /* in this frame */
    FlyVec turn;

    Motion(Motion* newNext) {
        next = newNext;
        move.Set(0, 0, 0);
        turn.Set(0, 0, 0);
    }
    virtual ~Motion();
    virtual Motion* Step(Helicopter* heli) = 0; /* NULL: over */

    Motion* TakeNext() {
        Motion* n = next;

        next = NULL;
        return n;
    }
};

/* Flies around within a box and looks for the player */
class Patrol : public Motion {
public:
    FlyVec min;
    FlyVec max;
    FlyVec dir;
    u16 speed;
    s16 gunWait;
    s16 evadeWait;
    s16 time;
    s16 lostTime; /* while the player is on the other side */

    Patrol(Motion* next, FlyVec* newMin, FlyVec* newMax, s32 newTime);
    virtual Motion* Step(Helicopter* heli);
};

/* Flies aside when the player aims at it */
class Evade : public Motion {
public:
    FlyVec dir;
    u16 maxSpeed;
    u16 speed;
    u16 time;

    Evade(Motion* next, s16 newSpeed, s16 newTime);
    virtual Motion* Step(Helicopter* heli);
};

/* Flies to a place */
class MoveTo : public Motion {
public:
    FlyVec pos;
    FlyVec rot;
    FlyVec posWay; /* back to the start */
    FlyVec rotWay;
    s16 time;
    s16 left;

    MoveTo(Motion* next, s16 newTime);
    MoveTo(Motion* next, FlyVec* newPos, FlyVec* newRot, s32 newTime);
    virtual Motion* Step(Helicopter* heli);
};

/* Light in front of the gun */
class GlowNode : public RefObj {
public:
    Ref<Model> model;
    s32 flags; /* 1: visible */
    Link link;
    FlyVec scale;
    s32 texture;

    GlowNode(); /* func_8004FB5C */
    virtual ~GlowNode();
};

/* Fires the machine gun at the player */
class Gun : public Motion {
public:
    Voice voice;
    Ref<GlowNode> glow;
    Vec3 muzzles[2];
    s16 time;

    Gun(Motion* next, s16 newTime);
    virtual Motion* Step(Helicopter* heli);
};

/* Was hit */
class Hit : public MoveTo {
public:
    FlyVec startPos;
    FlyVec startRot;

    Hit(Motion* next, s16 time);
    virtual Motion* Step(Helicopter* heli);
};

class Crash : public MoveTo {
public:
    Crash(Motion* next, s16 time);
    virtual Motion* Step(Helicopter* heli);
};

/* Fires the missiles at the end */
class Attack : public Motion {
public:
    s32 time;

    Attack(Motion* next);
    virtual Motion* Step(Helicopter* heli);
};

/* What a model hangs on */
struct ModelParent {
    u8 unk00[0x10];
    Model* model;
};

class Missile : public Task {
public:
    Voice voice;
    Ref<Model> model;
    DrawObj object;
    FlyVec goal;
    FlyVec way; /* back to the start */
    u16 time;
    u16 left;

    Missile(Task* parent, s32 id, Model* base, s32 x, s32 y, s32 z, s32 goalX, s32 goalY, s32 goalZ, s32 newTime);
    virtual s32 Update();
};

#endif /* GL_27_HELICOPTER_H */
