#ifndef MAIN_STREAM_TASK_H
#define MAIN_STREAM_TASK_H

#include "game.h"

#pragma interface

/* Plays a movie of the table; nothing else runs meanwhile */
class MovieTask : public Screen {
public:
    enum State { eWait, eDelay, eOpen, eSeek, ePlay, eStop, eClose, eFailed };

    s32 unk30;
    s32 time;
    s32 state;
    s32 stateTime;
    s32 unk40;
    s32 options;
    s32 no;
    s32 file;
    s32 length;
    s32 start;
    FileLoader* loader;
    s32 unk5C;

    MovieTask(s32 no, s32 options);
    virtual s32 Update();
    virtual ~MovieTask();
    static void func_8003B1C8(); /* reset the count */
};

/* Plays streamed music of the table */
class MusicTask : public Task {
public:
    enum State { eIdle = -1, eWait, eDelay, eOpen, eSeek, ePlay, eStop, eStopping, eClose, eFailed, eEnd = 100, eEnded };

    s32 time;
    s32 state;
    s32 stateTime;
    s32 unk28;
    s32 no;
    s32 file;
    s32 seconds;
    s32 start;
    s32 channel;
    s32 times;
    s32 isReleased; /* it ends when the music ends */
    s32 usesVolume;
    s32 fadeKind;
    FileLoader* loader;

    MusicTask(s32 no, s32 newUnk28, Task* parent, s32 id);
    virtual s32 Update();
    virtual ~MusicTask();
    static void func_8003B060(); /* reset the count */
    void func_8003AE88(); /* stop and end */
    s32 func_8003AE74();  /* ended */
    void func_8003AE58(s32 unused); /* start */
    void func_8003AE10(s32); /* stop */
};

struct MovieInfo {
    u32 file : 4;
    u32 start : 14;
    u32 length : 14;
};

struct MusicInfo {
    u32 file : 4;
    u32 start : 16;
    u32 : 12;
    u32 seconds : 16;
    u32 channel : 4;
    u32 times : 4; /* 0: for ever */
    u32 usesVolume : 1;
    u32 fadeKind : 2;
};

extern u8 D_800C8024[];        /* packs of the movies */
extern MovieInfo D_800C8034[];
extern u8 D_800C8168[];        /* packs of the music */
extern MusicInfo D_800C816C[];
extern s8 D_800C81AC;          /* number of MusicTask */
extern s8 D_800C81AD;          /* the movie was skipped */
extern s8 D_800C81AE;          /* number of MovieTask */
extern MovieTask* D_800C81B0;
extern MusicTask* D_800D5E70;
extern s32 D_800C8BD8;         /* state of the fade, -1: ended */
extern s8 D_800C9420;          /* speed of the fade of the music */
extern s8 D_800C9421;          /* the volume of the settings is used */

extern "C" {
s32 func_80044960(void);       /* no fade is running */
void func_8002DB28(RECT* rect, s32 r, s32 g, s32 b); /* clear a part of the video memory */
s32 func_8003A94C(s32 no, s32 options); /* show a movie; 1: skipped */
void func_8003AC14(s32 no, s32, Task* parent, s32 id); /* play music */
s32 func_8003AD88(void);       /* music is playing */
void func_8003ADC4(s32);       /* stop the music */
}

#endif /* MAIN_STREAM_TASK_H */
