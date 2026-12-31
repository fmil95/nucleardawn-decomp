#ifndef GL_03_GL_03_H
#define GL_03_GL_03_H

#include "game_state.h"
#include "game.h"
#include <libds.h>

/* Message window; the drawn part is its second base class */
class WindowBody
{
public:
#ifdef PLATFORM_PC
    void* vtable; /* first here, last in the PS1's */
#endif
    u8 unk00[0x130];
    s32 flags;
#ifdef PLATFORM_PC
    u8 unk134[8];
#else
    u8 unk134[0xC];
#endif
};

class Window : public Screen, public WindowBody
{
public:
    Window(const char* message, s32, s32);
    virtual ~Window();
};

/* Save data menu */
class SaveMenu
{
public:
    u8 unk00[0x44D4];

    SaveMenu(Task* parent, s32, OrderTable* ot, s32* result, s32* work, s32, s32, s32);
    void* operator new(size_t size) { return malloc3(size); }
};

struct MessagePos
{
    s32 texture;
    s16 x, y;
    s16 scale;
};

/* Asks for the other disc and waits until it is in the drive */
class DiscChange : public Screen
{
public:
    OrderTable* ot;
    FileLoader* loader;
    DebugPrinter* background;
    Window* window;
    s32 answer;
    s32 disc;
    s32 state;
    s32 step;
    s32 textures;
    s32 texData;
    s32 message;
    s32 error;
    s32 unk60;
    s32 keyCount;
    s32 keys[8];
    PolyFT4* prims[2];

    DiscChange(s32 disc, s32 skip);
    virtual s32 Update();
    virtual ~DiscChange();
    void StartSave();
    void Load();
    s32 UpdateDisc();
    void DrawMessages(s32 message, s32 error);
    void InitPrims();
    s32 CheckKeys();
    void ClearKeys();
    void DrawPrim(s32 no);
    void FreePrims();
    s32 FindDiscFile();
    void Unload();
    s32 UpdateSave();
    void EndSave();
    s32 UpdateWindow();
    void CloseWindow();
    void OpenWindow(const char* text);
};

inline OrderTable* GetOrderTable(DiscChange* screen) { return screen->ot; }

extern const char D_80016874[];
extern const char D_80016920[];
extern s32 D_800CA410;

extern "C"
{
void func_8002B368(void* ptr);
s32 func_80044960(void);
void func_801341D0(s32 level, const char* format, ...);
}

#endif /* GL_03_GL_03_H */
