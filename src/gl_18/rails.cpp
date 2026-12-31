#include "gl_18/rails.h"
#include "main/event_screen.h"
#include "gte_ext.h"

static s32 D_800E7098; /* the picture of the standing train is loaded */

inline void LoadVertex(s32 xy, s32 z);
inline s32 PackXY(s16 x, s16 y) { return (u16)x | y << 16; }

Rails::Rails(Task* parent, s32 id, s32 flag) : Task(parent, id, 2)
{
    this->flag = flag;

    Texture texture;
    if (D_800C5640->func_8001CD64(this->flag) == 0)
    {
        D_800E7098 = 0;
        texture.Load(0x10220003);
    }
    else
    {
        D_800E7098 = 1;
        texture.Load(0x10220004);
    }
    for (s32 i = 0; i < PARTS; i++)
    {
        func_800A3B68(&texture, polys[i], 0x1FE0, 1, 1, 0, 0);
    }
    corners[0].x = 0;
    corners[0].y = -320;
    corners[1].x = LENGTH;
    corners[1].y = -320;
    corners[2].x = 0;
    corners[2].y = 320;
    corners[3].x = LENGTH;
    corners[3].y = 320;
    pos.x = -1550;
    pos.y = -800;
    startZ = pos.z = -2240;
}

void Rails::Show()
{
    PrimXY xy[4];
    Matrix m;
    Vec3 p = pos;

    for (s32 i = 0; i < PARTS; i++)
    {
        p.z += i * LENGTH;
        func_80045694(&m, 0, 0x400, 0);
        m.SetTrans(p.x, p.y, p.z);
        SetView(&D_800C8004->view);
        func_8004DF6C(&D_800C8004->view, p);
        func_8002FBF8(&m);
        for (s32 j = 0; j < 4; j++)
        {
            LoadVertex(PackXY(corners[j].x, corners[j].y), 0);
            gte_rtpt();
            gte_stsxy0(&xy[j]);
        }
        QuadPoly* poly = &polys[i][D_800C8004->back.buffer & 1];
        poly->SetXY(xy);
        poly->Add(D_800C74D4->world->back.GetTag(0));
    }
}

s32 Rails::Update()
{
    if (D_800C5640->func_8001CD64(flag) == 1 && D_800E7098 == 0)
    {
        D_800E7098 = 1;

        Texture texture;
        texture.Load(0x10220004);
        for (s32 i = 0; i < PARTS; i++)
        {
            func_800A3B68(&texture, polys[i], 0x1FE0, 1, 1, 0, 0);
        }
    }
    if (D_800C5640->func_8001CD64(flag) == 0)
    {
        pos.z -= SPEED;
        if (pos.z <= startZ - LENGTH)
        {
            pos.z = startZ;
        }
    }
    Show();
    return 0;
}

inline void LoadVertex(s32 xy, s32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}
