#ifndef MAIN_ENEMY_CREATE_H
#define MAIN_ENEMY_CREATE_H

#include "game.h"
#include "stage.h"
#include "human.h"

/* Enemies look for the player in different frames: how many use each one */
enum { SLOTS = 4, MAX_USERS = 2 };

/* Function of the overlays that creates a kind of enemy */
struct EnemyCreator {
    s32 kind; /* -1: end */
    s32 (*create)(EnemyParam* param, Task* parent, s32 pri);
};

/* What each number of the parameters stands for: weapon and energy */
struct EnemyKind {
    EnemyWork* work;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

/* Effect at a bone */
struct BonePlace {
    s8 no;
    s8 bone;
    s16 x;
    s16 y;
    s16 z;
};

extern "C" {
void func_80058AD8();
void func_80058B48(s32 slot);
s32 func_80058B78(); /* enemies that can still be created */
s32 func_80058BAC();
void func_80058C04();
s32 func_80058C2C(EnemyParam* param, Task* parent, s32 pri); /* create an enemy, 0: it was not possible */
s32 func_80058D28();
void func_80058D30(s32 isStopping, const char* text, ...);
}

extern s32 D_800D847C;
extern s8 D_800C9F18[];
extern EnemyCreator D_800C9A98[];
extern EnemyKind D_800C9E28[];

#endif /* MAIN_ENEMY_CREATE_H */
