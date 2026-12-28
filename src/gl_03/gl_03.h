#ifndef GL_03_H
#define GL_03_H

#include "game.h"
#include <libds.h>

/* Message window; the drawn part is its second base class */
class WindowBody {
public:
    u8 unk00[0x130];
    s32 flags;
    u8 unk134[0xC];
};

class WindowTask : public Task {
public:
    s32 unk1C[5];
};

class Window : public WindowTask, public WindowBody {
public:
    Window(const char* message, s32, s32);
    virtual ~Window();
};

/* Save data menu */
class SaveMenu {
public:
    u8 unk00[0x44D4];

    SaveMenu(Task* parent, s32, OrderTable* ot, s32* result, s32* work, s32, s32, s32);
    void* operator new(size_t size) { return malloc3(size); }
};

class Background {
public:
    u8 unk00[0x2C];

    Background(OrderTable* ot);
    ~Background();
    void* operator new(size_t size) { return malloc3(size); }
    void func_800397BC();
};

struct MessagePos {
    s32 texture;
    s16 x, y;
    s16 scale;
};

/* Asks for the other disc and waits until it is in the drive */
class DiscChange : public Screen {
public:
    OrderTable* ot;
    FileLoader* loader;
    Background* background;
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

/* Persistent game state */
struct GameState {
    u8 unk00[4];
    u8 disc;
    u8 unk05;
};

struct FileSystem {
    void func_8003B1E8(const char* name);
};

extern const char D_80016874[];
extern const char D_80016920[];
extern s32 D_800C5628; /* language */
extern char* D_800C562C[];
extern GameState* D_800C5634;
extern FileSystem* D_800C81B4;
extern s32 D_800CA410;

extern "C" {
void func_8001FD9C(Window* window);
void func_8002B368(void* ptr);
s32 func_80044960(void);
void func_801341D0(s32 level, const char* format, ...);
}

#endif /* GL_03_H */
