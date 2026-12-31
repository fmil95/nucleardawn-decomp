#include "main/human.h"
#include "enemy_fx.h"
#include "gte_matrix.h"
#include "main/gte_turn.h"
#include <abs.h>
#include <libgte.h>

#define SCRATCH_MATRIX ((MATRIX*)PSX_SPAD(0x1F8003DC))

/* motions of the damage */
s16 D_800C9450[2][26][4] = {
    {
        { 16, 16, 16, 0 },
        { 17, 17, 17, 0 },
        { 17, 17, 17, 0 },
        { 17, 17, 17, 0 },
        { 18, 18, 18, 0 },
        { 18, 18, 18, 0 },
        { 16, 16, 16, 0 },
        { 17, 17, 17, 0 },
        { 16, 16, 17, 0 },
        { 16, 16, 17, 0 },
        { 17, 18, 18, 0 },
        { 17, 18, 18, 0 },
        { 16, 16, 16, 0 },
        { 17, 17, 17, 0 },
        { 17, 17, 17, 0 },
        { 17, 17, 17, 0 },
        { 18, 20, 19, 0 },
        { 18, 20, 19, 0 },
        { 20, 20, 19, 0 },
        { 20, 20, 19, 0 },
        { 92, 92, 91, 0 },
        { 92, 92, 91, 0 },
        { 94, 94, 93, 0 },
        { 94, 94, 93, 0 },
        { 20, 20, 19, 0 },
        { 20, 20, 19, 0 },
    },
    {
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 22, 0 },
        { 21, 21, 22, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 21, 0 },
        { 21, 21, 22, 0 },
        { 21, 21, 22, 0 },
        { 20, 20, 19, 0 },
        { 20, 20, 19, 0 },
        { 92, 92, 91, 0 },
        { 92, 92, 91, 0 },
        { 94, 94, 93, 0 },
        { 94, 94, 93, 0 },
        { 22, 22, 22, 0 },
        { 22, 22, 22, 0 },
    },
};

/* sounds of the usual motions */
MotionSounds D_800C95F0[38] = {
    { 1, 128, { -1, -1, -1 } },
    { 4, 128, { -1, -1, -1 } },
    { 5, 128, { -1, -1, -1 } },
    { 6, 128, { -1, -1, -1 } },
    { 7, 128, { -1, -1, -1 } },
    { 8, 128, { -1, -1, -1 } },
    { 9, 0, { 116, -1, -1 } },
    { 10, 128, { -1, -1, -1 } },
    { 11, 128, { -1, -1, -1 } },
    { 12, 128, { -1, -1, -1 } },
    { 13, 128, { -1, -1, -1 } },
    { 17, 0, { 20, -1, -1 } },
    { 18, 0, { 20, -1, -1 } },
    { 19, 0, { 20, -1, -1 } },
    { 20, 0, { 21, -1, -1 } },
    { 22, 0, { 21, -1, -1 } },
    { 35, 128, { -1, -1, -1 } },
    { 36, 128, { -1, -1, -1 } },
    { 37, 128, { -1, -1, -1 } },
    { 38, 128, { -1, -1, -1 } },
    { 39, 128, { -1, -1, -1 } },
    { 40, 128, { -1, -1, -1 } },
    { 51, 128, { -1, -1, -1 } },
    { 53, 128, { -1, -1, -1 } },
    { 71, 128, { -1, -1, -1 } },
    { 72, 128, { -1, -1, -1 } },
    { 73, 128, { -1, -1, -1 } },
    { 80, 0, { 20, 21, -1 } },
    { 81, 0, { 21, -1, -1 } },
    { 82, 0, { 21, -1, -1 } },
    { 83, 0, { 21, -1, -1 } },
    { 84, 0, { 21, -1, -1 } },
    { 85, 0, { 21, -1, -1 } },
    { 86, 0, { 21, -1, -1 } },
    { 96, 0, { 607, -1, -1 } },
    { 97, 0, { 608, -1, -1 } },
    { 98, 0, { 608, -1, -1 } },
    { 255, 0, { -1, -1, -1 } },
};

s16 D_800C9720[12] = { 92, 92, 104, 88, 100, 88, 108, 62, 58, 92, 80, 0 }; /* sounds of the steps on each floor */

/* changes the sound of each step */
s8 D_800C9738[40] = {
    0, 1, 2, 3, 1, 0, 2, 3, 2, 1, 0, 3, 0, 1, 2, 3, 1, 0, 2, 3, 2, 1, 0, 3, 1, 0, 2, 3, 2, 1,
    0, 3, 80, 115, 4, 0, 0, 0, 70, 0,
};

extern "C"
{
s32 func_80076568(CollisionManager* manager, ColliderBase* body, const s16& angle, const s32& range, LineHit* hit, const s32& mask);
}

inline Vec3 Copy(const Vec3& a)
{
    Vec3 r = a;

    return r;
}

inline s16 GetAngle2(const Vec3& from, Vec3 p) { return ratan2(p.x - from.x, p.z - from.z); }

inline s32 GetAngle(const Vec3& from, const Vec3& to) { return GetAngle2(from, Copy(to)); }

