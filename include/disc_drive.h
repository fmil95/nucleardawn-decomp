#ifndef DISC_DRIVE_H
#define DISC_DRIVE_H

/* Included by game.h */

#pragma interface

#include <libds.h>

#include "stream_player.h"

/* File to read */
struct DiscRequest {
    enum { eWaiting = 1, eReading, eReplacing, eReplaced, eNotFound, eStopping, eDone };

    s32 size;
    s32 pos; /* DslLOC */
    u8* address;
    s32 state;
    s32 id;
    DiscRequest* next;
};

/* State of the drive while it reads */
struct DiscRead {
    DslLOC pos;
    u8* address;
    u32 size; /* that is left */
    u8 state; /* of a DiscRequest */
};

/* Reads files in the background (cFileSys in the messages of the game) */
class DiscDrive {
public:
    enum { NO_PRIORITY = 0xFFFF, PRIORITIES = 5, MAX_REQUESTS = 16 };
    enum State { eIdle, ePlaying, eStopped, eStarting };

    s16 isStarted;
    s16 state;
    s32 counts[PRIORITIES];
    DiscRequest* first[PRIORITIES];
    DiscRequest* last[PRIORITIES];
    s32 priority; /* of the running request */
    DiscRequest* running;
    s32 streamState;
    s32 hasMusic; /* task that owns the player of movies and music */
    StreamPlayer* player;
    u8 unk54[0x808];

    DiscDrive(); /* func_80051170 */
    s32 func_8004FFE4(); /* read again the running request, 0: it did */
    s32 func_80050144(s32 id, s32 pri); /* cancel. 1: it is being read */
    void func_8005026C(); /* end of a request: start the next one */
    s32 func_80050384(DiscRequest* request, s32 pri); /* start a request. 1: it was running */
    static void func_800504E0(u8 intr, u8* result, u_long* count); /* a sector is ready */
    static s32 func_800506A4(s32 state); /* letter of a state */
    static void func_8005072C(u8 intr, u8* result); /* the drive starts to read */
    static s32 func_80050804(); /* frames since the last sector */
    s32 func_80050868(); /* disc type */
    s32 func_800508F4();
    s32 func_80050964(); /* 0: a disc was inserted */
    s32 func_800509E0(); /* the cover is closed */
    s32 func_80050A04(); /* stop the motor. 0: it did */
    s32 func_80050A98(); /* state of the player */
    s32 func_80050B74(); /* pause the player */
    s32 func_80050BB4(); /* stop the player */
    s32 func_80050C24(DslLOC pos, s32 length, s32 start, s32 x, s32 y); /* play a movie. 1: it can not */
    s32 func_80050D38(DslLOC pos, s32 channel, s32 seconds, s32 volume); /* play music. 1: it can not */
    s32 func_80050E54(DiscRequest* request); /* state of a request */
    s32 func_80050F18(DiscRequest* request, s32 pri); /* add. 1: too many */
    s32 func_80051020(s32 id, s32 pri, s32 size, DslLOC pos, u8* address); /* add */
    DiscRequest* func_80051064(s32 id, s32 pri); /* find */
    void func_800510A4(); /* start the drive */
};

extern DiscDrive* D_800C9430;
extern DiscRead D_800C9434;
extern s32 D_800D8444; /* time of the last sector */

#endif /* DISC_DRIVE_H */
