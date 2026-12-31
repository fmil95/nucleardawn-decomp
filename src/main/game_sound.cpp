#pragma implementation "game_sound.h"

#include "main/game_sound.h"
#include "main/archive.h"
#include "menu.h"

static s32 D_800D85D4;

static const s32 tuneSizes[GameSound::MEMORIES] = { 1, 0xF23 };
static const s32 bankSizes[GameSound::BANK_MEMORIES] = { 1, 0x1D6, 0x81B, 0x190, 0x19C, 0x100, 0x100 };

s32 D_800CA5BC = 0;

inline void GameSound::func_80036CC4(s32 newPack, void* newBanks, void* newTunes, void* newSounds)
{
    SoundPlayer::func_80036CC4(newPack, newBanks, newTunes, newSounds);
    pack = newPack;
    if (loader->func_8003BC08(pack) != 0)
    {
        PrintDebug(1, "Sound File Open fault\n");
    }
    while (loader->func_8003BB94() != 0)
    {
    }

    s32 count = FILES;

    files = (u32**)malloc3(FILES * sizeof(u32*));
    for (s32 i = 0; i < count; i++)
    {
        files[i] = NULL;
    }
    bankStart = 0;
    bankEnd = 0;
    tuneStart = 0;
    tuneEnd = 0;
}

inline s32 GameSound::func_80036E4C(s32 no) { return (s32)&voices[no]; }

inline s32 GameSound::func_80036E5C() { return func_8006D020() == 0; }

inline s32 GameSound::func_80036E74() { return func_8006D178() == 0; }

inline s32 GetBankCount(GameSound* sound)
{
    s32 count = sound->bankEnd - sound->bankStart;

    if (count < 0)
    {
        count += GameSound::BANK_QUEUE;
    }
    return count;
}

/* Of the sound effects */
inline void SetVolume(s16 volume) { D_800C8022 = volume; }

GameSound::GameSound(Task* parent, s32 id) : SoundPlayer(parent, id)
{
    s32 i;

    loader = new FileLoader;
    pack = -1;
    bankState = 0;
    bankNo = 0;
    bankFile = 0;
    unk12C = 0;
    bankBuffer = 0;
    bankAddress = NULL;
    tuneState = 0;
    tuneBank = 0;
    tuneNo = 0;
    tuneFile = 0;
    bankMemory = (void**)malloc3(BANK_MEMORIES * sizeof(void*));
    i = 0;
    while (1)
    {
        if (i >= BANK_MEMORIES)
        {
            break;
        }
        bankMemory[i] = malloc3(bankSizes[i] * 4);
        i++;
    }
    tuneMemory = (void**)malloc3(MEMORIES * sizeof(void*));
    i = 0;
    while (1)
    {
        if (i >= MEMORIES)
        {
            break;
        }
        tuneMemory[i] = malloc3(tuneSizes[i] * 4);
        i++;
    }
    files = NULL;
    bankStart = 0;
    bankEnd = 0;
    tuneStart = 0;
    tuneEnd = 0;
    func_80036C9C(0x7F);
    func_80036C38(0x7F);
    SetVolume(0x7F);
}

GameSound::~GameSound()
{
    s32 i;

    i = 0;
    while (1)
    {
        if (i >= MEMORIES)
        {
            break;
        }
        if (tuneMemory[i] != NULL)
        {
            free3(tuneMemory[i]);
        }
        i++;
    }
    if (tuneMemory != NULL)
    {
        free3(tuneMemory);
    }
    i = 0;
    while (1)
    {
        if (i >= BANK_MEMORIES)
        {
            break;
        }
        if (bankMemory[i] != NULL)
        {
            free3(bankMemory[i]);
        }
        i++;
    }
    if (bankMemory != NULL)
    {
        free3(bankMemory);
    }
    if (loader != NULL)
    {
        loader->func_8003BAD4();
        delete loader;
    }
    if (files != NULL)
    {
        free3(files);
    }
}

