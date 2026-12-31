#include "main/archive.h"
#include "main/system.h"

static inline s32* AllocWords(u32 count)
{
    return (s32*)malloc3(count * 4);
}

static inline s32 HasModel(s32* file)
{
    return file[0] != 0;
}

/* When there are textures after it */
static inline s32 GetModelWords(s32* file)
{
    return file[1] - file[0];
}

void ModelPack::func_8003BDBC()
{
    s32* newModel;
    s32* end;
    s32* newTextures;
    u32 size;

    newModel = file[0] != 0 ? file + file[0] : NULL;
    if (file[1] != 0 && file[2] != 0)
    {
        newTextures = file + file[1];
        end = file + file[2];
    }
    else
    {
        newTextures = end = NULL;
    }

    if (newModel != NULL)
    {
        if (newTextures != NULL)
        {
            size = ((u32)newTextures - (u32)newModel) / 4;
        }
        else
        {
            size = words - ((u32)newModel - (u32)file) / 4;
        }
        if (model == NULL)
        {
            model = AllocWords(size);
            flags |= OWNS_MODEL;
        }
        func_8001C9C0(model, newModel, size);
        modelId = (s32)D_800C7664->func_8003183C((ModelFile*)model);
    }
    else
    {
        modelId = 0;
        model = NULL;
    }
    if (newTextures != NULL)
    {
        u32 count = ((s32)end - (s32)newTextures) / 4;
        if (textures == NULL)
        {
            textures = AllocWords(count);
            flags |= OWNS_TEXTURES;
        }
        func_8001C9C0(textures, newTextures, count);
        textureId = (s32)D_800C765C->func_8002F1A4((TextureFile*)textures, (u32*)end);
    }
    else
    {
        textureId = 0;
        textures = NULL;
    }
}

void DataPack::func_8003BF54()
{
    s32* d = data;

    if (d[0] != 0)
    {
        D_800C9448->func_8005124C((d + d[0])[1]);
    }
    if (d[1] != 0)
    {
        D_800C9448->func_8005124C((d + d[1])[1]);
    }
    if (d[2] != 0)
    {
        D_800C944C->func_8005124C((d + d[2])[1]);
    }
    if (d[3] != 0)
    {
        D_800C9444->func_8005124C((d + d[3])[1]);
    }
    if (d[4] != 0)
    {
        D_800C9444->func_8005124C((d + d[4])[1]);
    }
    if (flags & OWNS_DATA)
    {
        if (data != NULL)
        {
            free3(data);
        }
    }
}

DataPack::~DataPack()
{
    func_8003BF54();
}

void DataPack::func_8003C0C4()
{
    s32* d;

    func_8001C9C0(data, file, words);
    d = data;
    if (d[0] != 0)
    {
        D_800C9448->func_80051364(d + d[0]);
    }
    if (d[1] != 0)
    {
        D_800C9448->func_80051364(d + d[1]);
    }
    if (d[2] != 0)
    {
        D_800C944C->func_80051364(d + d[2]);
    }
    if (d[3] != 0)
    {
        D_800C9444->func_80051364(d + d[3]);
    }
    if (d[4] != 0)
    {
        D_800C9444->func_80051364(d + d[4]);
    }
}

DataPack* DataPack::func_8003C1A0(s32* newFile, u32 size, s32* buffer)
{
    file = newFile;
    words = size / 4;
    if (buffer == NULL)
    {
        flags = OWNS_DATA;
        data = AllocWords(words);
    }
    else
    {
        flags = 0;
        data = buffer;
    }
    func_8003C0C4();
    return this;
}

DataPack* DataPack::func_8003C200(s32* file, u32 size, DataPack* buffer)
{
    DataPack* pack;

    if (buffer == NULL)
    {
        DataPack* mem = (DataPack*)AllocWords(size / 4 + sizeof(DataPack) / 4);
        pack = mem->func_8003C1A0(file, size, (s32*)(mem + 1));
    }
    else
    {
        pack = buffer->func_8003C1A0(file, size, (s32*)(buffer + 1));
        pack->flags |= OWN_BUFFER;
    }
    return pack;
}

