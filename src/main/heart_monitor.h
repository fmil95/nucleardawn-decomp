#ifndef MAIN_HEART_MONITOR_H
#define MAIN_HEART_MONITOR_H

#include "game.h"
#include "prim.h"
#include "flat_poly.h"

/* Health of the player in a corner of the screen, as a line of heartbeats */
class HeartMonitor : public Task {
public:
    enum { MAX_LINES = 15 };
    enum { eShown, eClosing, eOpening, eHidden };
    enum { FACE, SPARK };
    enum { MAIN, BACK, LEFT, RIGHT, MAX_PARTS }; /* parts of the picture */

    PrimXY places[MAX_PARTS];
    u8 widths[MAX_PARTS];
    u8 heights[MAX_PARTS];
    LinePrim lines[MAX_LINES][2];
    ModePrim lineModes[MAX_LINES][2];
    ModePrim modes[2];
    QuadPoly pictures[2][2]; /* of the face and of the head of the line */
    QuadPoly sides[2][2];
    FlatPoly back[2];
    Texture sparkTexture;
    Texture sideTexture;
    s32 tpage;
    s32 clut;
    s16 height;            /* of the beats */
    s16 scale;             /* 0x1000: open */
    s8 lights[MAX_LINES];
    s8 left, top, right, bottom; /* picture of the face */
    s8 changeCount;        /* polygons that need the new picture */
    s8 changeBuffer;
    s8 picture;
    s8 lastPicture;
    s8 palette;
    s8 lastPalette;
    s8 head;               /* line that the beat reached */
    s8 isBeating;
    s8 health;             /* 0: good */
    u8 time;
    u8 step;
    PrimXY beats[MAX_LINES][2];

    HeartMonitor(Task* parent, s32 id);
    virtual s32 Update();
    void DrawLines();
    void DrawParts();
    void ChangeFace();
    void Beating();
};

#endif /* MAIN_HEART_MONITOR_H */
