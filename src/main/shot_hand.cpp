#pragma implementation
#include "shot_hand.h"
#include "enemy.h"
#include "path_walker.h"
#include "play_camera.h"

inline s32 ShotHand::Update() {
    DebugPrint(64, 0xFF, "Bomb Timer %d\n", time);
    Move();
    func_800C24B8();
    DrawTrail();
    return time < 0 ? 2 : 0;
}

extern "C" s32 func_80076568(CollisionManager* manager, ColliderBase* body, const s16& angle, const s32& range, LineHit* hit, const s32& mask);

ShotHand::ShotHand(Matrix* m, s16 newHeight, s16 newDirection, s16 newArea, s16 newWeapon, Collider* newOwner, u32 newModel) :
    Bullet(*m, newArea, newWeapon, newOwner, newModel) {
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

void ShotHand::Move() {
    s32 isOver = 0;

    if (isOutside == 0) {
        s16 sound = -1;
        WalkHit hit;
        s32 found = func_80076568(D_800CB61C, body, direction, speed >> 8, &hit, 0);

        if (found == 10 || (found == 20 && bounced == 0)) {
            const Vec3* end = &hit.pos;

            if (end->y - pos.y < -8) {
                speed = speed * 3 >> 2;
            }
            pos.y = end->y;
            ::Move(&pos, direction, speed >> 8);
            pri = 0;
            body->SetPos(&pos);
            body->GetPos().y -= 120;
            bounced = 1;
        } else if (found == 11 || found == 20) {
            direction = hit.GetAngle() + (s16)(direction - 0x800);
            sound = rand() % 3 + 0x36;

            s32 scene = D_800CA2E4->func_80067B58();

            if (scene == 1 && abs(pos.x) >= 448) {
                isOutside = 1;
                if (pos.x > 0) {
                    pos.x = 512;
                } else {
                    pos.x = -512;
                }
            }
        }
        height += fall >> 8;
        if (height >= 0) {
            sound = 0x7C;
            height = 0;
            fall = -(fall * 9 >> 4);
            speed = speed * 15 >> 4;
        } else {
            fall += 0x400;
        }
        if (sound != -1 && soundTime == 0) {
            D_800CA2E4->func_80063F30(sound, body->unk1A, &pos);
            soundTime = 10;
        }
        if (soundTime > 0) {
            soundTime--;
        }
        if (time > 80) {
            isOver = 1;
        } else {
            time++;
        }
        DebugPrint(1, 0xFF, "ShotHand0 %d %X %X\n", found, hit.GetCollider(), hit.GetAngle());
        DebugPrint(1, 0xFF, "ShotHand1 %X %X %X = %d\n", pos.x, pos.y, pos.z, pri);
        DebugPrint(1, 0xFF, "ShotHand2 %d %X\n", speed, direction);
    } else {
        ::Move(&pos, direction, speed >> 8);
        height += fall >> 8;
        fall += 0x400;
        if (time > 80 || pos.y + height > 0) {
            isOver = 1;
        } else {
            time++;
        }
    }
    speed = speed * 63 >> 6;
    if (isOver) {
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
