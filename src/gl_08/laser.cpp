#include "gl_08/laser.h"
#include "gte_ext.h"
#include <inline_c.h>
#include <stdlib.h>

LaserPoint D_800E7D48[] = {
    { -600, -1360, -3920, 0 },
    { -400, -1360, -3920, 0 },
    { -200, -1360, -3920, 0 },
    { 0, -1360, -3920, 0 },
    { 200, -1360, -3920, 0 },
    { 400, -1360, -3920, 0 },
    { 600, -1360, -3920, 0 },
    { 800, -1120, -3920, 1 },
    { 800, -960, -3920, 1 },
    { 800, -800, -3920, 1 },
    { 800, -640, -3920, 1 },
    { 800, -480, -3920, 1 },
    { 800, -320, -3920, 1 },
    { 800, -160, -3920, 1 },
    { -600, -1360, -3440, 0 },
    { -400, -1360, -3440, 0 },
    { -200, -1360, -3440, 0 },
    { 0, -1360, -3440, 0 },
    { 200, -1360, -3440, 0 },
    { 400, -1360, -3440, 0 },
    { 600, -1360, -3440, 0 },
    { 800, -1120, -3440, 1 },
    { 800, -960, -3440, 1 },
    { 800, -800, -3440, 1 },
    { 800, -640, -3440, 1 },
    { 800, -480, -3440, 1 },
    { 800, -320, -3440, 1 },
    { 800, -160, -3440, 1 },
    { -600, -1360, -2960, 0 },
    { -400, -1360, -2960, 0 },
    { -200, -1360, -2960, 0 },
    { 0, -1360, -2960, 0 },
    { 200, -1360, -2960, 0 },
    { 400, -1360, -2960, 0 },
    { 600, -1360, -2960, 0 },
    { 800, -1120, -2960, 1 },
    { 800, -960, -2960, 1 },
    { 800, -800, -2960, 1 },
    { 800, -640, -2960, 1 },
    { 800, -480, -2960, 1 },
    { 800, -320, -2960, 1 },
    { 800, -160, -2960, 1 },
    { -600, -1360, -2480, 0 },
    { -400, -1360, -2480, 0 },
    { -200, -1360, -2480, 0 },
    { 0, -1360, -2480, 0 },
    { 200, -1360, -2480, 0 },
    { 400, -1360, -2480, 0 },
    { 600, -1360, -2480, 0 },
    { 800, -1120, -2480, 1 },
    { 800, -960, -2480, 1 },
    { 800, -800, -2480, 1 },
    { 800, -640, -2480, 1 },
    { 800, -480, -2480, 1 },
    { 800, -320, -2480, 1 },
    { 800, -160, -2480, 1 },
    { -600, -1360, -1520, 0 },
    { -400, -1360, -1520, 0 },
    { -200, -1360, -1520, 0 },
    { 0, -1360, -1520, 0 },
    { 200, -1360, -1520, 0 },
    { 400, -1360, -1520, 0 },
    { 600, -1360, -1520, 0 },
    { 800, -1120, -1520, 1 },
    { 800, -960, -1520, 1 },
    { 800, -800, -1520, 1 },
    { 800, -640, -1520, 1 },
    { 800, -480, -1520, 1 },
    { 800, -320, -1520, 1 },
    { 800, -160, -1520, 1 },
    { -600, -1360, -1040, 0 },
    { -400, -1360, -1040, 0 },
    { -200, -1360, -1040, 0 },
    { 0, -1360, -1040, 0 },
    { 200, -1360, -1040, 0 },
    { 400, -1360, -1040, 0 },
    { 600, -1360, -1040, 0 },
    { 800, -1120, -1040, 1 },
    { 800, -960, -1040, 1 },
    { 800, -800, -1040, 1 },
    { 800, -640, -1040, 1 },
    { 800, -480, -1040, 1 },
    { 800, -320, -1040, 1 },
    { 800, -160, -1040, 1 },
    { -600, -1360, -560, 0 },
    { -400, -1360, -560, 0 },
    { -200, -1360, -560, 0 },
    { 0, -1360, -560, 0 },
    { 200, -1360, -560, 0 },
    { 400, -1360, -560, 0 },
    { 600, -1360, -560, 0 },
    { 800, -1120, -560, 1 },
    { 800, -960, -560, 1 },
    { 800, -800, -560, 1 },
    { 800, -640, -560, 1 },
    { 800, -480, -560, 1 },
    { 800, -320, -560, 1 },
    { 800, -160, -560, 1 },
    { -600, -1360, -80, 0 },
    { -400, -1360, -80, 0 },
    { -200, -1360, -80, 0 },
    { 0, -1360, -80, 0 },
    { 200, -1360, -80, 0 },
    { 400, -1360, -80, 0 },
    { 600, -1360, -80, 0 },
    { 800, -1120, -80, 1 },
    { 800, -960, -80, 1 },
    { 800, -800, -80, 1 },
    { 800, -640, -80, 1 },
    { 800, -480, -80, 1 },
    { 800, -320, -80, 1 },
    { 800, -160, -80, 1 },
    { 0, 0, 0, -1 },
};

