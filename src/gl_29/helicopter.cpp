#include "gl_29/helicopter.h"
#include "gl_29/state.h"
#include "main/enemy.h"
#include "gl_20/flash.h"
#include "main/event_screen.h"
#include "gte_ext.h"
#include "gl_29/gunner.h"
#include "gl_29/panel.h"
#include "gl_29/screen_flash.h"

extern "C" void func_8002F5D0(s32 r, s32 g, s32 b);

/* From -range to range */
#define SPREAD(range) ((rand() - 0x3FFF) % (range))

/* Limits of the distance and the speed when it attacks */
s16 D_800E9A50[2][8] = {
    { 2800, 10000, 400, 3000, 0x1000, 0x1000, 0x400, 0x4C0 },
    { 2800, 8000, 400, 3000, 0x1000, 0x1000, 0x400, 0x100 },
};

PrimXY D_800E9A70[Target::PARTS][4] = {
    { { -260, -260 }, { 260, -260 }, { -260, 260 }, { 260, 260 } },
    { { -270, -270 }, { 270, -270 }, { -270, 270 }, { 270, 270 } },
    { { -160, -160 }, { 160, -160 }, { -160, 160 }, { 160, 160 } },
};

s16 D_800E9AA0[Target::PARTS][3] = { { 0, 0, 900 }, { 0, 0, 400 }, { 0, 0, -100 } };

inline void LoadVertex0(s32 xy, s32 z);
inline void LoadVertex1(s32 xy, s32 z);
inline void LoadVertex2(s32 xy, s32 z);

