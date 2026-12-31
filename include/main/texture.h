#ifndef MAIN_TEXTURE_H
#define MAIN_TEXTURE_H

/* Included by game.h */

struct TextureInfo
{
    u8 mode; /* 0: 4 bit, 1: 8 bit, 2: 16 bit */
    u16 clut;
    u16 tpage;
    u8 u, v;
    s16 w, h;

    s32 GetWidth();
    s32 GetHeight();
    /* Place in the video memory */
    s32 GetX() { return (u >> (2 - mode)) + ((tpage << 6) & 0x3FF); }
    s32 GetY() { return v + ((tpage << 4) & 0x100); }
};

typedef ResourceList<TextureInfo> TextureFile;

class TextureTable : public TextureFile
{
public:
    TextureTable();
    ~TextureTable();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    TextureFile* func_8002F164(TextureFile* file); /* remove */
    TextureFile* func_8002F184(u32 id);                          /* the same */
    /* Add; the pictures in the format of the SDK, with "EOF" behind, go to the video memory */
    TextureFile* func_8002F1A4(void* data, u32* pictures);
};

extern TextureTable* D_800C765C;

class Texture : public ResourceRef<TextureInfo>
{
public:
    Texture();
    ~Texture();
    TextureFile* func_8002F074(TextureFile* table, u32 id); /* load */
    TextureFile* func_8002F054(TextureFile* table);         /* free */
    s16 GetWidth() { return info->w << (2 - info->mode); }
    s16 GetHeight() { return info->h; }
    s32 GetClut() { return info->clut; }
    s32 GetClut(s32 no) { return info->clut + (no << 6); }
    void Load(u32 id) { func_8002F074(D_800C765C, id); }
};

#endif /* MAIN_TEXTURE_H */