inline s32 GetDistance(const Vec3* a, const Vec3* b)
{
    return SquareRoot0((a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z));
}

/* The obstacles in a direction */
inline s32 FindObstacle(ColliderBase* body, s16 angle, s32 range, LineHit* hit, u16 mask)
{
    return func_80076568(D_800CB61C, body, angle, range, hit, mask);
}

/* The body that is in a place */
inline Collider* FindBody(s32 area, Vec3* pos, s16 bottom, s16 top, ColliderBase* self)
{
    return D_800CB61C->func_80076704(area, (Cylinder*)pos, bottom, top, (Collider*)self);
}

inline void Translate(MATRIX* m, const Vec3* v) { func_80045E88(m, v->x, v->y, v->z); }

s32 HumanView::func_80052CA8()
{
    u8 result = 0;

    if (!(state & eFar))
    {
        Vec3 from;
        Vec3 to;
        MATRIX* mx = &upper->GetBone(0)->model->local;
        MATRIX* my = &upper->GetBone(0)->model->local;
        MATRIX* mz = &upper->GetBone(0)->model->local;

        from.Set(mx->t[0], my->t[1], mz->t[2]);
        from.y -= 160;
        to.x = D_800CC5FC->pos.x;
        to.y = D_800CC5FC->pos.y;
        to.z = D_800CC5FC->pos.z;
        to.y = from.y;
        if (area != 0)
        {
            D_800CB61C->func_80075BD4(&to, 0, &to, area);
        }
        LineHit* h = &hit;
        D_800CB61C->func_8007669C(area, &from, &to, h, NULL, 3);
        if (h->IsKind(4))
        {
            if (GetDistance(&from, &h->unk24->GetPos()) < 800)
            {
                result = 64;
            }
        }
    }
    return result;
}

s32 HumanView::Update()
{
    s32 offset = 0;
    s32 isShown;

    pri = -1;
    if (state & eEnd)
    {
        return 2;
    }
    if (lower == NULL)
    {
        return 0;
    }
    if (D_800CA2E4 != NULL)
    {
        pri = D_800CA2E4->func_80059BC0(area, unk1C, &lower->GetBone(0)->model->local, 800, 0, 1);
    }
    else
    {
        pri = 0;
    }
    isShown = 0;
    if (pri >= 0)
    {
        isShown = (state & eHidden) ? 0 : 1;
    }
    if (isShown == 1)
    {
        pri += priOffset;
        offset = func_80052CA8();
        pri += offset;
    }
    if (lower != NULL)
    {
        lower->list.func_80052A8C(pri, isShown);
    }
    if (upper != NULL)
    {
        upper->list.func_80052A8C(pri, isShown);
    }
    if (isShown == 1)
    {
        if (!(state & eNoShadow))
        {
            Matrix m;
            Vec3 p;

            m.Copy(&lower->GetBone(0)->model->local);
            Translate(&m, &shadowPos);
            p.x = m.t[0];
            p.y = m.t[1];
            p.z = m.t[2];
            shadow->func_800794B8(&p, pri - 32, area, 0x1000, 0);
        }
        if (state & eEffects)
        {
            if (effects[0] != NULL)
            {
                Matrix m;
                Vec3 p;

                m.Copy(&upper->GetBone(effectBones[0])->model->local);
                Translate(&m, &effectPos[0]);
                p.x = m.t[0] + (rand() & 7) - 4;
                p.y = m.t[1] + (rand() & 7) - 4;
                p.z = m.t[2];
                effects[0]->func_8007855C(unk1C, area, &p, isShown, isShown, 0x1000, 0x1000, 0x1000, offset);
            }
            if (effects[1] != NULL)
            {
                Matrix m;
                Vec3 p;

                m.Copy(&upper->GetBone(effectBones[1])->model->local);
                Translate(&m, &effectPos[1]);
                p.x = m.t[0] + (rand() & 7) - 4;
                p.y = m.t[1] + (rand() & 7) - 4;
                p.z = m.t[2];
                effects[1]->func_8007855C(unk1C, area, &p, isShown, isShown, 0x1000, 0x1000, 0x1000, offset);
            }
        }
    }
    return 0;
}

void HumanView::func_800532C0(s32 no, s32 bone, Vec3* pos)
{
    if (no < EFFECTS)
    {
        if (no < 0)
        {
            return;
        }
        if (effects[no] != NULL)
        {
            delete effects[no];
        }
        effects[no] = new BodyEffect(0, 8);
        effectPos[no] = *pos;
        effectBones[no] = bone;
        state |= eEffects;
    }
}

inline HumanView::HumanView(Task* parent, u32 id) : Task(parent, id, 2)
{
    lower = NULL;
    upper = NULL;
    state = 0;
    priOffset = 0;
    height = 800;
    unk1C = 0;
    area = 0;
    shadow = new Shadow;
    effects[0] = effects[1] = NULL;
    shadowPos.Set(0, 0, 0);
}

