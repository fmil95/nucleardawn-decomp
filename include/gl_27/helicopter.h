#ifndef GL_27_HELICOPTER_H
#define GL_27_HELICOPTER_H

#include "main/light.h"
#include "main/enemy.h"

inline void* operator new(size_t size) { return malloc3(size); }

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

class FlyMotion;

struct EnemyState
{
    EnemyWork* work;
    s32 unk04;
    s32 energy;
};

struct FlyVec : public SVECTOR
{
    void Set(s32 x, s32 y, s32 z)
    {
        vx = x;
        vy = y;
        vz = z;
    }
    void Copy(const FlyVec* v)
    {
        vz = v->vz;
        *(s32*)&vx = *(const s32*)&v->vx;
    }
    void Add(const FlyVec* v)
    {
        vx += v->vx;
        vy += v->vy;
        vz += v->vz;
    }
    void Sub(const FlyVec* a, const FlyVec* b)
    {
        vx = a->vx - b->vx;
        vy = a->vy - b->vy;
        vz = a->vz - b->vz;
    }
    void SetTrans(const MATRIX* m)
    {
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

inline void BoxCollider::SetPos(const FlyVec* v)
{
    pos.x = v->GetX();
    pos.y = v->GetY();
    pos.z = v->GetZ();
}

class Helicopter : public Task
{
public:
    enum { MODELS = 3, OBJECTS = 6 };

    Ref<Model> models[MODELS]; /* body, rotors */
    DrawObj objects[OBJECTS];
    FlyVec pos;
    FlyVec rot;
    Voice voice;
    s32 no;
    BoxCollider collider;
    FlyMotion* motion;
    u16 maxEnergy;
    u16 energy;
    u16 time;

    Helicopter(Task* parent, s32 id, EnemyParam* param, EnemyState* state);
    virtual s32 Update();
    virtual ~Helicopter();

    FlyMotion* NewPatrol();
    void Move();
    void CreateModels(Model* parent);
};

/* What the helicopter does; the next one follows when it is over */
class FlyMotion
{
public:
    FlyMotion* next;
    FlyVec move; /* in this frame */
    FlyVec turn;

    FlyMotion(FlyMotion* newNext)
    {
        next = newNext;
        move.Set(0, 0, 0);
        turn.Set(0, 0, 0);
    }
    virtual ~FlyMotion();
    virtual FlyMotion* Step(Helicopter* heli) = 0; /* NULL: over */

    FlyMotion* TakeNext()
    {
        FlyMotion* n = next;

        next = NULL;
        return n;
    }
};

/* Flies around within a box and looks for the player */
class Patrol : public FlyMotion
{
public:
    FlyVec min;
    FlyVec max;
    FlyVec dir;
    u16 speed;
    s16 gunWait;
    s16 evadeWait;
    s16 time;
    s16 lostTime; /* while the player is on the other side */

    Patrol(FlyMotion* next, FlyVec* newMin, FlyVec* newMax, s32 newTime);
    virtual FlyMotion* Step(Helicopter* heli);
};

/* Flies aside when the player aims at it */
class Evade : public FlyMotion
{
public:
    FlyVec dir;
    u16 maxSpeed;
    u16 speed;
    u16 time;

    Evade(FlyMotion* next, s16 newSpeed, s16 newTime);
    virtual FlyMotion* Step(Helicopter* heli);
};

/* Flies to a place */
class MoveTo : public FlyMotion
{
public:
    FlyVec pos;
    FlyVec rot;
    FlyVec posWay; /* back to the start */
    FlyVec rotWay;
    s16 time;
    s16 left;

    MoveTo(FlyMotion* next, s16 newTime);
    MoveTo(FlyMotion* next, FlyVec* newPos, FlyVec* newRot, s32 newTime);
    virtual FlyMotion* Step(Helicopter* heli);
};

/* Fires the machine gun at the player */
class Gun : public FlyMotion
{
public:
    Voice voice;
    Ref<GlowNode> glow;
    Vec3 muzzles[2];
    s16 time;

    Gun(FlyMotion* next, s16 newTime);
    virtual FlyMotion* Step(Helicopter* heli);
};

/* Was hit */
class Hit : public MoveTo
{
public:
    FlyVec startPos;
    FlyVec startRot;

    Hit(FlyMotion* next, s16 time);
    virtual FlyMotion* Step(Helicopter* heli);
};

class Crash : public MoveTo
{
public:
    Crash(FlyMotion* next, s16 time);
    virtual FlyMotion* Step(Helicopter* heli);
};

/* Fires the missiles at the end */
class Attack : public FlyMotion
{
public:
    s32 time;

    Attack(FlyMotion* next);
    virtual FlyMotion* Step(Helicopter* heli);
};

class Missile : public Task
{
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
