#pragma implementation
#include "main/scene_info.h"
#include "resource_list_code.h"

extern ShapeTable* D_800CA5B8;

#define PICTURE_BUFFER PSX_WORK(0x800EB000)
#define CAMERA_BUFFER PSX_WORK(0x800F8000)

static s16 D_800D8904; /* step of the scene */
static s16 D_800D8906; /* number of files to load */
static s32* D_800D8908; /* the first file */
static s32* D_800D890C; /* files to load */
static s16 D_800D8910; /* step of the file */
static s16 D_800D8912; /* file in the list */
static s32* D_800D8914; /* its data */
static s32* D_800D8918; /* the pictures of a texture */

/* Prints nothing in this version */
inline void func_8007F754(s32 mask, const char* format, ...) {}

/* Starts to load a file: to the given address or to the heap */
inline void SceneInfo::LoadFile(s32* files, u32* addresses, s32 priority)
{
    if (addresses == NULL || addresses[D_800D8912] == 0)
    {
        D_800D8914 = (s32*)loader->func_8003B5A4(files[D_800D8912], priority);
    }
    else
    {
        D_800D8914 = (s32*)loader->func_8003B3C8(files[D_800D8912], priority, addresses[D_800D8912]);
    }
}

inline void SceneInfo::StartFile(s32* files, u32* addresses, s32 priority)
{
    LoadFile(files, addresses, priority);
    D_800D8910 = 1;
}

/* What is at an address is not of the loader */
inline void SceneInfo::EndFile(s32* files, u32* addresses)
{
    if (addresses != NULL && addresses[D_800D8912] != 0)
    {
        loader->func_8003B848(files[D_800D8912]);
    }
    D_800D8910 = -1;
}

s32 SceneInfo::func_8007DAB8(s32 newPack, s32 isStart)
{
    if (isStart == 1)
    {
        D_800D8904 = 0;
        return 0;
    }

    s32 result = 0;

    switch (D_800D8904)
    {
    case 0:
        pack = newPack;
        loader = new FileLoader;
        kinds = new ShortReader;
        D_800D8904 = 1;
        /* fallthrough */
    case 1:
        if (loader->func_8003BC08(pack))
        {
            if (D_800C8014 != NULL)
            {
                D_800C8014->func_80038DF4(1, "File Open fault\n");
            }
            func_8007F754(1, "File Open fault\n");
            return result;
        }
        D_800D8904 = 2;
        break;
    case 2:
        if (loader->func_8003BB94() == 0)
        {
            D_800D8908 = (s32*)loader->func_8003B5A4(0, 1);
            D_800D8904 = 3;
        }
        break;
    case 3:
        if (loader->func_8003B760(0) == 7)
        {
            s32* file = D_800D8908;

            unk00 = *file++;
            kinds->func_8003C600((s16*)file);
            D_800D8904 = 4;
        }
        break;
    case 4:
    {
        data = (s32**)malloc3(kinds->value * 4);
        for (s32 i = 0; i < GetCount(); i++)
        {
            data[i] = NULL;
        }
        data[0] = D_800D8908;
        D_800D890C = (s32*)malloc3(kinds->value * 4);
        D_800D8906 = 0;
        for (s32 i = 1; i < GetCount(); i++)
        {
            if (IsNeeded(kinds->next[i]))
            {
                if (GetKind(i) != eGround)
                {
                    D_800D890C[D_800D8906++] = i;
                    if (GetKind(i) == eTexture)
                    {
                        i++;
                    }
                }
            }
        }
        func_8007DDF4(D_800D8906, D_800D890C, 1, NULL);
        D_800D8904 = 5;
    }
        /* fallthrough */
    case 5:
        if (func_8007DDF4(D_800D8906, D_800D890C, 0, NULL))
        {
            if (D_800D890C != NULL)
            {
                free3(D_800D890C);
            }
            D_800D8904 = 6;
            result = 1;
        }
        break;
    default:
        result = 1;
        break;
    }
    return result;
}

