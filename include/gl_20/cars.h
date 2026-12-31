#ifndef GL_20_CARS_H
#define GL_20_CARS_H

#include "game.h"
#include "hit_table.h"

#include "train_car.h"
#include "main/rails.h"
#include "main/ground.h"

/* Door between two cars */
class CarDoor
{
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

extern "C"
{
extern RailShape D_800E9FD0;
extern RailShape D_800E9FE0;
s32 func_8004E19C(MATRIX* view, s32 radius); /* on the screen */
}

class Cars : public Task
{
public:
    RailRide ride;
    Car* cars;
    u16 count;
    u16 speed;
    u16 kind;

    Cars(Task* parent, s32 id, CarInfo** infos, s32 a, s32 newKind, World* world, Ground* ground, s32 firstArea, s32 bank);
    virtual s32 Update() = 0;
    virtual ~Cars();

    void UpdateCars()
    {
        Car* car = &cars[count];

        do
        {
            car--;
            car->ShowParts((MATRIX*)&D_800C8004->unkC4[8]);
            car->MoveCollider(&car->nodes[0]->local);
        } while (cars < car);
    }
    u32 GetFlag(s32 n) { return (flags >> n) & 1; }
};

/* The train the player is in */
class PlayerTrain : public Cars
{
public:
    s32 doorCount;
    CarDoor doors[5];
    CarInfo** infos;
    s32 firstArea;
    s32 time; /* until the train is gone */

    PlayerTrain(Task* parent, s32 id, CarInfo** newInfos, s32 a, s32 newKind, World* world, Ground* ground, s32 newFirstArea, s32 bank);
    virtual s32 Update();

    void AddDoors();
    void AddDoors2();
    void FreeDoors();
    void FreeAll()
    {
        FreeDoors();
        for (s32 i = count; i != 0;)
        {
            i--;
            cars[i].Free();
        }
    }
    void Reload(s32 isInside)
    {
        s32 bank = 0x08060000;

        if (isInside == 0)
        {
            bank = 0x08090000;
        }
        for (s32 i = count; i != 0;)
        {
            i--;
            cars[i].Init(infos[i], firstArea + i, D_800C8004, bank);
        }
        if (bank == 0x08060000)
        {
            AddDoors();
        }
        else
        {
            AddDoors2();
        }
    }
};

/* Second train beside it */
class OtherTrain : public Cars
{
public:
    s32 offset;

    OtherTrain(Task* parent, s32 id, CarInfo** infos, s32 a, World* world, Ground* ground, s32 firstArea);
    virtual s32 Update();
};

class LastCars : public Cars
{
public:
    s32 offset;

    LastCars(Task* parent, s32 id, CarInfo** infos, s32 a, World* world, Ground* ground, s32 firstArea);
    virtual s32 Update();
};

#endif /* GL_20_CARS_H */
