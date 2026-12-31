#ifndef MAIN_HUMAN_H
#define MAIN_HUMAN_H

/* Base class of the player and of the enemies */

#include "game.h"
#include "debug_print.h"
#include "main/file_index.h"
#include "main/path_walker.h"
#include "main/shadow.h"
#include "main/skeleton.h"
#include "main/stage.h"
#include "main/body_effect.h"
#include "main/model_animation.h"
#include "main/weapon_info.h"

/* Shows a body */
class HumanView : public Task
{
public:
    enum { EFFECTS = 2 };
    enum { eHidden = 1, eEnd = 2, eNoShadow = 4, eEffects = 8, eFar = 0x10 };

    s32 unk1C;
    s8 area;
    Skeleton* lower;
    Skeleton* upper;
    u8 state;
    s16 height;
    s32 pri;
    s32 priOffset;
    Vec3 shadowPos; /* from the body */
    Shadow* shadow;
    BodyEffect* effects[EFFECTS];
    Vec3 effectPos[EFFECTS];
    s32 effectBones[EFFECTS];
    LineHit hit;

    HumanView(Task* parent, u32 id);
    virtual s32 Update();
    virtual ~HumanView();
    s32 func_80052CA8();                               /* it is behind something near: lower priority */
    void func_800532C0(s32 no, s32 bone, Vec3* pos);   /* start an effect */
    void func_80056FA8(u32 command);
    s32 IsHidden() { return state & eHidden; }
    void Set(Skeleton** skeletons, s32 order, s32 newArea)
    {
        if (skeletons != NULL)
        {
            lower = skeletons[0];
            upper = skeletons[1];
        }
        else
        {
            lower = upper = NULL;
        }
        unk1C = order;
        area = newArea;
    }
};

/* Models and motions of a body */
struct HumanModel
{
    s32 motions; /* 0xFF: none */
    u8 lowerModel;
    u8 upperModel;
    u8 lowerMotion;
    u8 upperMotion;
    u8 waist; /* part of the lower body the upper one hangs on */
    s32 weapons[2]; /* -1: none */
    u8 hands[2];    /* parts that hold them */
    u16 clothes;    /* file of other models, 0xFFFF: none */

    s32 HasClothes() { return clothes != 0xFFFF; }
};

struct HumanInfo
{
    HumanModel* model;
    s16 height;
    s16 radius;
    s32 energy;
};

/* Motion of both halves of a body */
struct MotionInfo
{
    enum { eLowerLoop = 2, eUpperLoop = 1, eWaitLower = 4, eNoWait = 8 };

    u8 no;
    u8 blend;
    u8 lower;
    u8 upper;
    u8 turn;  /* in 16ths */
    u8 pitch;
    u8 speed;
    u8 flags;
    u8 soundTimes[3]; /* frames of the sounds */
    u8 unk0B;

    s32 GetTurn() { return turn << 4; }
};

struct MotionList
{
    s32 unk00;
    s32 count;
    MotionInfo motions[1];
};

/* Sounds of a motion; a list of them ends with 0xFF */
struct MotionSounds
{
    u8 no;
    u8 kind; /* 0x80: steps on the floor */
    s16 sounds[3];
};

class Human : public Task
{
public:
    MotionList* motions;
    u8 lowerMotion;
    u8 upperMotion;
    s16 upperStart; /* frame of the lower motion the upper one starts at */
    s16 motion;
    s16 speed; /* 0x100: normal */
    s16 stepNo;
    Vec3 target; /* of a jump */
    s16 targetTime;
    u8 motionEnd; /* 1: lower body, 2: upper body */
    s32 moveMode;
    s32 priOffset;
    Skeleton* halves[2]; /* lower and upper body */
    Vec3 pos;
    Vec3 upperPos;
    SVec rot;
    SVec angle; /* of the upper body */
    PathWalker* walker;
    BoxCollider collider;
    BoxCollider targetCollider;
    WalkHit hit;
    EnemyParam* param;
    HumanView* view;
    WalkPath path;
    s16 sector; /* part of the area */
    s32 obstacle;
    s32 flags; /* the ones of the last frame */
    FileIndex* sounds;
    const s16* stepSounds;
    s16 damageSide;
    s16 height; /* of the lower body */
    u8 unk1AC[4];
    HumanInfo* info;
    s32 energy;
    ModelAnimation* animation;
    s16 animationBone;
    Voice voice;

    Human(Task* parent, u32 id);
    Human(HumanInfo* info, EnemyParam* param, Task* parent, u32 id);
    virtual s32 Update();
    virtual ~Human();
    virtual s32 func_80054EDC();       /* motions */
    virtual void func_800553EC();      /* move with the motion */
    virtual void func_80056240(s32);   /* place the models */
    virtual void func_8005681C(s32);   /* show */
    virtual void func_80055590();      /* move along the route */
    virtual void func_80055724();      /* move without collisions */
    virtual void func_80056958();      /* jump */
    virtual void func_800563CC();      /* fit the collider */
    virtual void func_8005601C();      /* sounds of the motion */
    virtual s32 func_80056814();
    virtual s32 func_8005680C(MotionInfo* info);
    virtual s32 func_80056804();
    virtual s32 func_800567FC();
    virtual s32 func_800567F4();

