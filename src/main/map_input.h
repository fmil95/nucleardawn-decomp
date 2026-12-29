#ifndef MAP_INPUT_H
#define MAP_INPUT_H

#pragma interface

#include "game.h"

/* Screen with the map; only what the input needs */
struct MapScreen {
    u8 unk00[0x58];
    s32 state; /* 1 to 5: go to a row, 7: leave */
    u8 unk5C[0x24];
    s16 hasInput;
    s16 row;
    u8 unk84[0x11];
    s8 isLeaving;
};

extern MapScreen* D_800CDEA0;

/* Reads the pad for the map */
class MapInput : public Task {
public:
    s32 result; /* 2: ends */

    MapInput(Task* parent, u32 id); /* func_800AF958 */
    virtual s32 Update();           /* func_800AF7A4 */
    virtual ~MapInput();            /* func_800AF8F8 */
};

#endif /* MAP_INPUT_H */
