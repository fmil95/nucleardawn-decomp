#ifndef MAIN_SCENE_INFO_H
#define MAIN_SCENE_INFO_H

#pragma interface

#include "game.h"
#include "main/file_loader.h"
#include "main/file_index.h"
#include "main/ground.h"
#include "main/rails.h"
#include "main/debug_printer.h"
#include "main/archive.h"
#include "main/hit_files.h"

extern HitModelTable* D_800CA5B4;

/* Kind of a file, as it is in the list */
struct FileKind
{
    u32 kind : 15;
    u32 isCommon : 1; /* not loaded at the start */
    u32 unused : 16;
};

/* Files of a scene: a pack of the disc with a list of what each file is */
class SceneInfo
{
public:
    /* Kinds of the files */
    enum
    {
        eModels = 0,
        eModelIndex = 1,
        eMotions = 2,
        eTexture = 3, /* the pictures are in the next file */
        eGround = 10,
        eShapes = 12,
        eMotionLists = 16,
        eHitModels = 17,
        eRails = 22,
        eDataPack = 23,
        eModelPack = 24
    };

    s32 unk00;
    ShortReader* kinds; /* of the files */
    FileLoader* loader;
    s32 pack;
    s32** data; /* of the files */
    s32* cameraData;
    void* unk18;
    s32* cameraBuffer;
    s32 cameraFile; /* -1: none */

    SceneInfo(s32 unused = -1); /* func_8007F728 */
    ~SceneInfo(); /* func_8007F6B4 */
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }

    s32 func_8007DAB8(s32 newPack, s32 isStart);                              /* load the scene, 1: done */
    s32 func_8007DDF4(s32 count, s32* files, s32 isStart, u32* addresses);    /* load files, 1: done */
    void func_8007ECDC();                                                     /* free the scene */
    void func_8007EE5C(s32 count, s32* files, s32 unused);                    /* free files */
    s32 func_8007F174();                                                      /* wait for the camera, 0: no memory */
    s32 func_8007F414();                                                      /* 1: the camera is loaded */
    void func_8007F488();                                                     /* stop loading the camera */
    void func_8007F55C();                                                     /* close its files */
    void func_8007F5B4();
    void func_8007F60C(s32 file);                                             /* start loading a camera */

    void LoadFile(s32* files, u32* addresses, s32 priority);
    void StartFile(s32* files, u32* addresses, s32 priority);
    void EndFile(s32* files, u32* addresses);
    s32 IsNeeded(s32 kind) { return !((FileKind*)&kind)->isCommon; }
    s32 GetCount() { return kinds->value; }
    s32 GetKind(s32 no) { return kinds->next[no] & 0x7FFF; }
};

#endif /* MAIN_SCENE_INFO_H */
