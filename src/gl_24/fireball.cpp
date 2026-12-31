#include "gl_24/fireball.h"
#include "main/enemy.h"

FloorHeight D_800E9440[] = {
    { 8, -3080, 3080, -803, -803 },
    { 9, 800, 3080, -803, -803 },
    { 9, 550, 800, -903, -803 },
    { 9, -550, 550, -1003, -1003 },
    { 9, -800, -550, -903, -803 },
    { 9, -3080, -800, -803, -803 },
    { 10, 2200, 3080, -803, -803 },
    { 10, 1900, 2200, -903, -803 },
    { 10, 1500, 1900, -1003, -1003 },
    { 10, 1200, 1500, -903, -803 },
    { 10, -1200, 1200, -803, -803 },
    { 10, -1500, -1200, -903, -803 },
    { 10, -1900, -1500, -1003, -1003 },
    { 10, -2200, -1900, -903, -803 },
    { 10, -3080, -2200, -803, -803 },
    { 11, -3080, 3080, -803, -803 },
    { 12, -3080, 3080, -803, -803 },
    { 17, -3080, 3080, -803, -803 },
    { 18, -3080, 3080, -803, -803 },
    { -1, -3080, 3080, -803, -803 },
};

inline s32 Accelerate(s16 speed, s16 max) { return speed <= max ? speed + 20 : speed; }

inline Fireball::Fireball(Matrix m, s16 newArea, Collider* newOwner, s16 newChildren, s16 newMaxSpeed, s16 newScale)
    : Task(D_800CA2E4->unk48, 15, 2)
{
    time = 15;
    speed = 40;
    weapon = 46;
    owner = newOwner;
    scale = newScale;
    children = newChildren;
    area = newArea;
    maxSpeed = newMaxSpeed;
    unk2C = -1;
    alive = 1;
    matrix.Copy(&m);
    start.Copy(&m);
    lastPos.x = 0;
    lastPos.y = 0;
    lastPos.z = 0;
    fire = NULL;
    fire = new Fire(20, rand() % scale + 1);
}

void Fireball::Move()
{
    func_80045E88(&matrix, 0, 0, speed);
    speed = Accelerate(speed, maxSpeed);

    s32 i = 0;
    s16 z = matrix.t[2];
    if ((z < 0 ? -z : z) > 0xC08)
    {
        s32 n = area;
        s16 next = z < 0 ? n + 1 : n - 1;
        area = next;
        for (; D_800E9440[i].area != -1; i++)
        {
            if (D_800E9440[i].area == area)
            {
                break;
            }
        }
        if (D_800E9440[i].area == -1)
        {
            alive = 0;
        }
        else
        {
            matrix.t[2] += z < 0 ? 0x1810 : -0x1810;
        }
    }
    for (; D_800E9440[i].area != -1 && alive == 1; i++)
    {
        if (D_800E9440[i].area == area && D_800E9440[i].min <= matrix.t[2] && D_800E9440[i].max >= matrix.t[2])
        {
            matrix.t[1] = (matrix.t[0] < 0 ? -matrix.t[0] : matrix.t[0]) <= 130 ? D_800E9440[i].middle : D_800E9440[i].side;
            break;
        }
    }
    if (D_800E9440[i].area == -1)
    {
        alive = 0;
    }
}

s32 Fireball::Update()
{
    if (time == 0)
    {
        return 1;
    }
    if (!alive)
    {
        return 2;
    }
    Move();
    DrawFire();
    if (time == 11 && children > 0)
    {
        speed = Accelerate(speed, maxSpeed);
        Matrix m = matrix;
        func_80045E88(&m, 0, 0, speed);
        new Fireball(m, area, owner, children - 1, speed * 20 / 19, scale);
    }
    time--;
    hitKind = CheckHit();
    if (hitKind != -1)
    {
        alive = 0;
    }
    return 0;
}

inline void Hit(Fireball* ball, HitInfo* target, s32 weapon, const Vec3& pos)
{
    Vec3 p;

    p = Vec3(pos);
    func_800787B8(target, weapon, p, ball->area, -1, 0, 0x100);
}

s32 Fireball::CheckHit()
{
    Vec3 p;
    Vec3 pos;
    s32 mask;
    s16 height;
    s16 range;

    matrix.GetTrans(&p);
    pos.Set(&p);
    pos.y -= 80;
    if (lastPos.x == 0 && lastPos.y == 0 && lastPos.z == 0)
    {
        lastPos = pos;
    }
    height = -309;
    range = 309;
    mask = area;
    Collider* hit = D_800CB61C->func_80076704(mask, (Cylinder*)&pos, height, range, owner);
    if (hit != NULL)
    {
        s32 kind = hit->kind;

        switch (kind)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        {
            Hit(this, &hit->unk30, weapon, pos);
        }
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 20:
            alive = 0;
            break;
        }
        return kind;
    }
    lastPos = pos;
    steps++;
    return -1;
}

void Fireball::DrawFire()
{
    Vec3 pos;

    pos.x = matrix.t[0];
    pos.y = matrix.t[1];
    pos.z = matrix.t[2];
    fire->Update(&pos, -10, area, 0);
}

Fireball::~Fireball()
{
    delete fire;
}