s32 GameSound::func_8006CBA0()
{
    switch (bankState)
    {
    case 0:
        if (bankEnd == bankStart)
        {
            break;
        }
        bankNo = bankRequests[bankStart].no;
        bankAddress = bankRequests[bankStart].address;
        bankBuffer = bankRequests[bankStart].buffer;
        bankFile = bankInfos[bankNo].file;
        files[bankFile] = (u32*)loader->func_8003B3C8(bankFile, 1, bankBuffer);
        bankState = 1;
        /* fallthrough */
    case 1:
        bankState++;
        /* fallthrough */
    case 2:
        if (loader->func_8003B760(bankFile) == 7)
        {
            u32* file = files[bankFile];

            u32* header = file + file[0];

            file += file[1];
            func_8001C9C0(bankAddress, header, bankSizes[bankInfos[bankNo].slot]);
            if (func_800367FC(bankNo, (u32)file, (BankHeader*)bankAddress) != NULL)
            {
                D_800D85D4 = 0;
                bankState = 3;
            }
            else
            {
                files[bankFile] = NULL;
                bankStart = (bankStart + 1) & 7;
                bankState = 0;
                PrintDebug(0x8000, "FileLoadVab::VAB OPEN ERROR [%d] %X\n", bankNo, files[bankFile]);
            }
        }
        break;
    case 3:
        if (func_800367D8())
        {
            loader->func_8003B848(bankFile);
            files[bankFile] = NULL;
            bankState = 0;
            bankStart = (bankStart + 1) & 7;
        }
        break;
    }
    return 1;
}

s32 GameSound::func_8006CE04()
{
    switch (tuneState)
    {
    case 0:
        if (tuneEnd == tuneStart)
        {
            break;
        }
        tuneNo = tuneRequests[tuneStart].no;
        tuneBank = tunes[tuneNo].bank;
        tuneFile = tunes[tuneNo].file;
        tuneState = 1;
        /* fallthrough */
    case 1:
        func_80036E7C(tuneBank, 0, 0);
        tuneState = 2;
        break;
    case 2:
        if (GetBankCount(this) == 0)
        {
            tuneState = 3;
        }
        break;
    case 3:
        files[tuneFile] = (u32*)loader->func_8003B3C8(tuneFile, 1, (u32)tuneRequests[tuneStart].address);
        tuneState = 4;
        /* fallthrough */
    case 4:
        if (loader->func_8003B760(tuneFile) == 7)
        {
            func_80036414(tuneNo, (SequenceHeader*)files[tuneFile]);
            loader->func_8003B848(tuneFile);
            tuneState = 0;
            tuneStart = (tuneStart + 1) & 3;
        }
        break;
    }
    return 1;
}

s32 GameSound::Update()
{
    if (!D_800C7FFC)
    {
        func_80036E44();
    }
}

void GameSound::func_80036E44()
{
    func_8006CBA0();
    func_8006CE04();
    SoundPlayer::Update();
}

s32 GameSound::func_8006D020()
{
    s32 count = tuneEnd - tuneStart;

    if (count < 0)
    {
        count += TUNE_QUEUE;
    }
    return count;
}

void GameSound::func_80036E54(s32 no)
{
    s32 file = tunes[no].file;

    if (files[file] != NULL)
    {
        func_800363C0(no);
        files[file] = NULL;
    }
    func_80036E6C(tunes[no].bank);
}

s32 GameSound::func_80036E64(s32 no, s32 address)
{
    s32 next = tuneEnd;

    next++;
    next &= 3;
    if (next == tuneStart)
    {
        return 0;
    }
    tuneRequests[tuneEnd].no = no;
    if (address == 0)
    {
        tuneRequests[tuneEnd].address = tuneMemory[tunes[no].slot];
    }
    else
    {
        tuneRequests[tuneEnd].address = (void*)address;
    }
    tuneEnd = (tuneEnd + 1) & 3;
    return 1;
}

s32 GameSound::func_8006D178()
{
    s32 count = bankEnd - bankStart;

    if (count < 0)
    {
        count += BANK_QUEUE;
    }
    return count;
}

void GameSound::func_80036E6C(s32 no)
{
    s32 file = bankInfos[no].file;

    if (files[file] != NULL)
    {
        func_80036728(no);
        files[file] = NULL;
    }
}

s32 GameSound::func_80036E7C(s32 no, s32 address, s32 buffer)
{
    s32 next = bankEnd;

    next++;
    next &= 7;
    if (next == bankStart)
    {
        return 0;
    }
    if (bankInfos[no].file == 0)
    {
        return 0;
    }
    bankRequests[bankEnd].no = no;
    if (address == 0)
    {
        s32 slot = bankInfos[no].slot;

        bankRequests[bankEnd].address = bankMemory[slot];
    }
    else
    {
        bankRequests[bankEnd].address = (void*)address;
    }
    if (buffer == 0)
    {
        bankRequests[bankEnd].buffer = PSX_WORK(0x800EB000);
    }
    else
    {
        bankRequests[bankEnd].buffer = buffer;
    }
    bankEnd = (bankEnd + 1) & 7;
    return 1;
}

s32 func_8006D43C() { return D_800CA5BC; }