inline void CopyVec(Vec3* to, const Vec3* from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

inline void SetBox(FlatPoly* poly, s32 left, s32 top, s32 right, s32 bottom)
{
    poly->xy0.Set(left, top);
    poly->xy1.Set(right, top);
    poly->xy2.Set(left, bottom);
    poly->xy3.Set(right, bottom);
}

inline void SetPicture(QuadPoly* poly, s32 left, s32 top, s32 right, s32 bottom)
{
    poly->uv0.u = left;
    poly->uv0.v = top;
    poly->uv1.u = right;
    poly->uv1.v = top;
    poly->uv2.u = left;
    poly->uv2.v = bottom;
    poly->uv3.u = right;
    poly->uv3.v = bottom;
}

inline s32 GetRight(Texture* t) { return t->info->GetWidth() * 4 - 1; }

inline s32 GetBottom(Texture* t) { return t->info->GetHeight() - 1; }

inline void Create(Ref<Model>& model) { model = new Model; }

Helicopter::Helicopter(Task* parent, s32 id, Vec3* newPos, s32 newState, s32 newNo) : Task(parent, id, 2)
{
    no = newNo;
    D_800E9920[newNo].alive = 1;
    Create(models[0]);
    Create(models[1]);
    Create(models[2]);
    Create(models[3]);
    models[0]->func_8004F2E0(D_800CB61C->models[7]);
    models[1]->func_8004F2E0(models[0]);
    models[2]->func_8004F2E0(models[0]);
    models[3]->func_8004F2E0(models[0]);

    Ref<ModelNode> node;
    node = new ModelNode;
    node->model = models[0];
    D_800C8004->nodes.Add(&node->link);
    GetObjects()->func_80032024(&objects[0]);
    GetObjects()->func_80032024(&objects[1]);
    GetObjects()->func_80032024(&objects[2]);
    GetObjects()->func_80032024(&objects[3]);
    GetObjects()->func_80032024(&objects[4]);
    GetObjects()->func_80032024(&objects[5]);
    GetObjects()->func_80032024(&objects[6]);
    objects[0].node = node;
    objects[1].node = node;
    objects[2].node = node;
    objects[3].node = node;
    objects[4].node = node;
    objects[5].node = node;
    objects[6].node = node;
    objects[0].model = models[0];
    objects[1].model = models[0];
    objects[2].model = models[0];
    objects[3].model = models[3];
    objects[4].model = models[3];
    objects[5].model = models[1];
    objects[6].model = models[2];
    objects[0].resource.func_80031C04(D_800C7664, 0x14520000);
    objects[1].resource.func_80031C04(D_800C7664, 0x14520001);
    objects[2].resource.func_80031C04(D_800C7664, 0x14520002);
    objects[3].resource.func_80031C04(D_800C7664, 0x14520003);
    objects[4].resource.func_80031C04(D_800C7664, 0x14520004);
    objects[5].resource.func_80031C04(D_800C7664, 0x14520005);
    objects[6].resource.func_80031C04(D_800C7664, 0x14520007);
    yaw = pitch = bank = roll = 0;
    state = newState;
    time = 0;
    rollAngle = 0;
    smokeTime = 0;
    burnTime = 0;
    unk190 = 0;
    damage = 0;
    CopyVec(&pos, newPos);
    rot.Set(0, 0, 0);
    Reset();
    SetMark();
    frames = 0;
}

Helicopter::~Helicopter()
{
    D_800E9920[no].alive = 0;
    if (D_800E9A24->time != 0)
    {
        s32 count = D_800C5640->func_8001CD34(0x32000002);

        D_800C5640->func_8001CDEC(0x32000002, count + 1);
        D_800CA2E4->func_80064800(1);
    }
}

inline void MoveDot(Vec3* dot, s16 angle, s32 distance)
{
    dot->x += Sin(angle) * distance >> 12;
    dot->z += Cos(angle) * distance >> 12;
}

/* Fires at the player */
inline void Shoot(Helicopter* self)
{
    if (self->pos.z > -2800)
    {
        if (self->time % 6 == 0)
        {
            D_800E9AB8->time = 2;
        }
        if (self->time % 2 == 0)
        {
            D_800C8978->func_80040210(3);
            D_800E9A24->time -= 30;
            if (D_800E9A24->time < 0)
            {
                D_800E9A24->time = 0;
            }
            s32 count = D_800C5640->func_8001CD34(0x32000006);

            D_800C5640->func_8001CDEC(0x32000006, count + 1);
        }
        if (self->time % 5 == 0)
        {
            new Flash(self->GetParent(), self->GetId(), &self->target, 7);
        }
        if (self->time % 3 == 0)
        {
            D_800CA2E4->func_80064050(0x26B);
            D_800E9AC8++;
        }
    }
}


s32 Helicopter::Update()
{
    Vec3 next;

    if (D_800E9920[no].hit != 0)
    {
        damage += D_800E9920[no].hit;
    }
    if (state != eCrash && state != eEscape && D_800E9A24->time == 0)
    {
        state = eEscape;
        time = 0;
    }
    switch (state)
    {
    case eFlyRight:
        if (time == 0)
        {
            goal = rand() & 0x7F;
        }
        yaw += 6;
        if (bank < 0x200)
        {
            bank += 50;
        }
        else
        {
            bank = 0x200;
        }
        MoveDot(&pos, yaw, 100);
        time++;
        if (yaw >= goal + 0x4A0)
        {
            state = eTurnRight;
            time = 0;
        }
        break;
    case eTurnRight:
        if (time == 0)
        {
            goal = (ratan2(pos.x, pos.z - 2000) + 0x800) & 0xFFF;
            step = goal - yaw;
            step /= 30;
            hits = 0;
            speed = yaw;
        }
        if (pitch > -0x180)
        {
            pitch -= 12;
        }
        else
        {
            pitch = -0x180;
        }
        if (bank > 0)
        {
            bank -= 20;
        }
        else
        {
            bank = 0;
        }
        MoveDot(&pos, yaw, 100);
        if (++time >= 30)
        {
            state = eAttackRight;
            time = 0;
        }
        else
        {
            yaw += step;
        }
        break;
    case eAttackRight:
        if (time == 0)
        {
            goal = 0;
            speed = 0;
        }
        if (D_800E9920[no].hit != 0)
        {
            hits++;
        }
        if (hits < 5)
        {
            Shoot(this);
            if (bank > 0)
            {
                bank -= 22;
            }
            else
            {
                bank = 0;
            }
            if (pos.y < -2999)
            {
                speed += 4;
            }
            else
            {
                speed -= speed / 3;
            }
        }
        else
        {
            speed -= speed / 3;
        }
        if (pitch > -0x180)
        {
            pitch -= 11;
            MoveDot(&pos, yaw, 80);
        }
        else
        {
            pitch = -0x180;
            MoveDot(&pos, yaw, goal + 80);
        }
        pos.y += speed;
        if (goal < 100)
        {
            goal += 5;
        }
        if (++time > 120)
        {
            state = eLeaveRight;
            time = 0;
        }
        break;
    case eLeaveRight:
        if (pitch < 0)
        {
            pitch += 10;
        }
        else
        {
            pitch = 0;
        }
        if (pos.y > -8000)
        {
            pos.y -= 30;
        }
        yaw = (yaw & 0xFFF) - 6;
        if (yaw < 0)
        {
            yaw = 0;
            state = eCrossRight;
            time = 0;
        }
        MoveDot(&pos, yaw, 80);
        time++;
        break;
    case eWaitRight:
        if (time == 0)
        {
            time = 90;
        }
        if (--time == 0)
        {
            state = eCrossRight;
            time = 0;
        }
        break;
    case eWaitLeft:
        if (time == 0)
        {
            time = 90;
        }
        if (--time == 0)
        {
            state = eCrossLeft;
            time = 0;
        }
        break;
    case eCrossRight:
        goal = 10000;
        step = goal - pos.x;
        if (abs(step) < 60)
        {
            pos.x = goal;
        }
        else
        {
            if (step < 0)
            {
                pos.x -= 60;
            }
            else
            {
                pos.x = pos.x + 60;
            }
        }
        if (bank > -0x200)
        {
            bank -= 20;
        }
        else
        {
            bank = -0x200;
        }
        time++;
        next = pos;
        MoveDot(&next, yaw, 120);
        if (next.z < 0)
        {
            MoveDot(&pos, yaw, 120);
        }
        else if (pos.x == goal)
        {
            state = eCircle;
            time = 0;
        }
        break;
    case eCircle:
        if (time == 0)
        {
            goal = 0;
        }
        pos.x = Sin(-time * 0x1000 / 600 + 0x400) * 8000 / 4096;
        pos.z = Sin(-time * 0x1000 / 600) * 12000 / 4096;
        pos.x += 2000;
        if (goal < 0x100)
        {
            goal += 8;
        }
        yaw = time * 0x1000 / 600 & 0xFFF;
        if (bank > -0x200)
        {
            bank -= 50;
        }
        else
        {
            bank = -0x200;
        }
        time--;
        yaw &= 0xFFF;
        if (yaw > 0xA00 && yaw < 0xA80)
        {
            state = eTurnLeft;
            time = 0;
        }
        break;
    case eTurnLeft:
        if (time == 0)
        {
            goal = (ratan2(pos.x - 200, pos.z) + 0x800) & 0xFFF;
            step = goal - yaw;
            step /= 30;
            hits = 0;
            speed = yaw;
        }
        if (pitch > -0x180)
        {
            pitch -= 12;
        }
        else
        {
            pitch = -0x180;
        }
        if (bank < 0)
        {
            bank += 20;
        }
        else
        {
            bank = 0;
        }
        MoveDot(&pos, yaw, 100);
        if (++time >= 30)
        {
            state = eAttackLeft;
            time = 0;
        }
        else
        {
            yaw += step;
        }
        break;
    case eAttackLeft:
        if (time == 0)
        {
            goal = 0;
            speed = 0;
        }
        if (D_800E9920[no].hit != 0)
        {
            hits++;
        }
        if (hits < 5)
        {
            Shoot(this);
            if (bank < 0)
            {
                bank += 22;
            }
            else
            {
                bank = 0;
            }
            if (pos.y < -2999)
            {
                speed += 4;
            }
            else
            {
                speed -= speed / 3;
            }
        }
        else
        {
            speed -= speed / 3;
        }
        if (pitch > -0x180)
        {
            pitch -= 11;
            MoveDot(&pos, yaw, 80);
        }
        else
        {
            pitch = -0x180;
            MoveDot(&pos, yaw, goal + 80);
        }
        pos.y += speed;
        if (goal < 100)
        {
            goal += 5;
        }
        if (++time > 120)
        {
            state = eLeaveLeft;
            time = 0;
        }
        break;
    case eLeaveLeft:
        if (pitch < 0)
        {
            pitch += 10;
        }
        else
        {
            pitch = 0;
        }
        if (pos.y > -8000)
        {
            pos.y -= 30;
        }
        yaw = (yaw & 0xFFF) + 6;
        if (yaw > 0x1000)
        {
            yaw = 0;
            state = eCrossLeft;
            time = 0;
        }
        MoveDot(&pos, yaw, 80);
        time++;
        break;
    case eCrossLeft:
        goal = -10000;
        step = goal - pos.x;
        if (abs(step) < 60)
        {
            pos.x = goal;
        }
        else
        {
            if (step < 0)
            {
                pos.x -= 60;
            }
            else
            {
                pos.x = pos.x + 60;
            }
        }
        if (bank < 0x200)
        {
            bank += 20;
        }
        else
        {
            bank = 0x200;
        }
        time++;
        next = pos;
        MoveDot(&next, yaw, 120);
        if (next.z < 0)
        {
            MoveDot(&pos, yaw, 120);
        }
        else if (pos.x == goal)
        {
            state = eFlyRight;
            time = 0;
        }
        break;
    case eCrash:
        if (time == 0)
        {
            burnTime = 1;
            rollAngle = 0xF000;
            goal = 0;
        }
        pos.y += goal;
        goal += 8;
        if (goal > 100)
        {
            goal = 100;
        }
        if (pitch > -0x200)
        {
            pitch -= 15;
        }
        else
        {
            pitch = -0x200;
        }
        MoveDot(&pos, yaw, 120);
        if (burnTime == 1)
        {
            burnTime = rand() % 3 + 5;
            s32 x = rand() - 0x3FFF;
            x %= 380;
            s32 y = rand() - 0x3FFF;
            y %= 380;
            s32 z = rand() - 0x3FFF;
            z %= 380;
            Vec3 p;
            p.Set(pos.x + x, pos.y + y, pos.z + z);
            MoveDot(&p, yaw, 1200);
            p.y += 600;
            new Effect(GetParent(), 45, 0, GetId(), 7, 0, p);
        }
        burnTime--;
        if (pos.y > -2000)
        {
            new Effect(GetParent(), 46, 0, GetId(), 7, 0, pos);
            new Effect(GetParent(), 47, 0, GetId(), 7, 0, pos);
            new Effect(GetParent(), 48, 0, GetId(), 7, 60, pos);
            return 1;
        }
        time++;
        break;
    case eEscape:
        if (time == 0)
        {
            goal = 0;
            isLeft = 0;
            if (pos.x < 0)
            {
                isLeft = 1;
            }
            s32 angle = yaw;
            if (angle & 0x800)
            {
                angle |= 0xFFFF000;
            }
            if (abs(angle) < 0x400)
            {
                isBack = 0;
            }
            else
            {
                isBack = 1;
            }
            escapeSpeed = 100;
        }
        if (yaw & 0x800)
        {
            yaw |= 0xFFFF000;
        }
        if (isBack)
        {
            if (yaw != -0x800)
            {
                if (yaw < 0)
                {
                    yaw += (-0x800 - yaw) / 8;
                    if (yaw < -0x800)
                    {
                        yaw = -0x800;
                    }
                }
                else
                {
                    yaw += (0x800 - yaw) / 8;
                    if (yaw > 0x800)
                    {
                        yaw = 0x800;
                    }
                }
            }
        }
        else
        {
            yaw += -yaw / 8;
        }
        if (isLeft)
        {
            if (isBack)
            {
                if (bank < 0x180)
                {
                    bank += 20;
                }
                else
                {
                    bank = 0x180;
                }
            }
            else
            {
                if (bank > -0x180)
                {
                    bank -= 20;
                }
                else
                {
                    bank = -0x180;
                }
            }
            MoveDot(&pos, 0xC00, 100 - escapeSpeed);
            if (pos.x < -FAR)
            {
                pos.x = -FAR;
            }
        }
        else
        {
            if (isBack)
            {
                if (bank > -0x180)
                {
                    bank -= 20;
                }
                else
                {
                    bank = -0x180;
                }
            }
            else
            {
                if (bank < 0x180)
                {
                    bank += 20;
                }
                else
                {
                    bank = 0x180;
                }
            }
            MoveDot(&pos, 0x400, 100 - escapeSpeed);
            if (pos.x > FAR)
            {
                pos.x = FAR;
            }
        }
        if (pitch < 0)
        {
            pitch += 3;
        }
        else
        {
            pitch = 0;
        }
        pos.y -= 10;
        MoveDot(&pos, yaw, escapeSpeed);
        if (escapeSpeed > 0)
        {
            escapeSpeed -= 4;
        }
        time++;
        break;
    }

    s32 volume = 0x1100 - (pos.y + 3000) * 512 / -5000;
    if (volume < 0x200)
    {
        volume = 0x200;
    }
    if (volume > 0x2000)
    {
        volume = 0x2000;
    }
    D_800E9920[no].volume = volume;

    s16 left;
    s16 right;
    D_800CA2E4->func_8005A364(7, &pos, 0x1000, &left, &right, 0, (s32)D_800E9A50[0]);
    D_800E9920[no].left = left;
    D_800E9920[no].right = right;
    D_800CA2E4->func_8005A364(7, &pos, 0x1000, &left, &right, 0, (s32)D_800E9A50[1]);
    D_800E9920[no].unk68[0] = left;
    D_800E9920[no].unk68[1] = right;

    Matrix m;
    func_80045694(&m, rot.vx, rot.vy, rot.vz);
    m.SetTrans(pos.x, pos.y, pos.z);
    func_8004602C(&m, yaw);
    func_8004607C(&m, pitch);
    func_80045FDC(&m, bank + roll);
    func_80045E88(&m, 0, 300, 1700);
    target.Set(m.t[0], m.t[1], m.t[2]);

    if (rollAngle != 0)
    {
        rollAngle -= 0x100;
    }
    if (state == eCrash)
    {
        roll = Sin(rollAngle) / ((0x1800 - rollAngle) / 768 + 8);
    }
    else
    {
        roll = Sin(rollAngle) / 8;
    }
    if (damage > DAMAGED && smokeTime == 0)
    {
        if (rollAngle == 0)
        {
            rollAngle = 0x1800;
        }
        smokeTime = 1;
    }
    else if (damage > DESTROYED && state != eCrash && state != eEscape)
    {
        state = eCrash;
        time = 0;
    }
    if (pos.z > -FAR && (u16)pos.x != FAR && smokeTime != 0)
    {
        if (smokeTime == 1)
        {
            s32 wait = (rand() & 1) + 6;
            s32 energy = (DESTROYED - damage) * 2;
            smokeTime = wait * energy / 400 + 2;
            Matrix m;
            func_80045694(&m, rot.vx, rot.vy, rot.vz);
            m.SetTrans(pos.x, pos.y, pos.z);
            func_8004602C(&m, yaw);
            func_8004607C(&m, pitch);
            func_80045FDC(&m, bank + roll);
            s32 x = rand() - 0x3FFF;
            x %= 340;
            s32 y = rand() - 0x3FFF;
            y %= 340;
            func_80045E88(&m, x, y, SPREAD(200) + 800);
            next.Set(m.t[0], m.t[1], m.t[2]);
            new Effect(GetParent(), 44, 0, GetId(), 7, 0, next);
        }
        smokeTime--;
    }

    func_80045694(&models[0]->local, rot.vx, rot.vy, rot.vz);
    models[0]->local.SetTrans(pos.x, pos.y, pos.z);
    func_8004602C(&models[0]->local, yaw);
    func_8004607C(&models[0]->local, pitch);
    func_80045FDC(&models[0]->local, bank + roll);
    func_80045694(&models[1]->local, 0, frames * 320, 0);
    models[1]->local.SetTrans(0, -240, 624);
    func_80045694(&models[2]->local, -frames * 640, 0, 0);
    models[2]->local.SetTrans(100, -410, -1456);
    func_80045694(&models[3]->local, 0, 0, 0);
    models[3]->local.SetTrans(0, 298, 1240);
    if (pos.z <= -FAR || (u16)pos.x == FAR)
    {
        objects[0].Hide();
        objects[1].Hide();
        objects[2].Hide();
        objects[3].Hide();
        objects[4].Hide();
        objects[5].Hide();
        objects[6].Hide();
        for (s32 i = 0; i < Target::PARTS; i++)
        {
            for (s32 j = 0; j < 4; j++)
            {
                D_800E9920[no].boxes[i][j].x = 0xFF;
            }
        }
    }
    else
    {
        objects[0].Show();
        objects[1].Show();
        objects[2].Show();
        objects[3].Show();
        objects[4].Show();
        objects[5].Show();
        objects[6].Show();
        DrawDot();
        DrawMark();
    }
    frames++;
    return 0;
}

void Helicopter::DrawDot()
{
    s32 distance = SquareRoot0((pos.x - 200) * (pos.x - 200) + (pos.z + 2800) * (pos.z + 2800));

    D_800E9920[no].distance = distance;
    if (D_800E9920[no].distance < 9500 && D_800E9920[no].lastDistance >= 9500 && D_800E9A24->time != 0)
    {
        D_800CA2E4->func_80064050(0x269);
    }
    D_800E9920[no].lastDistance = D_800E9920[no].distance;

    distance = distance * 26 / 30000;
    if (distance < 27)
    {
        Vec3 dot;

        if (distance >= 14)
        {
            color.Set(255, 255, 0);
        }
        else
        {
            color.Set(255, 60, 50);
        }
        s32 angle = ratan2(pos.x - 200, pos.z + 2800) - 0x800;
        s32 turn = D_800E99F8 - angle;
        dot.Set(0, 0, 0);
        MoveDot(&dot, turn, distance);
        s32 x = dot.x;
        s32 z = dot.z;
        FlatPoly* poly = &dots[GetPrimTable()->buffer & 1];
        poly->SetRGB(color.r, color.g, color.b);
        SetBox(poly, x - 1, z + 86, x + 1, z + 88);
        poly->Add(GetPrimTable()->GetTag(0));
    }
}

void Helicopter::SetMark()
{
    s8 u, v;
    Texture texture;

    texture.func_8002F074(D_800C765C, 0x28020008);
    s32 tpage = texture.info->tpage;
    s32 newClut = texture.info->clut;
    clut = newClut;
    s32 left = texture.info->u;
    s32 top = texture.info->v;
    u = left;
    v = top;
    s32 w = GetRight(&texture);
    s16 right = u + w;
    if (right >= 0x100)
    {
        right--;
    }
    s32 h = texture.info->GetHeight() - 1;
    s16 bottom = v + h;
    if (bottom >= 0x100)
    {
        bottom--;
    }
    s8 u1 = right;
    s8 v1 = bottom;
    SetPicture(&marks[0], u, v, u1, v1);
    marks[0].SetTPage(tpage);
    marks[0].SetSemiTrans();
    marks[0].SetClut(newClut);
    marks[0].SetRGB(0x80, 0x80, 0x80);
    marks[1] = marks[0];
    blink = 0;
}

inline void StoreXY3(PrimXY* xy) { gte_stsxy3c(xy); }

inline void Rotate(Vec3* v, Matrix* m)
{
    Rotation r = *(Rotation*)m;

    func_80070270((VECTOR*)v, (MATRIX*)&r, (VECTOR*)v);
}

inline Vec3* GetTrans(Matrix* m) { return (Vec3*)m->t; }

inline void AddVec(Vec3& to, const Vec3& v)
{
    to.x += v.x;
    to.y += v.y;
    to.z += v.z;
}

inline s32 Pack(PrimXY* p) { return (u16)p->x | p->y << 16; }

void Helicopter::DrawMark()
{
    QuadPoly* poly = &marks[GetPrimTable()->buffer & 1];
    Matrix m;
    Matrix base;
    Vec3 v;

    func_80045694(&m, rot.vx, rot.vy, rot.vz);
    m.SetTrans(pos.x, pos.y, pos.z);
    func_8004602C(&m, yaw);
    func_8004607C(&m, pitch);
    func_80045FDC(&m, bank + roll);
    base.Copy(&m);

    v.Set(0, 0, 880);
    Rotate(&v, &m);
    AddVec(v, *GetTrans(&m));
    D_800E9920[no].pos[0] = v;
    v.Set(0, 0, 400);
    Rotate(&v, &m);
    AddVec(v, *GetTrans(&m));
    D_800E9920[no].pos[1] = v;
    v.Set(0, 0, -100);
    Rotate(&v, &m);
    AddVec(v, *GetTrans(&m));
    D_800E9920[no].pos[2] = v;

    PrimXY xy[8];
    Matrix part;
    s32 otz;

    D_800CA2E4->func_80059BC0(7, 0, &m, 0, 0, 1);
    LoadVertex0(0, 600);
    LoadVertex1(0, 600);
    LoadVertex2(0, 600);
    gte_rtpt();
    gte_stsxy3c(&xy[0]);
    gte_avsz3();
    gte_stszotz(&otz);
    gte_stsxy3c(&xy[0]);

    s16 x = xy[0].x;
    s16 y = xy[0].y;
    if (abs(xy[0].x) < 36 && xy[0].y < 13 && xy[0].y >= -35)
    {
        blink++;
        poly->SetClut(clut + ((blink << 5) & 0x40));
    }
    else
    {
        poly->SetClut(clut);
    }
    poly->xy0.Set(x - 20, y - 16);
    poly->xy1.Set(x + 20, y - 16);
    poly->xy2.Set(x - 20, y + 16);
    poly->xy3.Set(x + 20, y + 16);
    AddQuad(GetPrimTable(), poly, 150, 0);

    for (s32 i = 0; i < Target::PARTS; i++)
    {
        part.Copy(&base);
        func_80045E88(&part, D_800E9AA0[i][0], D_800E9AA0[i][1], D_800E9AA0[i][2]);
        D_800CA2E4->func_80059BC0(7, 0, &part, 0, 0, 1);
        func_8002F5D0(0, 0, 0);
        PrimXY* corners = D_800E9A70[i];
        LoadVertex0(Pack(&corners[0]), 0);
        gte_rtpt();
        StoreXY3(&D_800E9920[no].boxes[i][0]);
        LoadVertex0(Pack(&corners[1]), 0);
        LoadVertex1(Pack(&corners[2]), 0);
        LoadVertex2(Pack(&corners[3]), 0);
        gte_rtpt_b();
        StoreXY3(&D_800E9920[no].boxes[i][1]);
    }
}

void Helicopter::Reset()
{
    color.Set(255, 255, 0);
    unk1D0 = 0;
    unk1D2 = 0;
}

inline void LoadVertex0(s32 xy, s32 z)
{
    gte_ldVXY0(xy);
    gte_ldVZ0(z);
}

inline void LoadVertex1(s32 xy, s32 z)
{
    gte_ldVXY1(xy);
    gte_ldVZ1(z);
}

inline void LoadVertex2(s32 xy, s32 z)
{
    gte_ldVXY2(xy);
    gte_ldVZ2(z);
}

inline s32 TextureInfo::GetWidth() { return w; }

inline s32 TextureInfo::GetHeight() { return h; }

/* Not matching yet (tools/nonmatching.py) */
INCLUDE_ASM("../asm/gl_29/nonmatchings/gl_29/helicopter", DrawMark__10Helicopter);