Human::Human(Task* parent, u32 id) : Task(parent, id, 2)
{
    halves[0] = halves[1] = NULL;
    lowerMotion = upperMotion = 0xFF;
    param = NULL;
    walker = NULL;
    view = new HumanView(parent, id + 0x80);
    motionEnd = 0;
    animation = NULL;
    upperStart = 0x7FFF;
    sounds = NULL;
    func_80056624(NULL);
    damageSide = rand() & 1;
    motion = 0;
}

Human::Human(HumanInfo* newInfo, EnemyParam* newParam, Task* parent, u32 id) : Task(parent, id, 2)
{
    motion = 0;
    motionEnd = 0;
    view = new HumanView(parent, id + 0x80);
    sounds = NULL;
    func_80056624(NULL);
    func_80053908(newInfo, newParam);
    animation = NULL;
}

Human::~Human()
{
    func_80056F50();
    D_800CB61C->func_80076C74(&collider);
    D_800CB61C->func_80076C74(&targetCollider);
    if (walker != NULL)
    {
        free3(walker);
    }
    if (param != NULL)
    {
        free3(param);
    }
    if (animation != NULL)
    {
        delete animation;
    }
    if (sounds != NULL)
    {
        delete sounds;
    }
    D_800CA2E4->func_80063664(param->unk00);
}

s32 Human::func_80053908(HumanInfo* newInfo, EnemyParam* newParam)
{
    info = newInfo;
    EnemyParam* p = (EnemyParam*)malloc3(sizeof(EnemyParam));

    if (newParam == NULL)
    {
        p->unk00 = 0;
        p->no = p->unk06[0] = p->unk06[1] = p->unk0A = 0;
        p->stat.unk00[0] = 0;
        p->stat.unk00[1] = 0;
        p->stat.unk00[3] = 0;
        p->stat.unk00[2] = p->stat.unk00[4] = p->stat.type = 0;
    }
    else
    {
        p->unk00 = newParam->unk00;
        p->no = newParam->no;
        p->unk06[0] = newParam->unk06[0];
        p->unk06[1] = newParam->unk06[1];
        p->unk0A = newParam->unk0A;
        p->stat = newParam->stat;
    }
    param = p;
    speed = 0x300;

    SVec start;
    if (D_800CA2E4 != NULL)
    {
        start.Copy((SVec*)D_800CA2E4->func_800646FC(param->stat.unk00[0], param->stat.unk00[1]));
    }
    else
    {
        start.Set(0, 0, 0);
    }
    s32 startAngle = param->stat.unk00[2];
    pos.Set(start.vx, start.vy, start.vz);
    upperPos.Set(0, 0, 0);
    rot.SetAngles(0, startAngle, 0);
    angle.SetAngles(0, 0, 0);
    energy = info->energy;

    Matrix m;
    SVec startRot; /* not used */
    m.Identity();
    m.SetTrans(&pos);
    m.SetRot(&rot);

    s32 scale;
    if (param->unk0A)
    {
        scale = 2;
        view->state |= HumanView::eFar;
    }
    else
    {
        scale = 4;
        view->state &= ~HumanView::eFar;
    }
    collider.unk30.range = scale;
    {
        BoxCollider* c = &collider;

        c->unk14 = param->unk00;
        c->SetOwner(param->stat.unk00[0]);
        c->SetPlace(&pos);
        c->top = info->radius * scale >> 1;
        c->angle = rot.vy;
        c->bottom = -info->height * scale;
        c->unk56 = -info->height * scale * 3 / 8;
        c->unk58 = -info->radius * scale * 7 / 8;
        c->unk2C = 1;
        c->SetKind(param->stat.unk00[4]);
        c->SetPart(param->stat.unk00[3]);
        c->Enable();
        D_800CB61C->func_80076C94(c);
    }
    {
        BoxCollider* c = &targetCollider;

        c->unk14 = param->unk00;
        c->SetOwner(param->stat.unk00[0]);
        c->SetPlace(&pos);
        c->top = info->radius * scale >> 1;
        c->angle = 0;
        c->bottom = -(scale * 10);
        c->unk56 = (scale - scale * 16) / 8;
        c->unk58 = -info->radius * scale * 7 / 8;
        c->unk2C = 0;
        c->kind = 8;
        c->SetPart(param->stat.unk00[3]);
        c->Disable();
        D_800CB61C->func_80076C94(c);
    }
    view->height = info->height * scale;
    halves[0] = halves[1] = NULL;
    if (func_80054034(info->model))
    {
        DebugPrint(4, "HuBase Anime Init Error!! \n");
        return 1;
    }
    MATRIX* a = &halves[0]->GetBone(0)->model->local;
    MATRIX* b = &halves[1]->GetBone(0)->model->local;

    height = a->t[1] + -info->height * scale - b->t[1];
    walker = NULL;
    walker = new PathWalker;
    motion = 0;
    priOffset = 0;
    moveMode = 0;
    sounds = new FileIndex(64);
    func_80056724(NULL);
    D_800CA2E4->func_800636E8(param->unk00);
    func_80056C68();
    return 0;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/human", func_80053908__5HumanP9HumanInfoP10EnemyParam);
}

