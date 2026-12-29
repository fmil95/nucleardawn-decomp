#ifndef MAP_INPUT_H
#define MAP_INPUT_H

#pragma interface

#include "menu_work.h"

/* Reads the pad for the map */
class MapInput : public Task {
public:
    s32 result; /* 2: ends */

    MapInput(Task* parent, u32 id); /* func_800AF958 */
    virtual s32 Update();           /* func_800AF7A4 */
    virtual ~MapInput();            /* func_800AF8F8 */
};

#endif /* MAP_INPUT_H */
