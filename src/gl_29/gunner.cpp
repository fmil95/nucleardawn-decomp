#include "gl_29/gunner.h"
#include "gl_29/compass.h"
#include "gl_29/explosion.h"
#include "gl_29/gl_29.h"
#include "gl_29/heat.h"
#include "gl_29/helicopter.h"
#include "gl_29/muzzle_flash.h"
#include "gl_29/panel.h"
#include "gl_29/sight.h"
#include "main/sound_player.h"
#include "menu.h"

#ifdef PLATFORM_PC
/* Called without a declaration, which old versions of g++ allow */
extern "C"
{
int func_80039F94(...);
int func_80039FC0(...);
}
#endif

inline Task* GetRoot() { return D_800CA2E4->unk48; }

Target D_800E9920[2] = { 0 };
s16 D_800E99F8 = 0;

Gunner::Gunner() : Task(D_800CA2E4->unk48, 8, 2)
{
    turnVoice = new Voice;
    fireVoice = new Voice;
    turnSpeed = 10;
    area = 7;
    soundDirection = -1;
    state = 0;
    pos.Set(200, -960, -2800);
    angle.Set(0, 0);
    view.SetTrans(&pos);
    func_80045F84(&view, angle.x, angle.y, 0);
    D_800CC5FC->func_8007AD4C();
    D_800CA2E4->func_80066CC4(0x1F, -1);
    D_800C5640->func_8001CDEC(0x32000002, 0);
    D_800C5640->func_8001CDEC(0x32000004, 0);
    D_800C5640->func_8001CDEC(0x32000006, 0);
    heat = 0x1000;
    firing = 0;
    soundOn = 0;
    volume = 0;
    for (s32 i = 1; i >= 0; i--)
    {
        D_800E9920[i].alive = 0;
    }
    level = GetLevel();
    new HeatGauge(D_800CA2E4->unk48, 14, &heat);
    new Sight(GetRoot(), 14, &turnY, &turnX);
    new Compass(D_800CA2E4->unk48, 14, &turnX);
    guns = new Guns(D_800CA2E4->unk48, 14, &firing);
    new Panel(D_800CA2E4->unk48, 14);
    D_800CA2E4->func_80063FF8(0x268, &engineVoice);
    func_80039FC0(engineVoice.no, 0, 0);
}

inline void DeleteVoice(Voice* voice)
{
    if (voice != NULL)
    {
        voice->~Voice();
        free3(voice);
    }
}

Gunner::~Gunner()
{
    D_800C8000->func_80036230(turnVoice);
    DeleteVoice(turnVoice);
    D_800C8000->func_80036230(fireVoice);
    DeleteVoice(fireVoice);
    D_800CA2E4->func_80063E08(&engineVoice);
    D_800E9A00 = 1;
    D_800CC5FC->func_8007ACD0();
}

inline s32 IsFiring(PadManager* pads) { return (pads->pads->held & 0x10) && D_800E9A24->time != 0; }

inline s8 Turn(Gunner* gunner, PadManager* pads)
{
    s8 moved = 0;

    if (pads->pads->held & 0x20)
    {
        gunner->turnSpeed <<= 1;
        if (gunner->turnSpeed > 80)
        {
            gunner->turnSpeed = 80;
        }
    }
    if (pads->pads->held & 0x8000)
    {
        gunner->angle.y -= gunner->turnSpeed;
        moved = 1;
        gunner->direction = 0;
    }
    if (pads->pads->held & 0x2000)
    {
        gunner->direction = 1;
        gunner->angle.y += gunner->turnSpeed;
        moved = 1;
    }
    if (pads->pads->held & 0x4000)
    {
        gunner->angle.x += gunner->turnSpeed;
        moved = 1;
        gunner->direction = 2;
    }
    if (pads->pads->held & 0x1000)
    {
        gunner->angle.x -= gunner->turnSpeed;
        moved = 1;
        gunner->direction = 3;
    }
    return moved;
}

