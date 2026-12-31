#pragma implementation
#include "main/ambient_sound.h"

#ifdef PLATFORM_PC
/* Called without a declaration, which old versions of g++ allow */
extern "C"
{
int func_80039FC0(...);
}
#endif

/* In the overlays of the stages */
extern u8 D_800DBD30;
extern u8 D_800DE2B0;
extern u8 D_800DE418;
extern u8 D_800DE41C;
extern u8 D_800E0708;
extern u8 D_800E0710;
extern u8 D_800E0EC0;
extern u8 D_800E1900;
extern u8 D_800E1904;
extern u8 D_800E3C88;
extern u8 D_800E3C90;
extern u8 D_800E4B58;
extern u8 D_800E4B64;
extern u8 D_800E4D08;
extern u8 D_800E4D14;
extern u8 D_800E56E0;
extern u8 D_800E56EC;
extern u8 D_800E56F0;
extern u8 D_800E56F4;
extern u8 D_800E56FC;
extern u8 D_800E5A90;
extern u8 D_800E5A9C;
extern u8 D_800E5DE8;
extern u8 D_800E5DF4;
extern u8 D_800E7048;
extern u8 D_800E704C;
extern u8 D_800E7054;
extern u8 D_800E705C;
extern u8 D_800E7CA8;
extern u8 D_800E7CB0;
extern u8 D_800E8FA0;
extern u8 D_800E8FA8;
extern u8 D_800E9190;
extern u8 D_800E9198;
extern u8 D_800E9E80;
extern u8 D_800E9E8C;

AmbientInfo D_800CDEA8[50] = {
    { &D_800DBD30, { 190, 190, 190 }, 2 },
    { &D_800E5A90, { 190, 190, 190 }, 2 },
    { &D_800E5A9C, { 190, 190, 190 }, 2 },
    { &D_800E8FA0, { 190, 350, 190 }, 3 },
    { &D_800E4B58, { 190, 190, 190 }, 2 },
    { &D_800E4B64, { 190, 190, 190 }, 2 },
    { &D_800E8FA8, { 190, 338, 343 }, 4 },
    { &D_800DBD30, { 190, 190, 190 }, 2 },
    { &D_800E9E80, { 190, 362, 190 }, 3 },
    { &D_800E9E8C, { 190, 190, 190 }, 2 },
    { &D_800E5DE8, { 190, 198, 190 }, 3 },
    { &D_800E5DF4, { 190, 190, 190 }, 2 },
    { &D_800E9190, { 190, 287, 190 }, 3 },
    { &D_800E9198, { 190, 190, 190 }, 2 },
    { &D_800E7CA8, { 267, 190, 190 }, 2 },
    { &D_800E7CB0, { 266, 263, 264 }, 4 },
    { &D_800E7048, { 386, 190, 190 }, 2 },
    { &D_800E704C, { 426, 190, 190 }, 2 },
    { &D_800E7054, { 386, 190, 190 }, 2 },
    { &D_800E705C, { 386, 190, 190 }, 2 },
    { &D_800DE418, { 190, 297, 190 }, 3 },
    { &D_800DE41C, { 190, 296, 190 }, 3 },
    { &D_800E1900, { 190, 321, 190 }, 3 },
    { &D_800E1904, { 190, 190, 190 }, 2 },
    { &D_800DBD30, { 190, 190, 190 }, 2 },
    { &D_800E4D08, { 190, 253, 190 }, 3 },
    { &D_800E4D14, { 190, 250, 190 }, 3 },
    { &D_800E0EC0, { 500, 501, 190 }, 3 },
    { &D_800E0EC0, { 500, 501, 190 }, 3 },
    { &D_800E0EC0, { 500, 501, 190 }, 3 },
    { &D_800E0EC0, { 500, 501, 190 }, 3 },
    { &D_800E0EC0, { 500, 501, 190 }, 3 },
    { &D_800E0EC0, { 500, 501, 190 }, 3 },
    { &D_800E0EC0, { 500, 501, 190 }, 3 },
    { &D_800E0EC0, { 500, 501, 190 }, 3 },
    { &D_800DBD30, { 190, 190, 190 }, 2 },
    { &D_800DBD30, { 190, 190, 190 }, 2 },
    { &D_800E0708, { 190, 190, 190 }, 2 },
    { &D_800E0710, { 190, 237, 190 }, 2 },
    { &D_800E3C88, { 190, 227, 190 }, 3 },
    { &D_800E3C90, { 190, 215, 190 }, 3 },
    { &D_800DBD30, { 190, 190, 190 }, 2 },
    { &D_800DBD30, { 190, 190, 190 }, 2 },
    { &D_800DE2B0, { 190, 190, 190 }, 2 },
    { &D_800DBD30, { 190, 190, 190 }, 2 },
    { &D_800E56E0, { 190, 190, 190 }, 1 },
    { &D_800E56EC, { 190, 190, 190 }, 1 },
    { &D_800E56F0, { 190, 190, 190 }, 1 },
    { &D_800E56F4, { 190, 190, 190 }, 1 },
    { &D_800E56FC, { 190, 190, 190 }, 1 },
};