s32 SceneInfo::func_8007DDF4(s32 count, s32* files, s32 isStart, u32* addresses)
{
    s32 priority = 1;

    if (isStart == 1)
    {
        D_800D8910 = 0;
        D_800D8912 = 0;
        return 0;
    }
again:
    if (D_800D8912 >= count)
    {
        return 1;
    }

    s32 fileNo = files[D_800D8912];

    if (fileNo == 0)
    {
        D_800D8912++;
        goto again;
    }

    switch (GetKind(fileNo))
    {
    case eModels:
        switch (D_800D8910)
        {
        case 0:
            StartFile(files, addresses, priority);
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                data[files[D_800D8912]] = (s32*)D_800C7664->func_8003183C(D_800D8914);
                EndFile(files, addresses);
            }
            break;
        }
        break;
    case eModelIndex:
        switch (D_800D8910)
        {
        case 0:
            StartFile(files, addresses, priority);
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                D_800C9448->func_80051364(D_800D8914);
                data[files[D_800D8912]] = D_800D8914;
                EndFile(files, addresses);
            }
            break;
        }
        break;
    case eMotions:
        switch (D_800D8910)
        {
        case 0:
            StartFile(files, addresses, priority);
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                D_800C9444->func_80051364(D_800D8914);
                data[files[D_800D8912]] = D_800D8914;
                EndFile(files, addresses);
            }
            break;
        }
        break;
    case eTexture:
        switch (D_800D8910)
        {
        case 0:
            LoadFile(files, addresses, priority);
            D_800D8918 = (s32*)PICTURE_BUFFER;
            loader->func_8003B3C8(files[D_800D8912] + 1, priority, PICTURE_BUFFER);
            D_800D8910 = 1;
            break;
        case 1:
        {
            s32 isLoaded = 0;

            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                isLoaded = loader->func_8003B760(files[D_800D8912] + 1) == 7;
            }
            if (isLoaded)
            {
                DrawSync(0);
                data[files[D_800D8912]] = (s32*)D_800C765C->func_8002F1A4(D_800D8914, (u32*)D_800D8918);
                loader->func_8003B848(files[D_800D8912] + 1);
                EndFile(files, addresses);
            }
            break;
        }
        }
        break;
    case eShapes:
        switch (D_800D8910)
        {
        case 0:
            StartFile(files, addresses, priority);
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                data[files[D_800D8912]] = (s32*)D_800CA5B8->func_8006C6B4((ShapeFile*)D_800D8914);
                EndFile(files, addresses);
            }
            break;
        }
        break;
    case eMotionLists:
        switch (D_800D8910)
        {
        case 0:
            StartFile(files, addresses, priority);
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                D_800C944C->func_80051364(D_800D8914);
                data[files[D_800D8912]] = D_800D8914;
                EndFile(files, addresses);
            }
            break;
        }
        break;
    case eGround:
        switch (D_800D8910)
        {
        case 0:
            if (addresses == NULL || addresses[D_800D8912] == 0)
            {
                D_800D8914 = (s32*)loader->func_8003B3C8(files[D_800D8912], priority, PICTURE_BUFFER);
            }
            else
            {
                D_800D8914 = (s32*)loader->func_8003B3C8(files[D_800D8912], priority, addresses[D_800D8912]);
            }
            D_800D8910 = 1;
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                DrawSync(0);
                data[files[D_800D8912]] = (s32*)D_800C7FF8->func_8003537C((GroundFile*)D_800D8914)->id;
                loader->func_8003B848(files[D_800D8912]);
                D_800D8910 = -1;
            }
            break;
        }
        break;
    case eHitModels:
        switch (D_800D8910)
        {
        case 0:
            StartFile(files, addresses, priority);
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                data[files[D_800D8912]] = (s32*)D_800CA5B4->func_8006C45C((HitModelFile*)D_800D8914);
                EndFile(files, addresses);
            }
            break;
        }
        break;
    case eRails:
        switch (D_800D8910)
        {
        case 0:
            StartFile(files, addresses, priority);
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                data[files[D_800D8912]] = (s32*)D_800C8008->func_800371B4((RailFile*)D_800D8914)->id;
                EndFile(files, addresses);
            }
            break;
        }
        break;
    case eDataPack:
        switch (D_800D8910)
        {
        case 0:
            D_800D8914 = (s32*)loader->func_8003B3C8(files[D_800D8912], priority, PICTURE_BUFFER);
            D_800D8910 = 1;
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                DataPack* file;

                loader->func_8003B848(files[D_800D8912]);
                if (addresses != NULL && addresses[D_800D8912] != 0)
                {
                    file = (new DataPack)->func_8003C1A0(D_800D8914, loader->func_8003BB30(files[D_800D8912]), (s32*)addresses[D_800D8912]);
                }
                else
                {
                    file = DataPack::func_8003C200(D_800D8914, loader->func_8003BB30(files[D_800D8912]), NULL);
                }
                data[files[D_800D8912]] = (s32*)file;
                D_800D8910 = -1;
            }
            break;
        }
        break;
    case eModelPack:
        switch (D_800D8910)
        {
        case 0:
            D_800D8914 = (s32*)loader->func_8003B3C8(files[D_800D8912], priority, PICTURE_BUFFER);
            D_800D8910 = 1;
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                ModelPack* file;

                loader->func_8003B848(files[D_800D8912]);
                if (addresses != NULL && addresses[D_800D8912] != 0)
                {
                    file = ModelPack::func_8003C4CC(D_800D8914, loader->func_8003BB30(files[D_800D8912]), (ModelPack*)addresses[D_800D8912]);
                }
                else
                {
                    file = ModelPack::func_8003C4CC(D_800D8914, loader->func_8003BB30(files[D_800D8912]), NULL);
                }
                data[files[D_800D8912]] = (s32*)file;
                D_800D8910 = -1;
            }
            break;
        }
        break;
    default:
        switch (D_800D8910)
        {
        case 0:
            StartFile(files, addresses, priority);
            break;
        case 1:
            if (loader->func_8003B760(files[D_800D8912]) == 7)
            {
                data[files[D_800D8912]] = D_800D8914;
                EndFile(files, addresses);
            }
            break;
        }
        break;
    }
    if (D_800D8910 == -1)
    {
        D_800D8910 = 0;
        D_800D8912++;
    }
    return 0;
}

