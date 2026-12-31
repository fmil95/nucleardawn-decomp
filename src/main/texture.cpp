#include "game.h"
#include "main/texture.h"

TextureTable* D_800C765C = NULL;

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

#define TIM_END 0x464F45 /* "EOF" */

TextureFile* Texture::func_8002F054(TextureFile* table) { return Release(table); }

TextureFile* Texture::func_8002F074(TextureFile* table, u32 id)
{
    if (info != NULL)
    {
        if (Release(D_800C765C) == NULL)
        {
            return NULL;
        }
    }
    return Set(table, id);
}

Texture::~Texture() { func_8002F054(D_800C765C); }

Texture::Texture() {}

TextureFile* TextureTable::func_8002F164(TextureFile* file) { return Remove(file); }

TextureFile* TextureTable::func_8002F184(u32 id) { return RemoveId(id); }

/* Size of a block of a picture, with its header */
static inline s32 GetBlockSize(const RECT* rect) { return (rect->w * rect->h + 1) / 2 * 4 + 12; }

TextureFile* TextureTable::func_8002F1A4(void* data, u32* pictures)
{
    TextureFile* file;
    TIM_IMAGE image;

    ((TextureFile*)data)->items = (TextureInfo*)(sizeof(TextureFile) / 4);
    file = (TextureFile*)data;
    if (Add(file) == NULL)
    {
        return NULL;
    }
    while ((*pictures & 0xFFFFFF) != TIM_END)
    {
        while (OpenTIM((u_long*)pictures) != 0)
        {
        }
        while (ReadTIM(&image) == NULL)
        {
        }
        pictures += 2;
        if (image.caddr != NULL)
        {
            pictures = (u32*)((u8*)pictures + GetBlockSize(image.crect));
        }
        if (image.paddr != NULL)
        {
            LoadImage(image.prect, image.paddr);
            pictures = (u32*)((u8*)pictures + GetBlockSize(image.prect));
        }
        if (image.caddr != NULL)
        {
            LoadImage(image.crect, image.caddr);
        }
    }
    DrawSync(0);
    return file;
}

TextureTable::~TextureTable()
{
    D_800C765C = NULL;
    func_800450AC();
}

TextureTable::TextureTable() { D_800C765C = this; }

#include "resource_list_code.h"