s32 Human::func_80053EC4(s32 lowerMotions, s32 lowerModel, s32 upperMotions, s32 upperModel, s32 waist)
{
    func_80056F50();
    halves[0] = new Skeleton;
    halves[1] = new Skeleton;
    if (halves[0]->func_800520D4(lowerMotions, lowerModel))
    {
        DebugPrint(4, "Hu_U No Index Error %d %d\n", lowerMotions, lowerModel);
        return 1;
    }
    if (halves[1]->func_800520D4(upperMotions, upperModel))
    {
        DebugPrint(4, "Hu_T No Index Error %d %d\n", upperMotions, upperMotions);
        return 1;
    }
    halves[1]->list.Attach(&halves[0]->list, waist);
    halves[1]->list.bones[0].state &= ~2;
    halves[0]->list.bones[0].state &= ~2;
    halves[0]->list.bones[0].state &= ~1;
    return 0;
}

s32 Human::func_80054034(HumanModel* model)
{
    if (func_80053EC4(model->lowerMotion, model->lowerModel, model->upperMotion, model->upperModel, model->waist))
    {
        return 1;
    }
    s32 clothes = model->clothes;
    if (clothes != 0xFFFF)
    {
        halves[1]->list.func_80052934(model->clothes);
        halves[0]->list.func_80052934(model->clothes);
    }
    if (model->motions != 0xFF)
    {
        motions = (MotionList*)GetFile(D_800C944C, model->motions);
        if (motions == NULL)
        {
            DebugPrint(4, "Human Base APT: No Index Error!! %d \n", model->motions);
            return 1;
        }
    }
    else
    {
        motions = NULL;
    }
    func_8005423C(0, 0);
    if (model->weapons[0] != -1)
    {
        halves[1]->list.SetModel(model->hands[0], model->weapons[0]);
    }
    if (model->weapons[1] != -1)
    {
        halves[1]->list.SetModel(model->hands[1], model->weapons[1]);
    }
    func_80056240(0);
    if (model != info->model)
    {
        info->model = model;
    }
    return 0;
}

s32 Human::func_8005423C(s32 no, s32 blend)
{
    if (motions == NULL)
    {
        return 1;
    }
    s32 oldFlags = func_80056EDC(motion)->flags;
    MotionInfo* m = func_80056EDC(no);
    if (m == NULL)
    {
        m = &motions->motions[0];
        no = m->no;
    }
    motion = no;
    if (lowerMotion != m->lower || !(m->flags & MotionInfo::eLowerLoop))
    {
        if (blend < 0)
        {
            halves[0]->func_80051F48(m->lower, m->blend);
        }
        else
        {
            halves[0]->func_80051F48(m->lower, blend);
        }
        lowerMotion = m->lower;
    }
    if (blend < 0)
    {
        if ((m->flags & MotionInfo::eWaitLower) && !(oldFlags & MotionInfo::eNoWait))
        {
            upperStart = halves[0]->GetLength() - m->blend;
            if (upperStart < 0)
            {
                upperStart = halves[0]->GetLength() - halves[0]->GetFrame();
                halves[1]->func_80051F48(m->upper, upperStart);
                upperStart = 0x7FFF;
            }
        }
        else
        {
            halves[1]->func_80051F48(m->upper, m->blend);
            upperMotion = m->upper;
            upperStart = 0x7FFF;
            motionEnd &= ~2;
        }
    }
    else
    {
        halves[1]->func_80051F48(m->upper, blend);
        upperMotion = m->upper;
    }
    motionEnd &= ~3;
    return 0;
}

s32 Human::func_80054414(s32 isMoved)
{
    WalkHit floor;

    WalkHit* h = &hit;
    if (h->unk0C == 0 && isMoved == 0)
    {
        if (D_800CB61C->func_80076830(&collider, &floor))
        {
            *h = floor;
            obstacle = 1;
        }
    }
    return 0;
}

Matrix Human::func_80054530(s32 hand, s32 weapon, s32 kind)
{
    Matrix m;
    Vec3 offset;
    s32 scale = 2;
    if (param->unk0A == 0)
    {
        scale = 4;
    }
    s32 side = hand == 0 ? -1 : 1;

    if (weapon >= 54)
    {
        weapon = 0;
    }
    switch (kind)
    {
    case 0:
        offset.x = D_800CBE30[weapon].muzzle[0] * side * scale;
        offset.y = D_800CBE30[weapon].muzzle[1] * scale;
        offset.z = D_800CBE30[weapon].muzzle[2] * scale;
        break;
    case 1:
        offset.x = D_800CBE30[weapon].cases[0] * side * scale;
        offset.y = D_800CBE30[weapon].cases[1] * scale;
        offset.z = D_800CBE30[weapon].cases[2] * scale;
        break;
    default:
        offset.x = 0;
        offset.y = 0;
        offset.z = 0;
        break;
    }
    switch (hand)
    {
    case 0:
        if (info->model->weapons[0] != -1)
        {
            m.Copy(&halves[1]->GetBone(info->model->hands[0])->model->local);
            func_80045E88(&m, offset.x, offset.y, offset.z);
        }
        break;
    case 1:
        if (info->model->weapons[1] != -1)
        {
            m.Copy(&halves[1]->GetBone(info->model->hands[1])->model->local);
            func_80045E88(&m, offset.x, offset.y, offset.z);
        }
        break;
    default:
        m.Identity();
        break;
    }
    return m;
}

