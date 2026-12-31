#ifndef MAIN_GAME_SOUND_H
#define MAIN_GAME_SOUND_H

#pragma interface

#include "game.h"
#include "main/file_loader.h"
#include "main/sound_player.h"

/* Loads the banks and the tunes from the disc while the game runs */
class GameSound : public SoundPlayer
{
public:
    enum { VOICES = 4, TUNE_QUEUE = 4, BANK_QUEUE = 8, MEMORIES = 2, BANK_MEMORIES = 7, FILES = 255 };

    struct TuneRequest
    {
        s32 no;
        void* address;
    };
    struct BankRequest
    {
        s32 no;
        void* address;
        u32 buffer; /* where the file is loaded */
    };

    FileLoader* loader;
    s32 pack;
    u32** files; /* that are loaded */
    void** tuneMemory;
    void** bankMemory;
    s32 tuneEnd;
    s32 tuneStart;
    TuneRequest tuneRequests[TUNE_QUEUE];
    s32 bankEnd;
    s32 bankStart;
    BankRequest bankRequests[BANK_QUEUE];
    Voice voices[VOICES];
    s32 bankState;
    s32 bankNo;
    s32 bankFile;
    s32 unk12C;
    u32 bankBuffer;
    void* bankAddress;
    s32 tuneState;
    s32 tuneBank;
    s32 tuneNo;
    s32 tuneFile;

    GameSound(Task* parent, s32 id); /* func_8006C890 */
    virtual s32 Update();            /* func_8006CFA8 */
    virtual ~GameSound();            /* func_8006CA08 */
    virtual void func_80036CC4(s32 newPack, void* newBanks, void* newTunes, void* newSounds); /* func_8006D328 */
    virtual s32 func_80036E7C(s32 no, s32 address, s32 buffer); /* func_8006D20C: load a bank */
    virtual s32 func_80036E74();                                /* func_8006D408 */
    virtual void func_80036E6C(s32 no);                         /* func_8006D19C: close a bank */
    virtual s32 func_80036E64(s32 no, s32 address);             /* func_8006D0DC: load a tune */
    virtual s32 func_80036E5C();                                /* func_8006D3E8 */
    virtual void func_80036E54(s32 no);                         /* func_8006D044: close a tune */
    virtual s32 func_80036E4C(s32 no);                          /* func_8006D3D8: a voice */
    virtual void func_80036E44();                               /* func_8006CFEC */
    s32 func_8006CBA0(); /* load the banks */
    s32 func_8006CE04(); /* load the tunes */
    s32 func_8006D020(); /* tunes that wait */
    s32 func_8006D178(); /* banks that wait */
};

extern s8 D_800C7FFC; /* the sound works without its task */
extern s32 D_800CA5BC;

extern "C"
{
s32 func_8006D43C();
}

#endif /* MAIN_GAME_SOUND_H */