inline void LoadVertex0(s32 xy, s32 z);
inline void LoadVertex1(s32 xy, s32 z);
inline void LoadVertex2(s32 xy, s32 z);

inline s32 Pack(s32 x, s32 y) { return (x & 0xFFFF) | y << 16; }

inline void Turn(Vec3* v, Matrix33* m) { func_80070270((VECTOR*)v, (MATRIX*)m, (VECTOR*)v); }

inline s32 IsViewLost(const s32& view)
{
    return (D_800CA2E4->unk74 != 0 || view == -1) && D_800CA2E4->func_80067B58() == 0;
}

inline s32 Tan(s32 angle) { return (Sin(angle) << 12) / Cos(angle); }

template <class T>
inline void AddPrim(OrderTable* table, T* prim, s32 z, s32 offset)
{
    s32 pri = table->func_80046ACC(z);

    if (pri >= 0)
    {
        pri += offset;
        if (pri >= 0 && pri < table->unk24)
        {
            prim->Add(table->GetTag(pri));
        }
    }
}

void Laser::DrawBeam()
{
    Matrix m;
    PrimXY xy[4];
    SVec angles;
    Vec3 width;
    Matrix33 rot;
    s32 flag;
    s32 z;
    s32 isOpen; /* the end of the beam is not on the screen */
    s32 offset;
    s32 i;
    s32 j;

    if (IsViewLost(view))
    {
        view = 0;
    }
    func_80045694(&m, 0, 0, 0);
    m.SetTrans(&pos);
    offset = D_800CA2E4->func_80059BC0(0, view, &m, 0, 0, 1);
    isOpen = 1;
    if (D_800E7D48[index].isSide)
    {
        s32 x = -1600;

        corners[0].x = 0;
        corners[0].y = 0;
        corners[1].x = 0;
        corners[1].y = 0;
        i = 0;
        while (i < 60)
        {
            corners[2].Set(x, 0);
            corners[3].Set(x, 0);
            LoadVertex2(Pack(corners[3].x, corners[3].y), 0);
            gte_rtpt();
            gte_stsxy3c(&xy[1]);
            LoadVertex0(Pack(corners[0].x, corners[0].y), 0);
            LoadVertex1(Pack(corners[1].x, corners[1].y), 0);
            LoadVertex2(Pack(corners[2].x, corners[2].y), 0);
            gte_rtpt();
            gte_stflg(&flag);
            if (flag < 0)
            {
                x += 25;
            }
            else
            {
                gte_stsxy3c(&xy[0]);
                for (j = 0; j < 4; j += 2)
                {
                    if (xy[j].x > 400)
                    {
                        break;
                    }
                    if (xy[j].x < -400)
                    {
                        break;
                    }
                    if (xy[j].y > 300)
                    {
                        break;
                    }
                    if (xy[j].y < -300)
                    {
                        break;
                    }
                }
                if (j < 4)
                {
                    x += 25;
                }
                else
                {
                    if (xy[0].x > WIDE_X(-160) && xy[0].x < WIDE_X(160))
                    {
                        isOpen = 0;
                    }
                    else if (xy[1].x > WIDE_X(-160) && xy[1].x < WIDE_X(160))
                    {
                        isOpen = 0;
                    }
                    break;
                }
            }
            i++;
        }
        if (isOpen)
        {
            pos.x = -800;
            m.SetTrans(&pos);
            offset = D_800CA2E4->func_80059BC0(0, view, &m, 0, 0, 1);
            x = 1600;
            i = 0;
            while (i < 60)
            {
                corners[2].Set(x, 0);
                corners[3].Set(x, 0);
                LoadVertex2(Pack(corners[3].x, corners[3].y), 0);
                gte_rtpt();
                gte_stsxy3c(&xy[1]);
                LoadVertex0(Pack(corners[0].x, corners[0].y), 0);
                LoadVertex1(Pack(corners[1].x, corners[1].y), 0);
                LoadVertex2(Pack(corners[2].x, corners[2].y), 0);
                gte_rtpt();
                gte_stflg(&flag);
                if (flag < 0)
                {
                    x -= 25;
                    i++;
                    continue;
                }
                gte_stsxy3c(&xy[0]);
                for (j = 0; j < 4; j += 2)
                {
                    if (xy[j].x > 400)
                    {
                        break;
                    }
                    if (xy[j].x < -400)
                    {
                        break;
                    }
                    if (xy[j].y > 300)
                    {
                        break;
                    }
                    if (xy[j].y < -300)
                    {
                        break;
                    }
                }
                if (j >= 4)
                {
                    break;
                }
                x -= 25;
                i++;
            }
        }
        GetCameraAngles(&angles);
        angles.vy &= 0xFFF;
        if ((angles.vy > 0x300 && angles.vy < 0x500) || (angles.vy > 0xB00 && angles.vy < 0xD00))
        {
            gte_avsz3();
        }
        else
        {
            s16 tan;
            s16 end;
            s32 xy;

            if ((s16)Cos(angles.vy) == 0)
            {
                tan = angles.vy < 0x800 ? 0x1000 : -0x1000;
            }
            else
            {
                s32 value = Tan(angles.vy);
                tan = (angles.vy & 0xFFF) > 0x800 ? -value : value;
            }

            if (abs(tan) > 0x800)
            {
                tan >>= 1;
            }
            end = (pos.z - D_800CC5FC->pos.z) * tan >> 12;
            if (end < -800)
            {
                end = -800;
            }
            else if (end > 800)
            {
                end = 800;
            }
            end -= pos.x;
            xy = Pack(end, -600);
            LoadVertex0(xy, 0);
            LoadVertex1(xy, 0);
            LoadVertex2(xy, 0);
            gte_rtpt();
            gte_avsz3();
        }
    }
    else
    {
        s32 y = 1360;

        corners[0].x = 0;
        corners[0].y = 0;
        corners[1].x = 0;
        corners[1].y = 0;
        i = 0;
        while (i < 60)
        {
            corners[2].Set(0, y);
            corners[3].Set(0, y);
            LoadVertex2(Pack(corners[3].x, corners[3].y), 0);
            gte_rtpt();
            gte_stsxy3c(&xy[1]);
            LoadVertex0(Pack(corners[0].x, corners[0].y), 0);
            LoadVertex1(Pack(corners[1].x, corners[1].y), 0);
            LoadVertex2(Pack(corners[2].x, corners[2].y), 0);
            gte_rtpt();
            gte_stflg(&flag);
            if (flag < 0)
            {
                y -= 22;
            }
            else
            {
                gte_stsxy3c(&xy[0]);
                for (j = 0; j < 4; j += 2)
                {
                    if (xy[j].x > 400)
                    {
                        break;
                    }
                    if (xy[j].x < -400)
                    {
                        break;
                    }
                    if (xy[j].y > 300)
                    {
                        break;
                    }
                    if (xy[j].y < -300)
                    {
                        break;
                    }
                }
                if (j < 4)
                {
                    y -= 22;
                }
                else
                {
                    if (xy[0].y > -120 && xy[0].y < 120)
                    {
                        isOpen = 0;
                    }
                    else if (xy[1].y > -120 && xy[1].y < 120)
                    {
                        isOpen = 0;
                    }
                    break;
                }
            }
            i++;
        }
        if (isOpen)
        {
            pos.y = 0;
            m.SetTrans(&pos);
            offset = D_800CA2E4->func_80059BC0(0, view, &m, 0, 0, 1);
            y = -1360;
            i = 0;
            while (i < 60)
            {
                corners[2].Set(0, y);
                corners[3].Set(0, y);
                LoadVertex2(Pack(corners[3].x, corners[3].y), 0);
                gte_rtpt();
                gte_stsxy3c(&xy[1]);
                LoadVertex0(Pack(corners[0].x, corners[0].y), 0);
                LoadVertex1(Pack(corners[1].x, corners[1].y), 0);
                LoadVertex2(Pack(corners[2].x, corners[2].y), 0);
                gte_rtpt();
                gte_stflg(&flag);
                if (flag < 0)
                {
                    y += 22;
                    i++;
                    continue;
                }
                gte_stsxy3c(&xy[0]);
                for (j = 0; j < 4; j += 2)
                {
                    if (xy[j].x > 400)
                    {
                        break;
                    }
                    if (xy[j].x < -400)
                    {
                        break;
                    }
                    if (xy[j].y > 300)
                    {
                        break;
                    }
                    if (xy[j].y < -300)
                    {
                        break;
                    }
                }
                if (j >= 4)
                {
                    break;
                }
                y += 22;
                i++;
            }
        }
        gte_avsz3();
    }
    gte_stszotz(&z);

    s32 angle = ratan2(xy[0].x - xy[2].x, xy[0].y - xy[2].y);
    func_80045694((MATRIX*)&rot, 0, 0, 990 - angle);
    width.Set(0, 0x1000, 0);
    Turn(&width, &rot);
    s32 dx = width.x * 2 >> 12;
    s32 dy = width.y * 2 >> 12;
    xy[1].x += dx;
    xy[1].y += dy;
    xy[3].x += dx;
    xy[3].y += dy;

    OrderTable* table = GetPrimTable();
    FlatPoly* poly = &polys[table->buffer & 1];
    poly->SetXY(xy);
    AddPrim(table, poly, z << 2, offset);
    AddPrim(GetPrimTable(), &modes[GetPrimTable()->buffer & 1], z << 2, offset);
}