AmbientInfo D_800CE100 = { &D_800E0EC0, { 500, 501, 190 }, 3 };

AmbientSound::AmbientSound(Task* parent, u32 id, s32 newArea, s32 newNo, s32 newUnk1E, u32 newFlag) : Task(parent, id, eEnabled)
{
    s16 sounds[6] = {0xBB, 0xBC, 0xBD, 0x1F1, 0x1F2, 0x1F3};
    AmbientInfo* info;

    area = newArea;
    no = newNo;
    unk1E = newUnk1E;
    flag = newFlag;
    if (newFlag == 0)
    {
        parts = 0;
        oldParts = 0;
        hasFlag = 0;
    }
    else
    {
        hasFlag = 1;
    }
    isStarted = 0;
    delay = 0;
    if (D_800CA2E4->func_80067B58())
    {
        info = &D_800CE100;
    }
    else
    {
        info = &D_800CDEA8[area];
    }
    volumes = info->volumes;
    count = info->count;
    voices[0] = new Voice;
    D_800C8000->func_80035D24(sounds[D_800CA2E4->func_80067B58() * 3 + no], voices[0]);
    func_80039FC0(voices[0]->no, 0, 0);

    const s16* sound = info->sounds - 2;

    for (s32 i = 1; i < count; i++)
    {
        voices[i] = new Voice;
        D_800C8000->func_80035D24(sound[i + 1], voices[i]);
        func_80039FC0(voices[i]->no, 0, 0);
    }
}

s32 AmbientSound::Update()
{
    s16 levels[4] = {0, 0x555, 0xCCC, 0x1000};

    if (delay < 2)
    {
        delay++;
        return 0;
    }
    if (hasFlag)
    {
        oldParts = parts;
        parts = D_800C5640->func_8001CD64(flag);
    }

    s32 isMoving = 0;

    if (D_800CA2E4->unk74 != 0 || D_800CA2E4->unk3C8 != 0)
    {
        isMoving = 1;
    }
    if (!isMoving && isStarted && parts == oldParts)
    {
        return 0;
    }

    s32 isHere = 0;
    s32 area = D_800CA2E4->unk76;
    s8 part = area;

    if (area != -1 || D_800CA2E4->func_80067B58())
    {
        isHere = 1;
    }
    if (!isHere)
    {
        return 0;
    }
    isStarted = 1;
    if (D_800CA2E4->func_80067B58())
    {
        part = 0;
    }

    u8 volume = volumes[part];
    s16 now[4];

    now[0] = levels[volume >> 6];
    now[1] = levels[(volume >> 4) & 3];
    now[2] = levels[(volume >> 2) & 3];
    now[3] = levels[volume & 3];

    s8 bits = parts;

    for (s32 i = 0; i < count; i++)
    {
        if (bits & 1)
        {
            now[i] = 0;
        }
        bits >>= 1;
        func_80039FC0(voices[i]->no, now[i], now[i]);
    }
    return 0;
}

AmbientSound::~AmbientSound()
{
    for (s32 i = 0; i < count; i++)
    {
        D_800C8000->func_80036230(voices[i]);
        delete voices[i];
    }
}
