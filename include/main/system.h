#ifndef MAIN_SYSTEM_H
#define MAIN_SYSTEM_H

/* Managers that the main program creates; each one keeps itself in a global */

#include "game.h"
#include "main/draw_screen.h"
#include "main/matrix_stack.h"
#include "main/geometry.h"
#include "main/graphics.h"
#include "main/frame_timer.h"

class TimeLimit;

extern TimeLimit* D_800C7628;

extern "C"
{
void func_8002D7E8(TimeLimit* menu);
}

#endif /* MAIN_SYSTEM_H */
