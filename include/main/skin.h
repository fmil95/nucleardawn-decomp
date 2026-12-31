#ifndef MAIN_SKIN_H
#define MAIN_SKIN_H

#pragma interface

#include "game.h"

struct SkinPoint
{
    SVECTOR pos;
    SVECTOR normal; /* pad: number of the point on the screen */
};

/* Points that move with one of the parts */
struct SkinGroup
{
    const SkinPoint* points;
    u16 count;
    u16 part;
};

struct SkinFace
{
    s16 points[3];
    s16 tpage;
    s16 clut;
    u16 uv[3];
};

struct SkinData
{
    const SkinGroup* groups;
    const SkinFace* faces;
    u16 groupCount;
    u16 faceCount;
};

/* Triangles that join up to three parts of a body */
class Skin : public Task
{
public:
    Ref<ModelNode> node;
    Ref<Model> parts[3];
    const SkinData* data;
    s16 pri; /* is added to the depth */

    /* func_800AC6A4 */
    Skin(Task* parent, u32 id, Model* part0, Model* part1, Model* part2, ModelNode* newNode, const SkinData* newData);
    virtual s32 Update(); /* func_800AC104 */
    virtual ~Skin();      /* func_800AC60C */
};

#endif /* MAIN_SKIN_H */
