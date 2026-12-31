#ifndef GL_13_BOOK_DOOR_H
#define GL_13_BOOK_DOOR_H

#include "game.h"
#include "main/stage.h"

/* What of the door is visible from each part of the car */
struct BookDoorView
{
    s16 view;
    s16 flags;
    s16 unk04;
};

struct BookDoorPri
{
    s16 closed[2];
    s16 open[2];
};

/* Bookshelf that hides the secret library */
class BookDoor : public Task
{
public:
    SpawnParam param;
    s32 view; /* -1234: not calculated yet, -1: not visible */
    s32 flags; /* used without a flag id */
    Vec3 pos;
    SVec rot;
    s16 angle;
    s16 state; /* 0: closed, 1: waits, 2: opens, 3: open, 4: closes */
    s32 count;
    Matrix matrix;
    Resource models[2];
    Platform* platform;

    BookDoor(SpawnParam* param, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~BookDoor();
    s32 IsOpen();
};

extern "C" BookDoor* func_800E154C(s32 a0, s32 a1, s32 a2, s32 type, s32 flag, Task* parent, s32 id);

#endif /* GL_13_BOOK_DOOR_H */