Laser::Laser(Task* parent, s32 id, u8* found) : Task(parent, id, 2)
{
    this->found = found;
    polys[0].SetSemiTrans();
    polys[0].SetRGB(8, 128, 8);
    polys[1] = polys[0];
    for (s32 i = 0; i < 2; i++)
    {
        setDrawTPage(&modes[i], 0, 1, getTPage(0, 1, 512, 0));
    }
    view = -1;
    if (D_800CA2E4->func_80067B58() == 0)
    {
        view = 0;
    }
    index = -1;
    wait = 0;
}

void Laser::Check()
{
    Vec3 player = D_800CA2E4->unk260->pos;

    if (D_800E7D48[index].isSide)
    {
        if (D_800E7D48[index].y > -800 &&
            (player.z - D_800E7D48[index].z >= 0 ? player.z - D_800E7D48[index].z
                                                 : D_800E7D48[index].z - player.z) < 50)
        {
            *found = 1;
        }
    }
    else
    {
        s16 distance = (player.x - D_800E7D48[index].x >= 0 ? player.x - D_800E7D48[index].x
                                                            : D_800E7D48[index].x - player.x) +
                       (player.z - D_800E7D48[index].z >= 0 ? player.z - D_800E7D48[index].z
                                                            : D_800E7D48[index].z - player.z);

        if (distance * distance < 10000)
        {
            *found = 1;
        }
    }
}

s32 Laser::Update()
{
    if (*found)
    {
        return 2;
    }
    if (--wait < 0)
    {
        wait = 3;
        index++;
        if (D_800E7D48[index].isSide < 0)
        {
            index = 0;
        }
    }
    pos.x = D_800E7D48[index].x;
    pos.y = D_800E7D48[index].y;
    pos.z = D_800E7D48[index].z;
    Check();
    DrawBeam();
    return 0;
}

inline void LoadVertex2(s32 xy, s32 z)
{
    gte_ldVXY2(xy);
    gte_ldVZ2(z);
}

inline void LoadVertex1(s32 xy, s32 z)
{
    gte_ldVXY1(xy);
    gte_ldVZ1(z);
}

inline void LoadVertex0(s32 xy, s32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}
