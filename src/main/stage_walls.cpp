#pragma implementation
#include "main/stage_walls.h"

StageWalls::StageWalls(u32 shapeId, s32 unused, Task* parent, u32 id) : Task(parent, id, eEnabled)
{
    unk1C = 0;
    time = 0;
    pos.x = pos.y = pos.z = 0;
    collider = D_800CA2F4[0]->collider;
    collider->SetOwner(0);
    collider->SetPos(&pos);
    collider->SetHeight(2400);
    collider->SetRadius(6400);
    collider->SetAngle(0);

    HitShape shape;

    shape.Load(D_800CA5B8, shapeId);
    collider->func_80076D98(&shape);
    collider->Enable();
    D_800CB61C->func_80076D4C(collider);
}

inline HitTable* HitShape::Find(HitTable* first, u32 id)
{
    HitTable* table = GetBankTable(first, id & 0xFFFF0000);

    id &= 0xFFFF;
    if (table != NULL && id < table->count)
    {
        table->users++;
        ptr = &table->shapes[id];
        return table;
    }
    return NULL;
}

inline HitTable* HitShape::Free(HitTable* first)
{
    if (ptr != NULL)
    {
        HitTable* table = GetShapeTable(first, ptr);

        if (table != NULL)
        {
            table->users--;
            ptr = NULL;
            return table;
        }
    }
    return NULL;
}

s32 StageWalls::Update()
{
    time++;
    return 0;
}

StageWalls::~StageWalls()
{
    collider->Disable();
    D_800CB61C->func_80076D2C(collider);
}