void SceneInfo::func_8007ECDC()
{
    func_8007F488();

    s32 count = 0;
    s32* files = (s32*)malloc3(kinds->value * 4);

    for (s32 i = 1; i < kinds->value; i++)
    {
        if (GetKind(i) != eGround && data[i] != NULL)
        {
            files[count] = i;
            count++;
            if (GetKind(i) == eTexture)
            {
                i++;
            }
        }
    }
    func_8007EE5C(count, files, 0);
    if (files != NULL)
    {
        free3(files);
    }
    loader->func_8003B848(0);
    loader->func_8003BAD4();
    delete loader;
    delete kinds;
    if (data != NULL)
    {
        free3(data);
    }
    loader = NULL;
    kinds = NULL;
    data = NULL;
}

inline void RemoveIndex(FileIndex* index, s32* data) { index->func_8005124C(data[1]); }

void SceneInfo::func_8007EE5C(s32 count, s32* list, s32 unused)
{
    s32 i = 0;
    s32* files = list;

again:
    if (i < count)
    {
        if (*files == 0)
        {
            files++;
            i++;
            goto again;
        }
        switch (GetKind(*files))
        {
        case eModels:
            D_800C7664->func_80031D18((ModelFile*)data[*files]);
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        case eModelIndex:
            RemoveIndex(D_800C9448, data[*files]);
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        case eMotions:
            RemoveIndex(D_800C9444, data[*files]);
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        case eTexture:
            D_800C765C->func_8002F164((TextureFile*)data[*files]);
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        case eShapes:
            D_800CA5B8->Remove((ShapeFile*)data[*files]);
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        case eMotionLists:
            RemoveIndex(D_800C944C, data[*files]);
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        case eGround:
            D_800C7FF8->func_8003535C((u32)data[*files]);
            data[*files++] = NULL;
            i++;
            goto again;
        case eHitModels:
            D_800CA5B4->Remove((HitModelFile*)data[*files]);
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        case eRails:
            D_800C8008->RemoveId((u32)data[*files]);
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        case eDataPack:
        {
            DataPack* file = (DataPack*)data[*files];

            if (file->flags & DataPack::OWN_BUFFER)
            {
                file->func_8003BF54();
            }
            else
            {
                delete file;
            }
            data[*files++] = NULL;
            i++;
            goto again;
        }
        case eModelPack:
        {
            ModelPack* file = (ModelPack*)data[*files];

            if (file->flags & ModelPack::OWN_BUFFER)
            {
                file->func_8003C360();
            }
            else
            {
                delete file;
            }
            data[*files++] = NULL;
            i++;
            goto again;
        }
        default:
            loader->func_8003B848(*files);
            data[*files++] = NULL;
            i++;
            goto again;
        }
    }
}