static inline void Unload(ModelPack* self)
{
    if (self->textureId != 0)
    {
        D_800C765C->func_8002F164((TextureFile*)self->textureId);
        if (self->flags & ModelPack::OWNS_TEXTURES)
        {
            if (self->textures != NULL)
            {
                free3(self->textures);
            }
        }
    }
    if (self->modelId != 0)
    {
        D_800C7664->func_80031D18((ModelFile*)self->modelId);
        if (self->flags & ModelPack::OWNS_MODEL)
        {
            if (self->model != NULL)
            {
                free3(self->model);
            }
        }
    }
}

ModelPack::~ModelPack()
{
    Unload(this);
}

void ModelPack::func_8003C360()
{
    Unload(this);
}

ModelPack* ModelPack::func_8003C410(s32* newFile, u32 size, s32* buffer)
{
    file = newFile;
    words = size / 4;
    flags = 0;
    if (HasModel(file))
    {
        model = buffer;
        textures = buffer + GetModelWords(file);
    }
    else
    {
        model = NULL;
        textures = buffer;
    }
    func_8003BDBC();
    return this;
}

ModelPack::ModelPack(s32* newFile, u32 size)
{
    file = newFile;
    words = size / 4;
    flags = 0;
    model = NULL;
    textures = NULL;
    func_8003BDBC();
}

ModelPack* ModelPack::func_8003C4CC(s32* file, u32 size, ModelPack* buffer)
{
    ModelPack* pack;
    s32 header = sizeof(ModelPack) / 4;

    if (buffer == NULL)
    {
        s32 textureWords = 0;
        u32 modelWords = 0;
        u32 words = size / 4;
        s32* newModel;
        s32* end;
        s32* newTextures;

        newModel = file[0] != 0 ? file + file[0] : NULL;
        if (file[1] != 0 && file[2] != 0)
        {
            newTextures = file + file[1];
            end = file + file[2];
        }
        else
        {
            newTextures = end = NULL;
        }

        if (newModel != NULL)
        {
            if (newTextures != NULL)
            {
                modelWords = ((u32)newTextures - (u32)newModel) / 4;
            }
            else
            {
                modelWords = words - ((u32)newModel - (u32)file) / 4;
            }
        }
        if (newTextures != NULL)
        {
            textureWords = ((s32)end - (s32)newTextures) / 4;
        }
        ModelPack* mem = (ModelPack*)AllocWords(textureWords + modelWords + header);
        pack = mem->func_8003C410(file, size, (s32*)mem + header);
    }
    else
    {
        pack = buffer->func_8003C410(file, size, (s32*)buffer + header);
        pack->flags |= OWN_BUFFER;
    }
    return pack;
}

s16 ShortReader::func_8003C600(const s16* data)
{
    value = *data++;
    next = data;
    return value;
}

ShortReader::~ShortReader()
{
}

ShortReader::ShortReader()
{
}

#include "new.h"

s32 func_8003C654(const char* name, s32 hasMusic)
{
    func_8003C764(4, "Ho_FInit Start\n");
    D_800C81B4 = new FileSystem(80);
    func_8003C764(4, "..FileSys Init\n");
    if (name != NULL)
    {
        D_800C9430 = new DiscDrive;
        D_800C9430->func_800510A4();
    }
    else
    {
        func_8003C764(4, "..Error:Can't Use FileSystem\n");
        D_800C9430 = NULL;
    }
    D_800C9430->hasMusic = hasMusic;
    if (hasMusic != 0)
    {
        func_8003C764(4, "..Error:Can't Use Movie & Music\n");
    }
    if (D_800C9430 != NULL)
    {
        D_800C81B4->func_8003B1E8(name);
    }
    else
    {
        D_800C81B4 = NULL;
    }
    func_8003C764(4, "Ho_FInit End\n");
    return 0;
}

void func_8003C764(s32 mask, const char* format, ...)
{
}
