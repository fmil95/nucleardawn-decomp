#pragma implementation
#include "main/shot_hand.h"
#include "main/enemy.h"
#include "main/path_walker.h"
#include "main/camera.h"
#include "main/skin.h"

/* Skins of the hands: the points of each part and the triangles between them */
extern const SkinGroup D_80019F1C[3];
extern const SkinFace D_80019F34[8];
extern const SkinGroup D_80019FB4[3];
extern const SkinFace D_80019FCC[8];
extern const SkinGroup D_8001A04C[3];
extern const SkinFace D_8001A064[8];
extern const SkinGroup D_8001A0E4[3];
extern const SkinFace D_8001A0FC[8];
extern const SkinPoint D_8001A17C[3];
extern const SkinPoint D_8001A1AC[6];
extern const SkinPoint D_8001A20C[6];
extern const SkinPoint D_8001A26C[3];
extern const SkinPoint D_8001A29C[6];
extern const SkinPoint D_8001A2FC[6];
extern const SkinPoint D_8001A35C[3];
extern const SkinPoint D_8001A38C[6];
extern const SkinPoint D_8001A3EC[6];
extern const SkinPoint D_8001A44C[3];
extern const SkinPoint D_8001A47C[6];
extern const SkinPoint D_8001A4DC[6];

const SkinGroup D_80019F1C[3] = { { D_8001A17C, 2, 0 }, { D_8001A1AC, 4, 1 }, { D_8001A20C, 4, 2 } };

const SkinFace D_80019F34[8] = {
    { { 0, 4, 2 }, 6, 169, { 0xD219, 0xD716, 0xD010 } },
    { { 1, 5, 3 }, 6, 169, { 0xD219, 0xD716, 0xD010 } },
    { { 0, 8, 4 }, 6, 169, { 0xD219, 0xD71B, 0xD716 } },
    { { 1, 9, 5 }, 6, 169, { 0xD219, 0xD71B, 0xD716 } },
    { { 0, 6, 8 }, 6, 169, { 0xD219, 0xD011, 0xD718 } },
    { { 1, 7, 9 }, 6, 169, { 0xD219, 0xD011, 0xD718 } },
    { { 4, 8, 9 }, 6, 169, { 0, 0, 0 } },
    { { 5, 9, 4 }, 6, 169, { 0, 0, 0 } },
};

const SkinGroup D_80019FB4[3] = { { D_8001A26C, 2, 0 }, { D_8001A29C, 4, 1 }, { D_8001A2FC, 4, 2 } };

const SkinFace D_80019FCC[8] = {
    { { 0, 4, 2 }, 6, 30849, { 0xD219, 0xD716, 0xD010 } },
    { { 1, 5, 3 }, 6, 30849, { 0xD219, 0xD716, 0xD010 } },
    { { 0, 8, 4 }, 6, 30849, { 0xD219, 0xD71B, 0xD716 } },
    { { 1, 9, 5 }, 6, 30849, { 0xD219, 0xD71B, 0xD716 } },
    { { 0, 6, 8 }, 6, 30849, { 0xD219, 0xD011, 0xD718 } },
    { { 1, 7, 9 }, 6, 30849, { 0xD219, 0xD011, 0xD718 } },
    { { 4, 8, 9 }, 6, 30849, { 0, 0, 0 } },
    { { 5, 9, 4 }, 6, 30849, { 0, 0, 0 } },
};

const SkinGroup D_8001A04C[3] = { { D_8001A35C, 2, 0 }, { D_8001A38C, 4, 1 }, { D_8001A3EC, 4, 2 } };

const SkinFace D_8001A064[8] = {
    { { 0, 4, 2 }, 21, 298, { 0xD511, 0xEF0F, 0xD00E } },
    { { 1, 5, 3 }, 21, 298, { 0xD511, 0xEF0F, 0xD00E } },
    { { 0, 8, 4 }, 21, 298, { 0xD511, 0xEF13, 0xEF0F } },
    { { 1, 9, 5 }, 21, 298, { 0xD511, 0xEF13, 0xEF0F } },
    { { 0, 6, 8 }, 21, 298, { 0xD511, 0xD00E, 0xEF0F } },
    { { 1, 7, 9 }, 21, 298, { 0xD511, 0xD00E, 0xEF0F } },
    { { 4, 8, 9 }, 21, 298, { 0, 0, 0 } },
    { { 5, 9, 4 }, 21, 298, { 0, 0, 0 } },
};

const SkinGroup D_8001A0E4[3] = { { D_8001A44C, 2, 0 }, { D_8001A47C, 4, 1 }, { D_8001A4DC, 4, 2 } };

