#include "gl_08/rope.h"

inline void Subtract(SVec* v, const ShortPos* a, const Vec3* b)
{
    s32 x = a->x - b->x;
    s32 y = a->y - b->y;
    s32 z = a->z - b->z;

    v->Set(x, y, z);
}

inline void Subtract(SVec* v, const ShortPos* a, const ShortPos* b)
{
    s32 x = a->x - b->x;
    s32 y = a->y - b->y;
    s32 z = a->z - b->z;

    v->Set(x, y, z);
}

/* The player hangs on a rope */
void func_800DD4A0(Player* player)
{
    FloorHit hit;
    s32 canDrop = 0;
    s32 step = player->step;

    func_80087980(1, "ROPE MOTION = %d\n", player->action);
    switch (player->step)
    {
    case 0:
    {
        Vec3* pos;
        s32 i;

        player->unk3C = 100;
        if (player->collider.GetOwner() != player->nextArea)
        {
            func_800568A8(player, player->nextArea);
            player->collider.SetOwner(player->nextArea);
        }
        player->rot.vy = player->nextAngle;
        pos = &player->pos;
        pos->Set(D_800CA2E4->func_800646FC(player->collider.GetOwner(), player->routeStart));
        player->routeIndex = 0;
        for (i = 0; player->route[i] != -1; i++)
        {
            if (player->route[i] == player->routeStart)
            {
                player->routeIndex = i;
                break;
            }
        }
        player->step = 3;
        player->unk1D4 |= 0x80;
    }
    case 1:
    case 2:
    case 3:
    {
        s32 dir;
        Vec3 pos;

        D_800CA40C->func_800694E4(8);
        D_800CA40C->func_800694E4(7);
        if (D_800CA40C->func_800694E4(2))
        {
            dir = 1;
        }
        else if (D_800CA40C->func_800694E4(3))
        {
            dir = 2;
        }
        else
        {
            dir = 0;
        }
        pos = player->pos;
        pos.y += player->collider.GetBottom();
        if (D_800CB61C->func_800769B0(player->collider.GetOwner(), &pos, 0x7FFF, &hit) && hit.pos.y < 200)
        {
            canDrop = 1;
            D_800CA2E4->unk390 = 1;
        }
        if (D_800CA40C->func_800694C0(10))
        {
            if (canDrop)
            {
                player->pos.y = hit.pos.y;
                player->nextPos = hit.pos;
                player->action = 45;
                player->step = 4;
            }
        }
        else
        {
            func_800DD838(player, dir);
        }
        break;
    }
    case 4:
        player->step = 5;
        player->unk1D4 &= ~0x80;
    case 5:
        if (player->unk1E0 == 0)
        {
            player->unk1D0 = 3;
            player->action = 0;
            player->unk3C = 0;
            player->step = 0;
            player->time = 0;
            player->unk1E0 = 0;
            player->unk2A4 = 0;
            player->unk2AC = -1;
            func_80078C98(&player->collider.unk30);
            player->unk1D4 &= ~0x20000;
            player->unk1D4 &= ~0x40000;
            player->unk274 = 0;
        }
        break;
    }
    player->time++;
    if (step != player->step)
    {
        player->time = 0;
    }
}

/* Moves the player to the next (1) or the previous (2) point of the rope */
s32 func_800DD838(Player* player, s32 dir)
{
    s32 from;
    s32 to;
    s32 speed;

    if (dir == 1)
    {
        player->action = 44;
        from = player->routeIndex;
        to = from + 1;
        if (player->route[to] == -1)
        {
            speed = 0;
        }
        else
        {
            speed = D_800CD788;
        }
    }
    else if (dir == 2)
    {
        player->action = 44;
        s32 index = player->routeIndex;

        from = index + 1;
        to = index;
        if (player->route[from] == -1)
        {
            from = to;
            to--;
            if (to < 0)
            {
                speed = 0;
            }
            else
            {
                speed = D_800CD788;
            }
        }
        else
        {
            speed = D_800CD788;
        }
    }
    else
    {
        player->action = 43;
        speed = 0;
        to = 0;
        from = 0;
    }
    if (speed != 0)
    {
        Vec3* pos;
        SVec v;
        ShortPos* a;
        ShortPos* b;
        s32 dx;
        s32 dz;
        s32 length;

        if (player->unk180->unk0A == 1)
        {
            speed >>= 1;
        }
        a = D_800CA2E4->func_800646FC(player->collider.GetOwner(), player->route[from]);
        b = D_800CA2E4->func_800646FC(player->collider.GetOwner(), player->route[to]);
        pos = &player->pos;
        Subtract(&v, b, pos);
        if (v.vx * v.vx + v.vy * v.vy + v.vz * v.vz < 0x4000)
        {
            Subtract(&v, b, a);
        }
        func_800702C4(&v);
        v.vx = v.vx * speed >> 12;
        v.vy = v.vy * speed >> 12;
        v.vz = v.vz * speed >> 12;
        pos->x += v.vx;
        pos->y += v.vy;
        pos->z += v.vz;
        length = func_8008F8C8(a, b);
        dx = pos->x - a->x;
        dz = pos->z - a->z;
        if (dx * dx + dz * dz >= length)
        {
            if (dir == 1)
            {
                player->routeIndex++;
                if (player->route[player->routeIndex + 1] == -1)
                {
                    player->routeIndex--;
                }
            }
            else if (dir == 2)
            {
                player->routeIndex--;
                if (player->routeIndex < 0)
                {
                    player->routeIndex = 0;
                }
            }
            player->pos.Set(b);
        }
    }
    return speed;
}
