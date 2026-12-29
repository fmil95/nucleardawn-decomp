#ifndef MAIN_SYSTEM_H
#define MAIN_SYSTEM_H

/* Managers that the main program creates; each one keeps itself in a global */

#include "game.h"
#include "draw_screen.h"
#include "matrix_stack.h"

class HeapObj {
public:
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr) {
        if (ptr != NULL) {
            free3(ptr);
        }
    }
};

class Geometry : public HeapObj {
public:
    Geometry();
    ~Geometry();
};

class Graphics : public HeapObj {
public:
    Graphics();
    ~Graphics();
};

/* The children of these run outside of the main loop */
class TimerTask : public Task {
public:
    void UpdateChildren() {
        if (flags & eOddFrame) {
            flags &= ~eOddFrame;
        } else {
            flags |= eOddFrame;
        }
        func_8002D470();
    }
};

/* Runs when an event of the kernel happens; the game has none */
class EventTimer : public TimerTask {
public:
    s32 event;

    virtual s32 Update();
    virtual ~EventTimer();
};

/* Runs at every vertical blank */
class FrameTimer : public TimerTask {
public:
    void (*oldCallback)();

    FrameTimer();
    virtual s32 Update();
    virtual ~FrameTimer();
};

class TimeLimit;

extern Geometry* D_800C762C;
extern Graphics* D_800C7630;
extern FrameTimer* D_800C7650;
extern TimeLimit* D_800C7628;

extern "C" {
void func_8002D7E8(TimeLimit* menu);
}

#endif /* MAIN_SYSTEM_H */
