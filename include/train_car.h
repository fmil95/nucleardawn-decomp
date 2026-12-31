#ifndef TRAIN_CAR_H
#define TRAIN_CAR_H

/* Included by the files of the train and by rails.h */

#include "game.h"

class AreaCollider;

/* Descriptions of the cars */
struct CarPart
{
    u16 model; /* 0: end */
    s8 pri;
    u8 node;
};

struct CarNode
{
    s16 x;
    s16 y;
    s16 z;
    s16 rx;
    s16 ry;
    s16 rz;
    s32 up; /* how many nodes before it the parent is, -1: end */
};

struct CarInfo
{
    const CarPart* farParts;
    const CarPart* nearParts;
    const CarNode* nodes;
    s32 shape;
    u16 unk10;
    u16 unk12;
};

struct CarPos
{
    s16 x;
    s16 y;
    s16 z;

    void Set(const CarNode* node)
    {
        x = node->x;
        y = node->y;
        z = node->z;
    }
};

class Car
{
public:
    s32 area;
    AreaCollider* collider;
    u32 nodeCount;
    Ref<Model>* nodes;
    Ref<ModelNode> root;
    CarPos pos;
    DrawObj* farParts;
    DrawObj* nearParts;
    u16 farCount;
    u16 nearCount;
    s16 back;  /* from the origin to the sides of the car, along the rails */
    s16 front;

    Car();
    ~Car();
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }

    void Init(const CarInfo* info, s32 area, World* world, s32 bank);
    s32 GetArea() { return area; }
    Ref<Model>& GetNode(s32 no) { return nodes[no]; }
    void Free();
    void ShowParts(MATRIX* view);
    void MoveCollider(Matrix* m);
};

#endif /* TRAIN_CAR_H */
