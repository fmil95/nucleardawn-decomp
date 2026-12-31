#pragma implementation
#include "main/debris.h"

extern "C" int rand(void);

DebrisFrame D_800CEE84[2] = { { 10, 1 }, { 0, 0 } };
DebrisFrame D_800CEE88[2] = { { 11, 1 }, { 0, 0 } };
DebrisFrame D_800CEE8C[6] = { { 1, 2 }, { -2, 0 }, { 2, 1 }, { -2, 0 }, { 3, 1 }, { -1, 0 } };
DebrisFrame D_800CEE98[6] = { { 4, 1 }, { -2, 0 }, { 5, 1 }, { -2, 0 }, { 6, 1 }, { -1, 0 } };
DebrisFrame D_800CEEA4[6] = { { 7, 2 }, { -2, 0 }, { 8, 2 }, { -2, 0 }, { 9, 2 }, { -1, 0 } };
DebrisFrame D_800CEEB0[6] = { { 7, 1 }, { -2, 0 }, { 8, 1 }, { -2, 0 }, { 9, 1 }, { -1, 0 } };

DebrisKind D_800CEEBC[14] = {
    { D_800CEE84, 8192, 1 },
    { D_800CEE88, 8192, 1 },
    { D_800CEE8C, 6144, 1 },
    { D_800CEE98, 12288, 1 },
    { D_800CEE98, 12288, 1 },
    { D_800CEEA4, 8192, 1 },
    { D_800CEE98, 12288, 1 },
    { D_800CEE98, 12288, 1 },
    { D_800CEEB0, 12288, 1 },
    { D_800CEE8C, 6144, 1 },
    { D_800CEE84, 4096, 1 },
    { D_800CEE84, 8192, 1 },
    { D_800CEE84, 4096, 1 },
    { D_800CEE84, 4096, 1 },
};

inline void CopyRotation(Matrix33* out, const Matrix* m)
{
    s32* to = (s32*)out;
    const s32* from = (const s32*)m;

    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
    to[4] = from[4];
}

inline void Scale(Matrix* m, s32 size) { func_800460CC(m, size, size, size); }

Debris::Debris(Task* parent, u32 id, Matrix* m, s32 newKind, s32 newPri, s32 newArea) : Task(parent, id, eEnabled)
{
    Matrix33 rot;
    Vec3 dir;

    pri = newPri;
    area = newArea;
    matrix.Copy(m);
    kind = newKind;
    matrix.GetTrans(&pos);
    turn.SetAngles(0, (rand() & 0xFF) + 0x100, 0);
    bounces = 0;
    age = 0;
    order = -1;
    CopyRotation(&rot, &matrix);
    dir.Set(0, 0, 0x1000);
    func_80070270((VECTOR*)&dir, (MATRIX*)&rot, (VECTOR*)&dir);

    speed.x = dir.x / 256 * D_800CEEBC[newKind].speed;
    speed.y = dir.y / 256 - 10;
    speed.z = dir.z / 256;
    if (D_800CA2E4->func_80067B58())
    {
        speed.x /= 2;
        speed.y /= 2;
        speed.z /= 2;
    }
    scale = D_800CEEBC[newKind].scale;

    const DebrisFrame* frames = D_800CEEBC[newKind].frames;

    frame = 0;
    wait = frames[0].time;
    model.Load(frames[frame].model | 0xC020000);
}

s32 Debris::Update()
{
    const DebrisFrame* frames = D_800CEEBC[kind].frames;

    wait--;
    if (wait <= 0)
    {
        frame++;

        s32 no = frames[frame].model;
        if (no <= 0)
        {
            if (no == -1)
            {
                return 1;
            }
            if (no == -2)
            {
                return 0;
            }
            frame = 0;
        }
        wait = frames[frame].time;
        model.Load(frames[frame].model | 0xC020000);
    }
    if (kind == 0 || kind == 1 || kind == 10 || kind == 11 || kind == 12 || kind == 13)
    {
        s32 sound;

        pos.x += speed.x;
        pos.y += speed.y;
        pos.z += speed.z;
        if (D_800CA2E4->func_80067B58())
        {
            sound = 0x24;
            speed.y += 2;
        }
        else
        {
            sound = 0x23;
            speed.y += 4;
        }
        if (D_800CA2E4->func_80067B58())
        {
            if (pos.y >= 1200)
            {
                return 1;
            }
        }
        else if (pos.y >= 0)
        {
            pos.y = 0;
            speed.y = -(speed.y * 2 / 5);
            turn.vy /= 3;

            s16 volume = 0x1000 - (bounces << 12) / 3;

            volume += (volume * 7 >> 3) * ((rand() & 0x1FFF) - 0x1000) >> 12;
            if (volume < 0)
            {
                volume = 0;
            }
            else if (volume > 0x1000)
            {
                volume = 0x1000;
            }
            if (kind == 11 || kind == 12)
            {
                D_800CA2E4->func_80063F90(sound, volume, area, &pos);
            }
            if (bounces != 0)
            {
                speed.x /= 4;
                speed.z /= 4;
            }
            else
            {
                if (speed.x / 2)
                {
                    speed.x = (rand() - 0x3FFF) % (speed.x / 2);
                }
                if (speed.z / 2)
                {
                    speed.z = (rand() - 0x3FFF) % (speed.z / 2);
                }
            }
            bounces++;
            if (bounces >= 3)
            {
                return 1;
            }
        }
        matrix.SetTrans(&pos);
        func_8004602C(&matrix, turn.vy);
    }
    if (pri != -1)
    {
        Matrix m = matrix;

        if (D_800CA2E4->func_80067B58())
        {
            Scale(&m, scale / 2);
        }
        else
        {
            Scale(&m, scale);
        }
        if (age == 0)
        {
            order = D_800CA2E4->func_800677F0(area, pri, &m, &model, 1);
        }
        else if (order >= 0)
        {
            order = D_800CA2E4->func_8006771C(area, pri, &m, &model);
        }
        if (order >= 0)
        {
            model.Draw(GetObjects(), order);
        }
    }
    age++;
    return 0;
}

Debris::~Debris() {}