const SkinFace D_8001A0FC[8] = {
    { { 0, 4, 2 }, 21, 30978, { 0xD511, 0xEF0F, 0xD00E } },
    { { 1, 5, 3 }, 21, 30978, { 0xD511, 0xEF0F, 0xD00E } },
    { { 0, 8, 4 }, 21, 30978, { 0xD511, 0xEF13, 0xEF0F } },
    { { 1, 9, 5 }, 21, 30978, { 0xD511, 0xEF13, 0xEF0F } },
    { { 0, 6, 8 }, 21, 30978, { 0xD511, 0xD00E, 0xEF0F } },
    { { 1, 7, 9 }, 21, 30978, { 0xD511, 0xD00E, 0xEF0F } },
    { { 4, 8, 9 }, 21, 30978, { 0, 0, 0 } },
    { { 5, 9, 4 }, 21, 30978, { 0, 0, 0 } },
};

const SkinPoint D_8001A17C[3] = {
    { { 0, 107, -39, 0 }, { -18, 468, -4069, 0 } },
    { { 0, 107, 58, 0 }, { -18, 468, 4069, 1 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A1AC[6] = {
    { { 26, -2, -44, 0 }, { -80, 477, -4067, 2 } },
    { { 26, -2, 51, 0 }, { 80, 477, 4067, 3 } },
    { { 49, 77, -35, 0 }, { 789, 2071, -3444, 4 } },
    { { 49, 77, 53, 0 }, { -789, 2071, 3444, 5 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A20C[6] = {
    { { -26, -2, -44, 0 }, { 80, 477, -4067, 6 } },
    { { -26, -2, 51, 0 }, { -80, 477, 4067, 7 } },
    { { -49, 77, -35, 0 }, { -789, 2071, -3444, 8 } },
    { { -49, 77, 53, 0 }, { 789, 2071, 3444, 9 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A26C[3] = {
    { { 0, 54, -20, 0 }, { -18, 468, -4069, 0 } },
    { { 0, 54, 28, 0 }, { -18, 468, 4069, 1 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A29C[6] = {
    { { 13, -1, -22, 0 }, { -80, 477, -4067, 2 } },
    { { 13, -1, 25, 0 }, { 80, 477, 4067, 3 } },
    { { 24, 38, -17, 0 }, { 789, 2071, -3444, 4 } },
    { { 24, 38, 26, 0 }, { -789, 2071, 3444, 5 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A2FC[6] = {
    { { -13, -1, -22, 0 }, { 80, 477, -4067, 6 } },
    { { -13, -1, 25, 0 }, { -80, 477, 4067, 7 } },
    { { -24, 38, -17, 0 }, { -789, 2071, -3444, 8 } },
    { { -24, 38, 26, 0 }, { 789, 2071, 3444, 9 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A35C[3] = {
    { { 0, 128, -39, 0 }, { -18, 468, -4069, 0 } },
    { { 0, 128, 60, 0 }, { -18, 468, 4069, 1 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A38C[6] = {
    { { 43, 21, -46, 0 }, { -80, 477, -4067, 2 } },
    { { 43, 21, 59, 0 }, { 80, 477, 4067, 3 } },
    { { 46, 138, -38, 0 }, { 789, 2071, -3444, 4 } },
    { { 46, 138, 40, 0 }, { -789, 2071, 3444, 5 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A3EC[6] = {
    { { -43, 21, -46, 0 }, { 80, 477, -4067, 6 } },
    { { -43, 21, 59, 0 }, { -80, 477, 4067, 7 } },
    { { -46, 138, -38, 0 }, { -789, 2071, -3444, 8 } },
    { { -46, 138, 40, 0 }, { 789, 2071, 3444, 9 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A44C[3] = {
    { { 0, 64, -19, 0 }, { -18, 468, -4069, 0 } },
    { { 0, 64, 30, 0 }, { -18, 468, 4069, 1 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A47C[6] = {
    { { 21, 10, -23, 0 }, { -80, 477, -4067, 2 } },
    { { 21, 10, 29, 0 }, { 80, 477, 4067, 3 } },
    { { 23, 69, -19, 0 }, { 789, 2071, -3444, 4 } },
    { { 23, 69, 20, 0 }, { -789, 2071, 3444, 5 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

const SkinPoint D_8001A4DC[6] = {
    { { -21, 10, -23, 0 }, { 80, 477, -4067, 6 } },
    { { -21, 10, 29, 0 }, { -80, 477, 4067, 7 } },
    { { -23, 69, -19, 0 }, { -789, 2071, -3444, 8 } },
    { { -23, 69, 20, 0 }, { 789, 2071, 3444, 9 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
    { { 0, 0, 0, 0 }, { 0, 0, 4096, 10 } },
};

SkinData D_800CEDB0 = { D_80019F1C, D_80019F34, 3, 8 };

SkinData D_800CEDBC[3] = {
    { D_80019FB4, D_80019FCC, 3, 8 },
    { D_8001A04C, D_8001A064, 3, 8 },
    { D_8001A0E4, D_8001A0FC, 3, 8 },
};

inline s32 ShotHand::Update()
{
    DebugPrint(64, 0xFF, "Bomb Timer %d\n", time);
    Move();
    func_800C24B8();
    DrawTrail();
    return time < 0 ? 2 : 0;
}

extern "C" s32 func_80076568(CollisionManager* manager, ColliderBase* body, const s16& angle, const s32& range, LineHit* hit, const s32& mask);

ShotHand::ShotHand(Matrix* m, s16 newHeight, s16 newDirection, s16 newArea, s16 newWeapon, Collider* newOwner, u32 newModel) :
    Bullet(*m, newArea, newWeapon, newOwner, newModel)
{
    direction = newDirection;
    height = newHeight;
    fall = 0;
    m->GetTrans(&pos);
    ::Move(&pos, newDirection, 30);
    speed = 0x3000;
    bounced = 0;
    soundTime = 0;
    isOutside = 0;
    turn.Set(0, 0, 0);
    trail = new Trail(1, newArea);
    time = 0;
    body = new ColliderBase;
    body->SetOwner(newArea);
    body->SetHeight(40);
    body->SetRadius(20);
    body->SetPos(&pos);
    body->GetPos().y -= 120;
    body->Disable();
}

void ShotHand::Move()
{
    s32 isOver = 0;

    if (isOutside == 0)
    {
        s16 sound = -1;
        WalkHit hit;
        s32 found = func_80076568(D_800CB61C, body, direction, speed >> 8, &hit, 0);

        if (found == 10 || (found == 20 && bounced == 0))
        {
            const Vec3* end = &hit.pos;

            if (end->y - pos.y < -8)
            {
                speed = speed * 3 >> 2;
            }
            pos.y = end->y;
            ::Move(&pos, direction, speed >> 8);
            pri = 0;
            body->SetPos(&pos);
            body->GetPos().y -= 120;
            bounced = 1;
        }
        else if (found == 11 || found == 20)
        {
            direction = hit.GetAngle() + (s16)(direction - 0x800);
            sound = rand() % 3 + 0x36;

            s32 scene = D_800CA2E4->func_80067B58();

            if (scene == 1 && abs(pos.x) >= 448)
            {
                isOutside = 1;
                if (pos.x > 0)
                {
                    pos.x = 512;
                }
                else
                {
                    pos.x = -512;
                }
            }
        }
        height += fall >> 8;
        if (height >= 0)
        {
            sound = 0x7C;
            height = 0;
            fall = -(fall * 9 >> 4);
            speed = speed * 15 >> 4;
        }
        else
        {
            fall += 0x400;
        }
        if (sound != -1 && soundTime == 0)
        {
            D_800CA2E4->func_80063F30(sound, body->unk1A, &pos);
            soundTime = 10;
        }
        if (soundTime > 0)
        {
            soundTime--;
        }
        if (time > 80)
        {
            isOver = 1;
        }
        else
        {
            time++;
        }
        DebugPrint(1, 0xFF, "ShotHand0 %d %X %X\n", found, hit.GetCollider(), hit.GetAngle());
        DebugPrint(1, 0xFF, "ShotHand1 %X %X %X = %d\n", pos.x, pos.y, pos.z, pri);
        DebugPrint(1, 0xFF, "ShotHand2 %d %X\n", speed, direction);
    }
    else
    {
        ::Move(&pos, direction, speed >> 8);
        height += fall >> 8;
        fall += 0x400;
        if (time > 80 || pos.y + height > 0)
        {
            isOver = 1;
        }
        else
        {
            time++;
        }
    }
    speed = speed * 63 >> 6;
    if (isOver)
    {
        Vec3 p;

        new Effect(D_800CA374, 16, pri, 0, body->GetOwner(), 1, p = pos);
        D_800CA2E4->func_80063F30(D_800CA2E4->func_80067B58() ? 0x95 : 0x95, body->unk1A, &pos);
        D_800CC5FC->func_8007AED4(2, 15, 0x1000, 0x40);
        time = -1;
    }
    matrix.Identity();
    turn.vx = 0x400;
    turn.vy = 0;
    turn.vz += speed >> 6;
    func_80045F84(&matrix, turn.vx, turn.vy, turn.vz);
    matrix.SetTrans(pos.x, pos.y + height, pos.z);
    func_800460CC(&matrix, 0x400, 0x400, 0x400);
}

inline void DebugPrint(s32 x, s32 color, const char* format, ...) {}
