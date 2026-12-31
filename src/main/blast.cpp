#pragma implementation
#include "main/blast.h"
#include "found_list.h"
#include "enemy_fx.h"

BlastKind D_800CEE4C[7] = {
    { 300, 49 },
    { 600, 50 },
    { 1000, 51 },
    { 240, 48 },
    { 240, 47 },
    { 440, 50 },
    { 720, 50 },
};

s32 Blast::Update()
{
    Vec3 from;
    Vec3 to;
    LineHit hit;
    FoundList list;
    s16 range = D_800CEE4C[kind].range >> D_800CA2E4->func_80067B58();

    if (func_80076228(D_800CB61C, area, &pos, 0, range, 0x1000, NULL, &list, -1, -1, 0) > 0)
    {
        FoundCollider* found = list.first;

        while (found != NULL)
        {
            from = pos;
            to = found->collider->GetPos();

            from.y -= 200 >> D_800CA2E4->func_80067B58();
            to.y -= 200 >> D_800CA2E4->func_80067B58();
            if (D_800CB61C->func_8007669C(area, &from, &to, &hit, NULL, 5) == NULL)
            {
                Vec3 p;
                HitInfo* target = &found->collider->unk30;
                s32 no = kind;

                p = Vec3(pos);
                func_800787B8(target, D_800CEE4C[no].weapon, p, (s16)area, -1, 0, 0x100);
            }
            found = found->next;
        }
    }
    if (--time == 0xFE)
    {
        return 1;
    }
    return 0;
}

Blast::~Blast() {}

Blast::Blast(Task* parent, u32 id, s32 newArea, s32 newTime, s32 newKind, Vec3* newPos) : Task(parent, id, eEnabled)
{
    time = newTime;
    pos.Set(newPos);
    kind = newKind;
    area = newArea;
}