inline s32 IsLoading(FileLoader* loader, s32 file) { return loader->func_8003B760(file) != 7; }

/* The loader does nothing with a file */
inline s32 IsIdle(FileLoader* loader, s32 file)
{
    s32 state = loader->func_8003B760(file);

    if (state == 7 || state == 0)
    {
        return 1;
    }
    return 0;
}

s32 SceneInfo::func_8007F174()
{
    if (cameraData == NULL)
    {
        cameraData = (s32*)malloc3(0x2400);
    }
    if (cameraBuffer == NULL)
    {
        cameraBuffer = (s32*)CAMERA_BUFFER;
    }
    if (cameraData == NULL || cameraBuffer == NULL)
    {
        func_8007F754(1, "LoadCameraEffective mGeomBuffer Delete\n");
        if (cameraData != NULL)
        {
            free3(cameraData);
        }
        cameraData = NULL;
        unk18 = NULL;
        cameraBuffer = NULL;
        func_8007F754(1, "Can't Allocate Memory [SceneInfo::LoadCameraEffective(void )]\n");
        return 0;
    }
    while (IsLoading(loader, cameraFile))
    {
        VSync(0);
    }

    s32* from = (s32*)PICTURE_BUFFER;
    s32* to = cameraData;

    for (s32 i = 0; i < 0x120; i++)
    {
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
    }
    while (IsLoading(loader, cameraFile + 2))
    {
        VSync(0);
    }
    return 1;
}

inline s32 SceneInfo::func_8007F414()
{
    if (cameraFile == -1)
    {
        return 0;
    }

    return (IsLoading(loader, cameraFile) || IsLoading(loader, cameraFile + 2)) == 0;
}

inline void SceneInfo::func_8007F488()
{
    if (cameraFile != -1)
    {
        loader->func_8003B848(cameraFile + 2);
        loader->func_8003B848(cameraFile);
        while (!IsIdle(loader, cameraFile))
        {
            VSync(0);
        }
        while (!IsIdle(loader, cameraFile + 2))
        {
            VSync(0);
        }
        cameraFile = -1;
    }
}

inline void SceneInfo::func_8007F55C()
{
    if (cameraFile != -1)
    {
        loader->func_8003B848(cameraFile + 2);
        loader->func_8003B848(cameraFile);
        cameraFile = -1;
    }
}

/* Tries until the loader takes the file */
#define LOAD_FILE(fileNo, address)                                              \
    do                                                                          \
    {                                                                           \
        s32 no = fileNo;                                                        \
        s32 priority = 1;                                                       \
                                                                                \
        while (loader->func_8003B3C8(no, priority, address) == 0)               \
        {                                                                       \
        }                                                                       \
    } while (0)

inline void SceneInfo::func_8007F60C(s32 newFile)
{
    s32 file = newFile;

    if (cameraFile != newFile)
    {
        if (cameraFile != -1)
        {
            func_8007F5B4();
        }
        cameraFile = file;
        LOAD_FILE(file, PICTURE_BUFFER);
        LOAD_FILE(cameraFile + 2, CAMERA_BUFFER);
    }
}

inline void SceneInfo::func_8007F5B4()
{
    if (cameraFile != -1)
    {
        loader->func_8003B848(cameraFile + 2);
        loader->func_8003B848(cameraFile);
        cameraFile = -1;
    }
}

inline SceneInfo::~SceneInfo()
{
    if (cameraData != NULL)
    {
        free3(cameraData);
    }
    if (unk18 != NULL)
    {
        free3(unk18);
    }
}

inline SceneInfo::SceneInfo(s32)
{
    loader = NULL;
    pack = 0;
    kinds = NULL;
    data = NULL;
    cameraData = NULL;
    cameraBuffer = NULL;
    unk18 = NULL;
    cameraFile = -1;
}
