#ifndef MAIN_STREAM_PLAYER_H
#define MAIN_STREAM_PLAYER_H

/* Included by game.h */

#pragma interface

#include <libds.h>
#include <libcd.h>

/* Buffers of the movie that is decoded */
struct MovieBuffers
{
    u_long* codes[2];   /* variable length codes */
    s32 codeNo;
    u_long* images[2];  /* decoded strip of the picture */
    s32 imageNo;
    RECT frames[2];     /* places of the pictures in the video memory */
    s32 frameNo;
    RECT strip;         /* strip that is decoded */
    s32 isDone;         /* the picture is complete */
    s32 is24Bit;
};

/* Plays movies and music from the disc (cPlayXA in the messages of the game) */
class StreamPlayer : public Task
{
public:
    enum State
    {
        eFailed = -1,
        eReady = 0,
        eStarting = 1,
        eMusic = 4,
        eMovie = 5,
        eMusicEnds = 6,  /* the volume goes down */
        eMovieEnds = 7,
        eFinished = 9
    };

    void (*oldCallback)();
    s32 state;
    CdlATV mix;
    u32 frames : 6;
    u32 : 26;
    s32 fadeInLeft : 1;
    s32 fadeInRight : 1;
    s32 fadeOutLeft : 1;
    s32 fadeOutRight : 1;
    s32 : 28;
    u8 left;            /* volume */
    u8 right;
    s32 first;          /* sectors of the music */
    s32 last;
    s32 place;
    u32 timesPlayed;
    u32 times;
    DslFILTER filter;
    s32 wasDithered;
    s32 width;
    s32 height;
    DslLOC retryPos;
    DslLOC pos;
    s32 channel;
    s32 lastFrame;
    s32 frame;
    s32 hiddenFrames;   /* until the picture is shown */
    s32 lockedFrames;   /* until the movie can be skipped */

    StreamPlayer(Task* parent);                /* func_8004BB20 */
    virtual s32 Update();                      /* func_8004BFBC */
    virtual ~StreamPlayer();                   /* func_8004D5A4 */
    void func_8004BC6C(DslLOC pos, s32 channel, s32 last, u32 x, s32 y); /* movie */
    void func_8004BEB0();                      /* decode the next picture */
    void func_8004C260();                      /* fade out */
    void func_8004C304();                      /* stop */
    u_long* func_8004C634(MovieBuffers* movie); /* wait for the next picture */
    s32 func_8004CEA4();                       /* it is silent */
    s32 func_8004CEF0();                       /* it has the full volume */
    s32 func_8004CF64(u8* volume, s32 speed);
    s32 func_8004CF90(u8* volume, s32 speed);
    s32 func_8004CFF8(u8 mode, u8 command);   /* start the music */
    void func_8004D0F8(DslLOC* pos);           /* start to read */
    void func_8004D17C(MovieBuffers* movie);   /* wait for the decoder */
    s32 func_8004D23C(MovieBuffers* movie);    /* read a picture; -1: time out */
    void func_8004D2E8(DslLOC* pos, void (*callback)());
    void func_8004D364(MovieBuffers* movie, s32 x0, s32 y0, s32 x1, s32 y1);
    s32 func_8004D3F8();                       /* state */
    void func_8004D404();                      /* clear the screen */
    void func_8004D480(DslLOC pos, s32 channel, s32 length, s32 times); /* music */
    s32 func_8004D584();                       /* -1: it can not start */
};

#endif /* MAIN_STREAM_PLAYER_H */