inline s32 Human::GetDamageMotion(s16 dir, s16 no, s16 isLow)
{
    if (no < 0)
    {
        return no;
    }
    damageSide = (damageSide + 1) & 1;
    return D_800C9450[isLow][no + damageSide][dir];
}

s32 Human::func_800547B8()
{
    HitInfo* damage = &collider.unk30;
    WeaponInfo* weapon = &D_800CBE30[damage->weapon];
    s32 power = damage->damage;
    s32 from = damage->angle;

    if (power == 0)
    {
        return -1;
    }
    s16 a = from - rot.vy;
    while (abs(a) > 0x800)
    {
        if (a > 0x800)
        {
            a = 0x1000 - a;
        }
        if (a < -0x800)
        {
            a += 0x1000;
        }
    }
    a = abs(a);
    s16 dir;
    if (a <= 340)
    {
        dir = 0;
    }
    else if (a < 0x600)
    {
        dir = 1;
    }
    else
    {
        dir = 2;
    }
    s16 no;
    switch (weapon->unk1C)
    {
    case 0:
    case 3:
        no = 0;
        break;
    case 1:
    case 4:
        no = 6;
        break;
    case 6:
        no = -2;
        break;
    case 7:
        no = 0;
        if (damage->part >= 71)
        {
            break;
        }
        if (damage->part < 68)
        {
            break;
        }
    case 2:
    case 5:
        no = 12;
        break;
    default:
        no = -1;
        break;
    }
    if (no >= 0)
    {
        switch (weapon->unk20)
        {
        case 0:
            break;
        case 1:
            no += 2;
            break;
        case 2:
            no += 4;
            break;
        case 3:
            no = 24;
            break;
        case 4:
            no = 18;
            break;
        case 5:
            no = 20;
            break;
        case 6:
            no = 21;
            break;
        case 7:
        case 8:
        case 9:
            no = -2;
            break;
        }
    }
    s16 isLow;
    switch (motion)
    {
    case 3:
    case 10:
    case 11:
    case 32:
    case 50:
    case 55:
    case 68:
    case 69:
    case 70:
        isLow = halves[0]->frame >= 0;
        break;
    default:
        isLow = 0;
        break;
    }
    DebugPrintColor(4, 0xFF, "HumanBase Damage %d %d %d\n", dir, no, isLow);
    return GetDamageMotion(dir, no, isLow);
}

s32 Human::Update()
{
    s32 newFlags = 0;

    if (param != NULL && param->unk00 != 0)
    {
        newFlags = D_800C5640->func_8001CCD4(param->unk00);
    }
    if (func_80056C38(param->unk00, 1))
    {
        return 0;
    }
    if (func_80056C38(param->unk00, 2))
    {
        view->state |= HumanView::eEnd;
        return 2;
    }
    if (func_80056C38(param->unk00, 3))
    {
        energy = 0;
        Vec3 p = pos;
        s32 area = collider.unk1A;
        s32 b = motion;
        func_800787B8(&collider.unk30, 0, p, area, b, 0, 0x100);
    }
    if (flags != newFlags)
    {
        if (func_80056C38(param->unk00, 0))
        {
            view->state |= HumanView::eHidden;
        }
        else
        {
            view->state &= ~HumanView::eHidden;
        }
    }
    flags = newFlags;
    func_80054EDC();
    switch (moveMode)
    {
    case 0:
        targetCollider.Disable();
        func_800553EC();
        break;
    case 1:
        targetCollider.Disable();
        func_80055590();
        break;
    case 2:
        targetCollider.Disable();
        func_80055724();
        break;
    case 3:
        targetCollider.Enable();
        func_80056958();
        break;
    case 100:
        func_80056804();
        break;
    }
    if (FindMotion(motion)->speed != 0)
    {
        sector = D_800CA2E4->func_8005997C(&collider, 1);
    }
    s32 result = func_80056814();
    func_800563CC();
    if (animation != NULL)
    {
        s32 bone = animationBone;

        halves[1]->list.SetModel(bone, animation->func_80078CE4());
    }
    func_8005601C();
    func_80056240(0);
    func_8005681C(0);
    return result;
}

s32 Human::func_80054EDC()
{
    MotionInfo* m = NULL;
    s32 no = motion;
    if (motions != NULL)
    {
        m = FindMotion(no);
    }
    s32 result = func_8005680C(m);

    if (result != 0)
    {
        return result;
    }
    if ((m->flags & MotionInfo::eLowerLoop) || IsMotionEnd(0) != 1)
    {
        halves[0]->func_80051EC4();
    }
    if ((m->flags & MotionInfo::eUpperLoop) || IsMotionEnd(1) != 1)
    {
        halves[1]->func_80051EC4();
        if (halves[0]->GetFrame() == upperStart)
        {
            halves[1]->func_80051F48(m->upper, m->blend);
            upperStart = 0x7FFF;
            motionEnd &= ~2;
        }
    }
    if (halves[0]->IsLastFrame())
    {
        motionEnd |= 1;
    }
    if (halves[1]->IsLastFrame())
    {
        motionEnd |= 2;
    }
    return 0;
}

