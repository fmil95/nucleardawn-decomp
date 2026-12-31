#ifndef MAIN_ARCHIVE_H
#define MAIN_ARCHIVE_H

#include "game.h"

extern "C" void func_8001C9C0(void* dst, const void* src, u32 words); /* copy */

/* Data of a stage. The file starts with the word offsets of its five parts, 0: it does not have it. */
class DataPack
{
public:
    enum { OWNS_DATA = 1, OWN_BUFFER = 2 };

    s32 flags;
    u32 words;
    s32* file;
    s32* data; /* copy of the file */

    DataPack* func_8003C1A0(s32* newFile, u32 size, s32* buffer);
    ~DataPack();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr) { if (ptr != NULL) free3(ptr); }
    void func_8003BF54();
    void func_8003C0C4();
    static DataPack* func_8003C200(s32* file, u32 size, DataPack* buffer);
};

/* A model file with its textures. It starts with the word offsets of the model, of the textures and of their end. */
class ModelPack
{
public:
    enum { OWNS_TEXTURES = 1, OWNS_MODEL = 2, OWN_BUFFER = 4 };

    s32 flags;
    u32 words;
    s32* file;
    s32* textures;
    s32* model;
    s32 textureId;
    s32 modelId;

    ModelPack* func_8003C410(s32* newFile, u32 size, s32* buffer);
    ModelPack(s32* newFile, u32 size);
    ~ModelPack();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr) { if (ptr != NULL) free3(ptr); }
    void func_8003BDBC();
    void func_8003C360();
    static ModelPack* func_8003C4CC(s32* file, u32 size, ModelPack* buffer);
};

class ShortReader
{
public:
    s16 value;
    const s16* next;

    ShortReader();
    ~ShortReader();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr) { if (ptr != NULL) free3(ptr); }
    s16 func_8003C600(const s16* data);
};

extern "C"
{
s32 func_8003C654(const char* name, s32 hasMusic); /* start the file system */
void func_8003C764(s32 mask, const char* format, ...);                /* debug print, removed from the final version */
}

#endif /* MAIN_ARCHIVE_H */
