#pragma implementation "world.h"

#include "main/world.h"
#include "main/draw_screen.h"

World* D_800C8004 = NULL;

inline PanTable* WorldTask::func_80037138()
{
    return &objects;
}

inline OrderTable* WorldTask::func_80037130()
{
    return &table;
}

inline WorldTask::WorldTask(s32 near, s32 far, s32 count, s32 size, Task* parent, s32 id)
    : Task(parent, id, eEnabled), objects(id, count, size, near, far), table(id - 1, 0x320, 16),
      back(id + 1, 0xA0, 16), front(id - 2, 0xA0, 16)
{
    D_800C7654->Enable();
    camera.Create();
    lights.ambient.Set(0x200, 0x200, 0x200);
    view.func_8004D644(0x2AA, 0x1000, near, far);
    previous = D_800C8004;
    D_800C8004 = (World*)this;
}

inline s32 WorldTask::Update()
{
    fade2.func_8004E360();
    fade.func_8004E360();
    func_8004ECC4(camera, &view);
    lights.func_8004F6EC();
    objects.func_80046B84();
    return 0;
}

inline WorldTask::~WorldTask()
{
    D_800C8004 = previous;
}