    s32 func_80053908(HumanInfo* newInfo, EnemyParam* newParam); /* 1: error */
    s32 func_80053EC4(s32 lowerMotions, s32 lowerModel, s32 upperMotions, s32 upperModel, s32 waist); /* load the models */
    s32 func_80054034(HumanModel* model); /* use other models, 1: error */
    s32 func_8005423C(s32 no, s32 blend); /* set the motion, 1: error */
    s32 func_80054414(s32 isMoved);       /* find the floor */
    Matrix func_80054530(s32 hand, s32 weapon, s32 kind); /* place in the hand. kind 0: muzzle, 1: case of the bullets */
    s32 func_800547B8();                  /* motion of the damage, <0: none */
    s32 func_80055150(s32 newSector, s32 to, s32 toArea); /* find a route, returns the number of points */
    s32 func_80055950(s32 no);            /* go through a door with a motion */
    s32 func_80055D10(s32 no, s16 area, s16 point); /* jump to a point, 1: something is there */
    void func_800564A4(s32 no, s32 step); /* sound of a motion */
    void func_8005658C();                 /* step on the floor */
    void func_80056624(const s16* newSounds);
    void func_80056644();
    void func_80056688(s32 sound);
    void func_800566C4(s32 sound, s32 volume);
    void func_80056724(const MotionSounds* list);
    s32 func_80056794(s32 n);
    s32 func_800567C4(s32 n);
    void func_800568A8(s32 area);         /* to the position in another area */
    s32 func_80056A6C(s32 newSector, s32 to);
    void func_80056A90(s32 bone, s32* steps); /* animate the model of a part */
    Vec3 func_80056B2C(s32 hand, s32 weapon, s32 kind);
    void func_80056BE8(s32 no, s32 bit, s32 isSet);
    s32 func_80056C38(s32 no, s32 bit);
    s16 func_80056C68();
    s32 func_80056CAC(s32 step);          /* it is the frame of a sound */
    s32 func_80056DB8(s32 half);          /* the motion ended */
    s32 func_80056E34(s32 half);          /* frame of the motion */
    s32 func_80056E64();                  /* flags of the motion */
    MotionInfo* func_80056EDC(s32 no);
    void func_80056F50();                 /* free the models */

    s32 GetDamageMotion(s16 dir, s16 no, s16 isLow);
    MotionInfo* FindMotion(s32 no)
    {
        if (motions == NULL)
        {
            return NULL;
        }
        MotionInfo* info = motions->motions;
        s32 i;
        for (i = 0; i < motions->count; i++)
        {
            if (info->no == no)
            {
                break;
            }
            info++;
        }
        if (i < motions->count)
        {
            return info;
        }
        return NULL;
    }
    MotionInfo* FindMotion2(s32 no)
    {
        MotionInfo* result = NULL;

        if (motions != NULL)
        {
            MotionInfo* info = motions->motions;
            s32 i;
            for (i = 0; i < motions->count; i++)
            {
                if (info->no == no)
                {
                    break;
                }
                info++;
            }
            result = i < motions->count ? info : NULL;
        }
        return result;
    }
    MotionInfo* GetMotion() { return FindMotion2(motion); }
    s32 IsMotionEnd(s32 half)
    {
        s32 result = 0;
        MotionInfo* info = FindMotion(motion);
        s32 end = half == 0 ? motionEnd & 1 : motionEnd & 2;

        if (end > 0)
        {
            result = 1;
        }
        return result;
    }
    s32 IsSoundTime(s32 step)
    {
        s32 result = 0;
        MotionInfo* info = FindMotion(motion);
        s32 frame;

        switch (step)
        {
        case 0:
            frame = halves[1]->frame;
            if (frame == info->soundTimes[0] && (u8)frame != 0)
            {
                result = 1;
            }
            break;
        case 1:
            frame = halves[0]->frame;
            if (frame == info->soundTimes[1] && (u8)frame != 0)
            {
                result = 1;
            }
            break;
        case 2:
            frame = halves[0]->frame;
            if (frame == info->soundTimes[2] && (u8)frame != 0)
            {
                result = 1;
            }
            break;
        }
        return result;
    }
    void PlaceCollider() { collider.Place(&pos, rot.vy); }
    void PlaySound(s32 sound, s32 volume)
    {
        if (volume == 0)
        {
            if (sound > 0)
            {
                D_800CA2E4->func_80063F30(sound, collider.unk1A, &pos);
            }
        }
        else
        {
            if (sound > 0)
            {
                D_800CA2E4->func_80063ECC(sound, collider.unk1A, &pos, volume);
            }
        }
    }
};

#endif /* MAIN_HUMAN_H */
