#ifndef GL_20_CARS_H
#define GL_20_CARS_H

#include "game.h"

/* Shapes that things can be tested against; the tables are in a ring */
struct HitTable {
    HitTable* next;
    HitTable* prev;
    u32 bank; /* upper half of the ids */
    u16 users;
    u16 count;
    void** shapes;
};

/* Finds a table by its bank, or by one of its shapes */
inline HitTable* GetBankTable(HitTable* first, u32 bank) {
    HitTable* table = first;

    do {
        if (table->bank == bank) {
            return table;
        }
        table = table->next;
    } while (table != first);
    return NULL;
}

inline HitTable* GetShapeTable(HitTable* first, void** shape) {
    HitTable* table = first;

    do {
        if (shape >= table->shapes && shape < table->shapes + table->count) {
            return table;
        }
        table = table->next;
    } while (table != first);
    return NULL;
}

class HitShape {
public:
    void** ptr;

    HitShape();  /* func_8006C68C */
    ~HitShape(); /* func_8006C638 */

    HitTable* Find(HitTable* first, u32 id);
    HitTable* Free(HitTable* first);
    void Load(HitTable* first, u32 id) {
        if (ptr == NULL || Free(first) != NULL) {
            Find(first, id);
        }
    }
};

struct HitModel {
    Model* model;
};

/* Collision model of an area */
class AreaCollider : public ColliderBase {
public:
    HitModel* model;
    s32 unk58;

    void SetMatrix(Matrix* m) { model->model->local.Copy(m); }
    void func_80076D98(HitShape* shape);
};

struct AreaInfo {
    u8 unk00[0x18];
    AreaCollider* collider;
};

/* Descriptions of the cars */
struct CarPart {
    u16 model; /* 0: end */
    s8 pri;
    u8 node;
};

struct CarNode {
    s16 x;
    s16 y;
    s16 z;
    s16 rx;
    s16 ry;
    s16 rz;
    s32 up; /* how many nodes before it the parent is, -1: end */
};

struct CarInfo {
    CarPart* farParts;
    CarPart* nearParts;
    CarNode* nodes;
    s32 shape;
    u16 unk10;
    u16 unk12;
};

struct CarPos {
    s16 x;
    s16 y;
    s16 z;

    void Set(CarNode* node) {
        x = node->x;
        y = node->y;
        z = node->z;
    }
};

class Car {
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
    u16 unk28;
    u16 unk2A;

    Car();
    ~Car();
    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }

    void Init(CarInfo* info, s32 area, World* world, s32 bank);
    s32 GetArea() { return area; }
    Ref<Model>& GetNode(s32 no) { return nodes[no]; }
    void Free();
    void ShowParts(MATRIX* view);
    void MoveCollider(Matrix* m);
};

class Sky {
public:
    s32 unk00;
    u8 unk04[8];

    Sky();  /* func_800357C0 */
    ~Sky(); /* func_80035774 */
    s32 IsLoaded() { return unk00 != 0; }
    void func_800356E0(ResourceTable* table, u32 id); /* load */
    void func_80034888(ObjList* objects, Vec3* pos);  /* draw */
};

/* Door between two cars */
class CarDoor {
public:
    s32 flag;
    DrawObj parts[3];
    s16 angle;
    s16 speed;
    s16 area;

    CarDoor();
    void Init(Car* car, s32 node, s32 flag, s32 frame, s32 closed, s32 open, s32 isTurned);
    void Free();
    void Update();
};

/* Moves the cars up and down */
class CarMotion {
public:
    s32 unk00;
    u8 unk04[0x10];

    CarMotion();  /* func_800387FC */
    ~CarMotion(); /* func_800387A8 */
    void func_800372C8(s32 speed, Car* cars, s32 count);
    void func_800386CC(void* unk, s32 a, Sky* sky);
    void func_80038614(s32 y);
};

extern "C" {
extern AreaInfo* D_800CA2F4[];
extern HitTable* D_800CA5B8;
extern void* D_800C8008;
extern u8 D_800E9FD0[];
extern u8 D_800E9FE0[];
s32 func_8004E19C(MATRIX* view, s32 radius); /* on the screen */
void func_80037820(s32, ObjList* objects, Matrix* view, void* data);
}

class Cars : public Task {
public:
    CarMotion motion;
    Car* cars;
    u16 count;
    u16 speed;
    u16 kind;

    Cars(Task* parent, s32 id, CarInfo** infos, s32 a, s32 newKind, World* world, Sky* sky, s32 firstArea, s32 bank);
    virtual s32 Update() = 0;
    virtual ~Cars();

    void UpdateCars() {
        Car* car = &cars[count];

        do {
            car--;
            car->ShowParts((MATRIX*)&D_800C8004->unkC4[8]);
            car->MoveCollider(&car->nodes[0]->local);
        } while (cars < car);
    }
    u32 GetFlag(s32 n) { return (flags >> n) & 1; }
};

/* The train the player is in */
class PlayerTrain : public Cars {
public:
    s32 doorCount;
    CarDoor doors[5];
    CarInfo** infos;
    s32 firstArea;
    s32 time; /* until the train is gone */

    PlayerTrain(Task* parent, s32 id, CarInfo** newInfos, s32 a, s32 newKind, World* world, Sky* sky, s32 newFirstArea, s32 bank);
    virtual s32 Update();

    void AddDoors();
    void AddDoors2();
    void FreeDoors();
    void FreeAll() {
        FreeDoors();
        for (s32 i = count; i != 0;) {
            i--;
            cars[i].Free();
        }
    }
    void Reload(s32 isInside) {
        s32 bank = 0x08060000;

        if (isInside == 0) {
            bank = 0x08090000;
        }
        for (s32 i = count; i != 0;) {
            i--;
            cars[i].Init(infos[i], firstArea + i, D_800C8004, bank);
        }
        if (bank == 0x08060000) {
            AddDoors();
        } else {
            AddDoors2();
        }
    }
};

/* Second train beside it */
class OtherTrain : public Cars {
public:
    s32 offset;

    OtherTrain(Task* parent, s32 id, CarInfo** infos, s32 a, World* world, Sky* sky, s32 firstArea);
    virtual s32 Update();
};

class LastCars : public Cars {
public:
    s32 offset;

    LastCars(Task* parent, s32 id, CarInfo** infos, s32 a, World* world, Sky* sky, s32 firstArea);
    virtual s32 Update();
};

#endif /* GL_20_CARS_H */