inline void SetXyz(Vec3* v, s16 x, s16 y, s16 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

inline void SetPoint(Vec3* v, const ShortPos* p) { SetXyz(v, p->x, p->y, p->z); }

s32 Human::func_80055150(s32 newSector, s32 to, s32 toArea)
{
    s32 isTurned = 0;

    path.Free();
    D_800CA2E4->func_8005973C(collider.unk1A, newSector, toArea, to, &path);
    if (path.count >= 2)
    {
        Vec3 from = pos;
        Vec3 points[2];

        SetPoint(&points[0], path.GetPoint(0));
        if (from.x != points[0].x || from.z != points[0].z)
        {
            SetPoint(&points[1], path.GetPoint(1));
            if (from.x != points[1].x || from.z != points[1].z)
            {
                s16 angles[2];

                angles[0] = GetAngle(from, points[0]);
                angles[1] = GetAngle(from, points[1]);
                if (angles[0] > 0x800)
                {
                    angles[0] -= 0x1000;
                }
                if (angles[1] > 0x800)
                {
                    angles[1] -= 0x1000;
                }
                if (angles[0] < -0x800)
                {
                    angles[0] += 0x1000;
                }
                if (angles[1] < -0x800)
                {
                    angles[1] += 0x1000;
                }
                if (abs(angles[1] - angles[0]) > 160)
                {
                    isTurned = 1;
                }
            }
        }
    }
    walker->no = isTurned;
    return path.count;
}

void Human::func_800553EC()
{
    obstacle = 0;
    MotionInfo* m = GetMotion();
    s32 a = rot.vy + (m->turn << 4);

    if ((m->flags & MotionInfo::eLowerLoop) || !halves[0]->IsLastFrame())
    {
        if (m->speed != 0)
        {
            obstacle = walker->func_8007B158(&collider, a, m->speed, &hit, 1, 0);
        }
        if (obstacle == 10)
        {
            pos = hit.pos;
            collider.unk1A = hit.GetArea();
            func_80056240(0);
        }
    }
    priOffset = func_80054414(obstacle);
    PlaceCollider();
}

static inline s32 IsBefore(s32 place, s32 end) { return end != place; }

static inline s32 ScaleSpeed(s32 speed, s32 scale) { return scale * speed >> 8; }

void Human::func_80055590()
{
    obstacle = 0;
    MotionInfo* m = GetMotion();

    if (IsBefore(walker->no, path.count))
    {
        walker->turnSpeed = ScaleSpeed(speed, m->speed);
        obstacle = walker->func_8007B914(&collider, &path, m->speed, &hit);
        if (obstacle == 10)
        {
            pos = *walker->GetPos();
            s32 a = walker->angles[walker->tryNo] + (m->turn << 4);
            rot.vy = a & 0xFFF;
        }
    }
    priOffset = func_80054414(obstacle);
    PlaceCollider();
}

void Human::func_80055724()
{
    obstacle = 0;
    MotionInfo* m = NULL;
    s32 no = motion;
    if (motions != NULL)
    {
        m = FindMotion(no);
    }

    if (m != NULL)
    {
        Vec3 d;

        gte_ldIdentity();
        func_8002FF50((m->turn << 4) + rot.vy, SCRATCH_MATRIX);
        gte_SetRotMatrix(SCRATCH_MATRIX);
        func_8002FDD8((m->pitch << 4) + rot.vx, SCRATCH_MATRIX);
        gte_SetRotMatrix(SCRATCH_MATRIX);
        {
            s32 speed = m->speed;
            gte_ldIR(0, 0, speed);
        }
        gte_rtirtr();
        gte_SetGteTrans();
        gte_sttr(&d);
        pos.x += d.x;
        pos.y += d.y;
        pos.z += d.z;
    }
    PlaceCollider();
    priOffset = func_80054414(obstacle);
}

s32 Human::func_80055950(s32 no)
{
    s32 result = 0;
    MotionInfo* m = FindMotion(no);

    targetTime = m->blend + halves[0]->func_80051E88(m->lower);
    s32 a = rot.vy + (m->turn << 4);
    s32 length = targetTime * m->speed;
    BoxCollider* c = &collider;
    WalkHit* h = &hit;
    obstacle = FindObstacle(c, a, length, h, 2);
    if (h->unk30 == NULL)
    {
    blocked:
        result = -1;
    }
    else if (obstacle == 16)
    {
        Vec3 p;

        D_800CB61C->func_80075BD4(&c->pos, c->unk1A, &p, h->unk30->unk1A);
        Move(&p, a, length);
        BoxCollider* c = &collider;
        WalkHit* h = &hit;
        if (FindBody(h->unk30->unk1A, &p, c->bottom, c->GetTop() + 20, c) != NULL)
        {
            goto blocked;
        }
        func_800568A8(h->unk30->unk1A);
        c->SetOwner(h->unk30->unk1A);
        func_8005423C(no, -1);
        c->Place(&pos, rot.vy);
        target = h->pos;
        targetCollider.Place(&target, rot.vy);
    }
    else
    {
        result = 1;
    }
    return result;
}

s32 Human::func_80055D10(s32 no, s16 area, s16 point)
{
    s32 result = 0;
    MotionInfo* m = FindMotion(no);

    targetTime = m->blend + halves[0]->func_80051E88(m->lower);
    Vec3 from = pos;
    ShortPos* p = D_800CA2E4->func_800646FC(area, point);
    target.Set(p);
    Vec3 to = target;
    BoxCollider* c = &collider;
    to = AimPoint(&c->unk30, area, to, c->unk1A);
    s32 a = GetAngle(from, to);
    obstacle = 0;
    to = target;
    if (FindBody(area, &to, c->bottom, c->top, c) == NULL)
    {
        func_8005423C(no, -1);
        func_800568A8(area);
        c->SetOwner(area);
        rot.vy = a;
        c->Place(&pos, rot.vy);
        targetCollider.SetOwner(area);
        targetCollider.Place(&target, rot.vy);
    }
    else
    {
        result = 1;
    }
    return result;
}

void Human::func_8005601C()
{
    if (IsSoundTime(0))
    {
        func_800564A4(motion, 0);
    }
    if (IsSoundTime(1))
    {
        func_800564A4(motion, 1);
    }
    if (IsSoundTime(2))
    {
        func_800564A4(motion, 2);
    }
}

void Human::func_80056240(s32)
{
    if (func_800567FC() == 0)
    {
        halves[0]->GetBone(0)->pos = pos;
        halves[0]->GetBone(0)->rot.Copy(&rot);
        halves[1]->GetBone(0)->pos = upperPos;
        halves[1]->GetBone(0)->rot.Copy(&angle);
        BoxCollider* c = &collider;
        c->Place(&pos, rot.vy);
        if (c->unk1A != -1)
        {
            halves[0]->list.func_80052A14(D_800CB61C->GetModel(c->unk1A));
            halves[1]->list.func_80052A14(D_800CB61C->GetModel(c->unk1A));
        }
        halves[0]->list.func_800526E4(NULL);
        halves[1]->list.func_800526E4(NULL);
    }
}

void Human::func_800563CC()
{
    s32 kind;

    switch (motion)
    {
    case 3:
    case 10:
    case 11:
    case 19:
    case 20:
    case 21:
    case 22:
    case 32:
    case 50:
    case 55:
    case 68:
    case 69:
    case 70:
        kind = 2;
        break;
    default:
        kind = 1;
        break;
    }
    BoxCollider* c = &collider;
    c->unk2C = kind;
    MATRIX* a = &halves[1]->GetBone(0)->model->local;
    MATRIX* b = &halves[0]->GetBone(0)->model->local;
    s32 d = a->t[1] - b->t[1];
    if (d > 0)
    {
        d = 0;
    }
    c->bottom = height + d;
}

void Human::func_800564A4(s32 no, s32 step)
{
    MotionSounds* s = (MotionSounds*)GetFile(sounds, no);

    if (s != NULL)
    {
        switch (step)
        {
        case 0:
            PlaySound(s->sounds[0], 0);
            break;
        case 1:
            if (s->kind == 0x80)
            {
                func_8005658C();
            }
            else
            {
                PlaySound(s->sounds[1], 0);
            }
            break;
        case 2:
            if (s->kind == 0x80)
            {
                func_8005658C();
            }
            else
            {
                PlaySound(s->sounds[2], 0);
            }
            break;
        }
    }
}

void Human::func_8005658C()
{
    s32 floor = 0;

    if (hit.unk0C != 0)
    {
        floor = *(u16*)hit.unk0C & 0xF;
    }
    s16 sound = stepSounds[floor] + D_800C9738[stepNo];
    stepNo = (stepNo + 1) & 0x1F;
    PlaySound(sound, 0);
}

void Human::func_80056624(const s16* newSounds)
{
    if (newSounds == NULL)
    {
        stepSounds = D_800C9720;
    }
    else
    {
        stepSounds = newSounds;
    }
    stepNo = 0;
}

void Human::func_80056644()
{
    if (voice.no != -1)
    {
        func_8003A098(voice.no);
    }
    voice.no = -1;
}

void Human::func_80056688(s32 sound)
{
    if (sound > 0)
    {
        D_800CA2E4->func_80063E4C(sound, &voice, collider.unk1A, &pos, 0);
    }
}

void Human::func_800566C4(s32 sound, s32 volume)
{
    PlaySound(sound, volume);
}

void Human::func_80056724(const MotionSounds* list)
{
    sounds->func_800511FC();
    if (list == NULL)
    {
        list = D_800C95F0;
    }
    while (1)
    {
        if (list->no == 0xFF)
        {
            break;
        }
        sounds->func_800512B4(list->no, (s32*)list);
        list++;
    }
}

s32 Human::func_80056794(s32 n)
{
    return D_800CA2E4->func_80064644(collider.unk1A, n);
}

s32 Human::func_800567C4(s32 n)
{
    return D_800CA2E4->func_8006467C(collider.unk1A, n);
}

s32 Human::func_800567F4()
{
    return 0;
}

s32 Human::func_800567FC()
{
    return 0;
}

s32 Human::func_80056804()
{
    return 0;
}

s32 Human::func_8005680C(MotionInfo*)
{
    return 0;
}

s32 Human::func_80056814()
{
    return 0;
}

void Human::func_8005681C(s32 pri)
{
    do
    {
        if (func_800567F4() == 0)
        {
            view->Set(halves, pri + priOffset, collider.unk1A);
        }
    } while (0);
}

void Human::func_800568A8(s32 area)
{
    BoxCollider* c = &collider;

    if (c->unk1A != area)
    {
        Matrix m;
        Matrix newM; /* not used */

        m.Identity();
        func_8004602C(&m, rot.vy);
        m.SetTrans(&pos);
        D_800CB61C->func_80075BD4(&pos, c->unk1A, &pos, area);
    }
}

void Human::func_80056958()
{
    obstacle = 0;
    if (targetTime > 0)
    {
        pos.x += (target.x - pos.x) / targetTime;
        pos.y += (target.y - pos.y) / targetTime;
        pos.z += (target.z - pos.z) / targetTime;
        targetTime--;
        if (targetTime == 0)
        {
            targetCollider.Disable();
            pos.x = target.x;
            pos.y = target.y;
            pos.z = target.z;
        }
    }
    PlaceCollider();
    priOffset = func_80054414(obstacle);
}

s32 Human::func_80056A6C(s32 newSector, s32 to)
{
    return func_80055150(newSector, to, collider.unk1A);
}

void Human::func_80056A90(s32 bone, s32* steps)
{
    if (steps == NULL)
    {
        if (animation != NULL)
        {
            delete animation;
        }
        animation = NULL;
    }
    else
    {
        if (animation == NULL)
        {
            animation = new ModelAnimation;
        }
        animation->func_80078D6C(steps);
        animationBone = bone;
        animation->isRunning = 1;
    }
}

Vec3 Human::func_80056B2C(s32 hand, s32 weapon, s32 kind)
{
    Matrix m;
    Vec3 p;

    m.Copy(&func_80054530(hand, weapon, kind));
    m.GetTrans(&p);
    return p;
}

void Human::func_80056BE8(s32 no, s32 bit, s32 isSet)
{
    if (no != 0)
    {
        if (isSet == 1)
        {
            D_800C5640->func_8001CC10(no, bit);
        }
        else if (isSet == 0)
        {
            D_800C5640->func_8001CA94(no, bit);
        }
    }
}

s32 Human::func_80056C38(s32 no, s32 bit)
{
    s32 result = 0;

    if (no != 0)
    {
        result = D_800C5640->func_8001CB64(no, bit);
    }
    return result;
}

s16 Human::func_80056C68()
{
    return sector = D_800CA2E4->func_8005997C(&collider, 1);
}

s32 Human::func_80056CAC(s32 step)
{
    s32 result = 0;
    MotionInfo* info = FindMotion(motion);
    do
    {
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
    } while (0);
}

s32 Human::func_80056DB8(s32 half)
{
    return IsMotionEnd(half);
}

s32 Human::func_80056E34(s32 half)
{
    if (half != 0)
    {
        return halves[1]->frame;
    }
    return halves[0]->frame;
}

s32 Human::func_80056E64()
{
    return GetMotion()->flags;
}

MotionInfo* Human::func_80056EDC(s32 no)
{
    if (motions == NULL)
    {
        return NULL;
    }
    MotionInfo* m = motions->motions;
    s32 i;
    for (i = 0; i < motions->count; i++)
    {
        if (m->no == no)
        {
            break;
        }
        m++;
    }
    if (i < motions->count)
    {
        return m;
    }
    return NULL;
}

void Human::func_80056F50()
{
    if (halves[0] != NULL)
    {
        delete halves[0];
    }
    if (halves[1] != NULL)
    {
        delete halves[1];
    }
    halves[0] = halves[1] = NULL;
}

inline void HumanView::func_80056FA8(u32 command)
{
    switch (command)
    {
    case 0:
        state &= ~eHidden;
        break;
    case 1:
        state |= eHidden;
        break;
    case 2:
        state |= eEnd;
        break;
    case 3:
        state &= ~eNoShadow;
        break;
    case 4:
        state |= eNoShadow;
        break;
    case 5:
        state |= eEffects;
        break;
    case 6:
        state &= ~eEffects;
        break;
    case 7:
        state &= ~eFar;
        break;
    case 8:
        state |= eFar;
        break;
    }
}

HumanView::~HumanView()
{
    lower = NULL;
    upper = NULL;
    state = eHidden;
    if (shadow != NULL)
    {
        delete shadow;
    }
    if (effects[0] != NULL)
    {
        delete effects[0];
    }
    if (effects[1] != NULL)
    {
        delete effects[1];
    }
    effects[0] = effects[1] = NULL;
}
