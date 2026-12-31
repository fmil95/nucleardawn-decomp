#ifndef MAIN_SKELETON_H
#define MAIN_SKELETON_H

/* Models made of parts, and the motions that move them */

#include "game.h"

/* Part of a file with models: where each part is */
struct BoneInfo
{
    s16 file;
    u8 no;     /* 0: nothing to draw */
    u8 parent; /* 0: none */
    s16 x, y, z;
    u16 rx, ry, rz;
};

struct BoneFile
{
    u16 count;
    u16 unk02;
    BoneInfo bones[1];
};

/* One part of a skeleton */
class Bone : public DrawObj
{
public:
    s32 id;       /* file and number of the model, -1: none */
    u16 state;    /* 1: no parent, 2: the matrix is set from outside, 0x80: nothing to draw */
    s16 pri;
    s16 priOffset; /* from the parent */
    Ref<Model> model;
    Vec3 pos;
    SVec rot;
    Bone* parent;

    Bone()
    {
        id = -1;
        pri = 0;
        state = 0;
        priOffset = 0;
        model.Create();
        model->local.Identity();
        pos.x = pos.y = pos.z = 0;
        rot.vx = rot.vy = rot.vz = 0;
        parent = NULL;
    }
};

struct BoneList
{
    BoneFile* file;
    s32 count;
    Bone* bones;

    BoneList();
    ~BoneList();
    void func_800522E4(s32 n);           /* create the parts */
    void func_80052420(s32* data);       /* load */
    void func_800526E4(MATRIX* base);    /* set the matrices */
    void func_80052934(s32 file);        /* models of another file */
    void func_80052A14(Model* parent);
    void func_80052A8C(s32 pri, s32 isShown);
    void func_80052B18();                /* set the priorities */
    s32 func_80052B80(s32 id);           /* load from the index, 1: error */
    void SetModel(s32 no, s32 id)
    {
        Get(no)->id = id;
        if (!(Get(no)->state & 0x80))
        {
            Get(no)->resource.Load(id);
        }
    }
    Bone* Get(s32 no);
    Bone* At(s32 no) { return &bones[no]; }
    s32 GetCount() { return count; }
    void func_80057138(s32 no); /* the part has a parent */
    void Attach(BoneList* other, s32 no)
    {
        Get(0)->parent = other->Get(no);
        func_80057138(0);
    }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
};

/* Steps of one part in a motion. The steps of the rotation follow the ones of the position */
struct MotionKey
{
    u8 time;
    s8 x, y, z;
};

struct MotionTrack
{
    u16 posCount;
    u16 rotCount;
    s16 x, y, z;
    u16 rx, ry, rz;
    MotionKey keys[1];
};

struct Motion
{
    u16 length;
    u16 unk02;
    u32 tracks[1]; /* offsets in the file */
};

struct MotionFile
{
    s32 unk00;
    u32 motions[1]; /* offsets, the first one is the length of the table */
};

struct StepVec
{
    s16 x, y, z;
};

struct AngleVec
{
    u16 x, y, z;

    void operator+=(const StepVec& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
    }
};

/* Motion of one part */
class BoneMotion
{
public:
    MotionTrack* track;
    u16 posKey;
    u16 posTime;  /* 0: finished */
    u16 posFrame;
    Vec3 posStep;
    Vec3 pos;
    u16 rotKey;
    u16 rotTime;
    u16 rotFrame;
    StepVec rotStep;
    u16 unk30;
    AngleVec rot;
    u8 unk38[4];
    Bone* bone;

    BoneMotion()
    {
        posFrame = 0;
        posTime = 0;
        rotFrame = 0;
        rotTime = 0;
        bone = NULL;
    }
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr) { free3(ptr); }
    void func_800515A8(s32 isLoop);                       /* one frame */
    void func_80051A78(MotionTrack* newTrack, s32 blend); /* start, in this many frames */
};

class Skeleton
{
public:
    BoneMotion* motions;
    s32 no;     /* of the motion */
    s32 frame;
    s32 length;
    s32 isLoop;
    u32 data;   /* MotionFile */
    u32* table;
    BoneList list;

    Skeleton();
    ~Skeleton();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    s32 func_80051E88(s32 n);              /* length of a motion */
    void func_80051EC4();                  /* one frame */
    void func_80051F48(s32 n, s32 blend);  /* start a motion */
    void func_80052010(s32* file);         /* use a file with motions */
    s32 func_800520D4(s32 motionId, s32 modelId); /* load, 1: error */

    s32 GetFrame() { return frame; }
    s32 GetLength() { return length; }
    s32 IsLastFrame() { return frame + 1 >= length; }
    Bone* GetBone(s32 no) { return list.Get(no); }
    MATRIX GetMatrix(s32 no) { return GetBone(no)->model->local; }
};

/* Defined behind GetBone, which therefore calls it */
inline Bone* BoneList::Get(s32 no) { return &bones[no]; }
inline void BoneList::func_80057138(s32 no)
{
    Bone* bone = &bones[no];

    bone->state &= ~1;
}

#endif /* MAIN_SKELETON_H */