s32 Gunner::Control()
{
    s32 finished = 0;
    s32 vibration = -1;
    PadManager* pads = D_800C7634;
    /* left, right, top and bottom of what the guns hit */
    s8 windows[3][4] = { { -9, 9, -21, -3 }, { -6, 6, -18, -6 }, { -6, 6, -18, -6 } };
    s8 damages[3] = { 13, 10, 8 };
    s16 sounds[4] = { 0x264, 0x265, 0x266, 0x267 };
    PrimXY old;

    for (s32 i = 1; i >= 0; i--)
    {
        D_800E9920[i].hit = 0;
    }
    if (IsFiring(pads))
    {
        if (!soundOn)
        {
            D_800C8000->func_80035D24(0x263, fireVoice);
            soundOn = 1;
        }
        if (volume < 0x1000)
        {
            volume += 0x80;
        }
        func_80039F94(fireVoice->no, volume);
        firing = 1;
        if (guns->speed > 330)
        {
            s32 mask;

            heat -= 14;
            if (heat < 0)
            {
                heat = 0;
            }
            mask = 3;
            if (heat <= 0x4CD)
            {
                mask = 7;
                if (heat <= 0)
                {
                    mask = 15;
                }
            }
            if ((D_800CA2E4->frame & mask) == mask)
            {
                s32 count = D_800C5640->func_8001CD34(0x32000004);
                D_800C5640->func_8001CDEC(0x32000004, count + 1);
                vibration = 3;
                if (shots & 1)
                {
                    D_800C8000->func_80035C20(0x261);
                }
                else
                {
                    D_800C8000->func_80035C20(0x262);
                }
                shots++;
                for (s32 i = 0; i < 2; i++)
                {
                    new MuzzleFlare(D_800CA2E4->unk48, 14, i);
                    new Tracer(GetRoot(), 14, (Rotation&)GetView(this), i);
                }
                for (s32 i = 0; i < 2; i++)
                {
                    if (D_800E9920[i].alive)
                    {
                        for (s32 j = 0; j < Target::PARTS; j++)
                        {
                            if (D_800E9920[i].boxes[j][0].x < windows[level][1] &&
                                D_800E9920[i].boxes[j][1].x > windows[level][0] &&
                                D_800E9920[i].boxes[j][0].y < windows[level][3] &&
                                D_800E9920[i].boxes[j][2].y > windows[level][2])
                            {
                                new Smoke(GetRoot(), 43, 0, 14, area, 0, D_800E9920[i].pos[j]);
                                s32 power = 0x83C2 - D_800E9920[i].distance;
                                s32 damage = power * damages[level] / 33730 + rand() % 2;
                                if (D_800E9920[i].distance < 9500)
                                {
                                    damage *= 4;
                                }
                                D_800E9920[i].hit = damage;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    else
    {
        soundOn = 0;
        if (volume > 0)
        {
            volume -= 0x80;
            func_80039F94(fireVoice->no, volume);
        }
        else
        {
            volume = 0;
        }
        firing = 0;
        heat += 45;
        if (heat > 0x1000)
        {
            heat = 0x1000;
        }
    }

    old = angle;
    if (Turn(this, pads))
    {
        turnSpeed += 2;
        if (turnSpeed > 40)
        {
            turnSpeed = 40;
        }
        if (soundDirection != direction && turnSpeed > 30)
        {
            D_800C8000->func_80035D24(sounds[direction], turnVoice);
            soundDirection = direction;
        }
    }
    else
    {
        D_800CA2E4->func_80063E08(turnVoice);
        turnSpeed -= 2;
        if (turnSpeed < 10)
        {
            turnSpeed = 10;
        }
        soundDirection = -1;
    }
    if (angle.x > 0x2CB)
    {
        angle.x = 0x2CB;
    }
    if (angle.x < 0x37)
    {
        angle.x = 0x37;
    }
    turnX = old.x - angle.x;
    turnY = old.y - angle.y;
    s16 y = angle.y;
    view.SetTrans(&pos);
    D_800E99F8 = y;
    func_80045694(&view, angle.x, angle.y, 0);
    D_800CA2E4->SetCamera(area, &view);
    if (vibration != -1)
    {
        D_800C8978->func_80040210(vibration);
    }
    if (D_800E9A24->finished)
    {
        finished = 1;
    }

    s32 no = D_800E9920[0].distance > D_800E9920[1].distance;
    func_80039F94(engineVoice.no, (s16)D_800E9920[no].volume);
    func_80039FC0(engineVoice.no, D_800E9920[no].left, D_800E9920[no].right);
    return finished;
}

s32 Gunner::Update()
{
    s32 result = 0;

    switch (state)
    {
    case 0:
        D_800CC5FC->func_8007AF44(0x2AA);
        state++;
        break;
    case 1:
        if (Control())
        {
            state++;
        }
        break;
    case 2:
        result = 2;
        break;
    }
    return result;
}
