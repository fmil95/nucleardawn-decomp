#include "main/scenario_events.h"
#include "gl_00/print_camera.h"

static s16 D_800D84F4;
static s16 D_800D84F6;
static s8 D_800D84F8;
static s16 unused_800D84FA;
static s16 D_800D84FC;
static s32 D_800D8500[1];
static void* D_800D8504[3];
static s16 D_800D8510;
static s32 D_800D8514[8];
static u32 D_800D8534[5];
static s16 D_800D8548;
static s32 D_800D8554[16];
static u32 D_800D8594[16];

TuneMix D_800CA414[3] = { { 127, 90, 0, 150, 127 }, { 127, 30, 127, 6, 0 }, { 127, 30, 127, 90, 0 } };
u8 D_800CA434[4] = { 40, 48, 49, 0 };
u32 D_800CA438[3] = { 0xC020000, 0, 0xC010000 };

u32 D_800CA444[14][5] = {
    { 97, 56, 69, 0x800EB052, 0x80113063 },
    { 94, 57, 70, 0x800EB053, 0x80113060 },
    { 94, 58, 71, 0x800EB054, 0x80113060 },
    { 94, 59, 72, 0x800EB055, 0x80113060 },
    { 94, 60, 73, 0x800EB056, 0x80113060 },
    { 94, 61, 74, 0x800EB057, 0x80113060 },
    { 94, 62, 75, 0x800EB000, 0x80113060 },
    { 94, 64, 77, 0x800EB059, 0x80113060 },
    { 94, 65, 78, 0x800EB05A, 0x80113060 },
    { 94, 66, 79, 0x800EB05B, 0x80113060 },
    { 94, 67, 80, 0x800EB05C, 0x80113060 },
    { 94, 68, 81, 0x800EB05D, 0x80113060 },
    { 100, 63, 76, 0x800EB058, 0x80113066 },
    { 94, 63, 76, 0x800EB058, 0x80113060 },
};

u8 D_800CA55C[44][2] = {
    { 2, 31 },
    { 16, 48 },
    { 17, 49 },
    { 1, 29 },
    { 1, 30 },
    { 26, 59 },
    { 4, 33 },
    { 25, 58 },
    { 25, 57 },
    { 19, 51 },
    { 18, 50 },
    { 0, 43 },
    { 0, 41 },
    { 0, 46 },
    { 0, 44 },
    { 0, 37 },
    { 0, 39 },
    { 15, 47 },
    { 9, 28 },
    { 8, 27 },
    { 24, 56 },
    { 20, 52 },
    { 12, 0 },
    { 14, 0 },
    { 11, 0 },
    { 6, 0 },
    { 0, 35 },
    { 2, 31 },
    { 17, 49 },
    { 3, 32 },
    { 19, 51 },
    { 0, 42 },
    { 0, 40 },
    { 0, 45 },
    { 0, 36 },
    { 0, 38 },
    { 23, 55 },
    { 22, 54 },
    { 21, 53 },
    { 13, 0 },
    { 10, 0 },
    { 10, 0 },
    { 0, 34 },
    { 7, 0 },
};

/* The player is not in a calm area */
inline s32 IsLevelShown(Scenario* scenario)
{
    s32 result = 0;

    if (scenario->func_800643C8() >= 55)
    {
        result = scenario->func_80067B58() == 0;
    }
    s32 isShown = 1;

    if (!result)
    {
        isShown = D_800C5640->func_8001CD64(0x6A6) != 1;
    }
    return isShown;
}

/* The sound works without its task */
inline void SetSoundManual(s32 isManual) { D_800C7FFC = isManual; }

inline s32 LoadModels(Scenario* scenario, s32 isStart)
{
    if (scenario->func_80067B58() == 0)
    {
        return scenario->func_8006A9D8(1, isStart);
    }
    return scenario->func_8006A9D8(2, isStart);
}

inline s32 IsMode1(Scenario* scenario) { return scenario->unk30 == 0 && scenario->unk34 == 1; }

inline s32 IsBusy(Scenario* scenario) { return !scenario->func_80065B58() || scenario->func_80065B78(); }

void Scenario::func_80069A98(s32 parts)
{
    D_800D84FC = 0;
    func_80069D04();
    if ((parts & 1) && (D_800C74E7 & 8))
    {
        new Locator(D_800CA2E4->GetObjects(), 0x91, 0x6AE);
    }
    if ((parts & 2) && (D_800C74E7 & 1))
    {
        func_80067498(0);
        new StatusPanel(D_800CA2E4->GetObjects(), 0x91, 0x32, 0x872);
    }
    if ((parts & 4) && (D_800C74E7 & 4))
    {
        new HeartMonitor(D_800CA2E4->GetObjects(), 0x91);
    }
}

void Scenario::func_80069BA8() { D_800D84FC = 0; }

void Scenario::func_80069BB4() { D_800D84FC = 0x1000; }

s32 Scenario::func_80069BC4() { return D_800D84FC > 0; }

void Scenario::func_80069BD4()
{
    if (D_800D84FC > 0)
    {
        D_800D84FC -= 0x20;
        if (D_800D84FC < 0)
        {
            D_800D84FC = 0;
        }
    }
}

s32 Scenario::func_80069C04()
{
    s32 level;

    if (!IsLevelShown(this))
    {
        D_800D84FC = 0;
        level = 0;
    }
    else
    {
        level = D_800D84FC / 1024;
        if (level >= 4)
        {
            level = 3;
        }
    }
    return level;
}

void Scenario::func_80069CB4(s32 n) { D_800C5640->func_8001CE18(0x856, n); }

void Scenario::func_80069CE4() { func_80069CB4(1); }

void Scenario::func_80069D04() { func_80069CB4(0); }

void Scenario::func_80069D24()
{
    unk304 = -1;
    unk305 = -1;
    unk306 = -1;
    unk307 = -1;
    func_8006A650();
}

void Scenario::func_80069D54()
{
    if (unk306 != -1)
    {
        func_8006419C(unk306, 0);
    }
    unk304 = -1;
    unk305 = -1;
    unk306 = -1;
    unk307 = -1;
}

void Scenario::func_80069DA4()
{
    s8 kind = -1;
    s32 i;

    switch (unk304)
    {
    case 0:
        func_800641D0(unk306, 60, 0x1000);
        if (func_800642AC(unk306) != 0)
        {
            for (i = func_800642AC(unk306); i <= func_80064274(unk306); i++)
            {
                D_800C8000->func_800365C8(1)->func_80039BB4(D_800CA414[0].unk04, i, 0);
            }
        }
        unk304 = 1;
        break;
    case 1:
        unk304 = 2;
        break;
    case 2:
        unk304 = 3;
        break;
    case 3:
        if (func_8006420C(unk306) & 1)
        {
            if (func_800642AC(unk306) != 0)
            {
                if (func_80069BC4())
                {
                    if (unk305 != 1)
                    {
                        kind = 1;
                    }
                }
                else
                {
                    if (unk305 != 0)
                    {
                        kind = 0;
                    }
                }
            }
            else
            {
                kind = 2;
            }
            if (kind != -1)
            {
                unk305 = kind;
                if (kind != 2)
                {
                    for (i = func_800642AC(unk306); i <= func_80064274(unk306); i++)
                    {
                        D_800C8000->func_800365C8(1)->func_80039BB4(D_800CA414[unk305].unk04, i, D_800CA414[unk305].time);
                    }
                }

                i = func_80064244(unk306, 0);

                s32 second = func_80064244(unk306, 1);

                if (i != -1)
                {
                    D_800C8000->func_800365C8(1)->func_80039BB4(D_800CA414[unk305].unk08, i, D_800CA414[unk305].time);
                }
                if (second != -1)
                {
                    D_800C8000->func_800365C8(1)->func_80039BB4(D_800CA414[unk305].unk08, second, D_800CA414[unk305].time);
                }
            }
        }
        if (D_800C5640->func_8001CBD8(0x85B, 0) == 0)
        {
            unk304 = 10;
        }
        break;
    case 10:
        func_8006419C(unk306, 60);
        unk304 = 11;
        break;
    case 11:
        if (D_800C5640->func_8001CBD8(0x85B, 0) == 1)
        {
            unk305 = -1;
            unk304 = 0;
        }
        break;
    }
    if (unk308 > 0)
    {
        unk308--;
        if (unk308 == 0)
        {
            func_8006A650();
        }
    }
}

void Scenario::func_8006A108(s32 no, s32 isWaiting)
{
    unk307 = no;
    D_800C5640->func_8001CE18(0x859, no);
    if (isWaiting == 1)
    {
        D_800C5640->func_8001CC90(0x85B, 1);
    }
}

void Scenario::func_8006A168(s32 no, s32 flags)
{
    SetSoundManual(1);
    func_8006A340(no, flags, 1);
    while (!func_8006A340(no, flags, 0))
    {
        VSync(0);
        D_800C8000->func_80036E44();
    }
    D_800C7FFC = 0;
    D_800C5640->func_8001CE18(0x859, no);
}

s32 Scenario::func_8006A22C(s32 isStart)
{
    if (isStart == 1)
    {
        if (unk307 != unk306)
        {
            D_800D84F4 = 0;
        }
        else
        {
            D_800D84F4 = -1;
        }
        return 0;
    }
    switch (D_800D84F4)
    {
    case 0:
        func_8006A340(unk307, 3, 1);
        D_800D84F4++;
        /* fallthrough */
    case 1:
        if (func_8006A340(unk307, 3, 0))
        {
            D_800C5640->func_8001CE18(0x859, unk307);
            if (D_800C5640->func_8001CBD8(0x85B, 1))
            {
                func_8006A574();
                D_800C5640->func_8001CB1C(0x85B, 1);
            }
            D_800D84F4++;
        }
        break;
    }
}

s32 Scenario::func_8006A340(s32 no, s32 flags, s32 isStart)
{
    if (isStart == 1)
    {
        D_800D84F6 = 0;
    }

    s32 result = 0;

    switch (D_800D84F6)
    {
    case 0:
        if (unk306 != -1)
        {
            s32 time = 30;

            if (flags & 2)
            {
                time = 2;
            }
            func_8006419C(unk306, time);
            VSync(time);
            if (unk306 != no)
            {
                func_800642E4(unk306);
                VSync(2);
            }
        }
        if (no == -1 || unk306 == no)
        {
            D_800D84F6 = -1;
        }
        else
        {
            D_800D84F6 = 10;
        }
        break;
    case 10:
        unk306 = no;
        unk307 = no;
        if (!(flags & 1))
        {
            if (func_80067B58() == 0)
            {
                func_80066534(0);
            }
            if (func_80067B58() == 1)
            {
                func_80061600(0);
            }
            func_8006572C();
            func_80065688();
        }
        D_800D84F6++;
        break;
    case 11:
        func_80064370(unk306);
        D_800D84F6++;
        /* fallthrough */
    case 12:
        if (func_80064334())
        {
            D_800D84F6++;
        }
        break;
    case 13:
        if (!(flags & 1))
        {
            func_80065618();
            func_800656F8();
            if (func_80067B58() == 1)
            {
                func_80061690(0);
            }
        }
        if (D_800C5640->func_8001CBD8(0x85B, 0) == 1)
        {
            unk304 = 0;
        }
        else
        {
            unk304 = 10;
        }
        unk305 = -1;
        D_800D84F6 = -1;
        break;
    default:
        result = 1;
        break;
    }
    return result;
}

void Scenario::func_8006A574() { D_800C5640->func_8001CC90(0x85B, 0); }

void Scenario::func_8006A5A0() { D_800C5640->func_8001CB1C(0x85B, 0); }

void Scenario::func_8006A5CC(s32 time)
{
    if (unk306 != -1)
    {
        func_80064168(unk306, 1, 2);
    }
    unk308 = time;
}

void Scenario::func_8006A614()
{
    if (unk306 != -1)
    {
        func_80064168(unk306, 30, 0x800);
    }
    unk308 = 0;
}

void Scenario::func_8006A650()
{
    if (unk306 != -1)
    {
        func_80064168(unk306, 30, 0x1000);
    }
    unk308 = 0;
}

void Scenario::func_8006A68C() { func_8006A77C(0x7C, 4); }

void Scenario::func_8006A6B0() {}

void Scenario::func_8006A6B8()
{
    if (unk30A > 0)
    {
        unk30A--;
        if (unk30A == 0)
        {
            func_8006A740();
        }
    }
}

void Scenario::func_8006A6F8(s32 time)
{
    D_800C8000->func_80036618(0x18, 2, 0);
    unk30A = time;
}

void Scenario::func_8006A740()
{
    D_800C8000->func_800366A0(0x18, 2, -1);
    unk30A = 0;
}

void Scenario::func_8006A77C(s32 slots, s32 time) { D_800C8000->func_800366A0(slots, time, -1); }

void Scenario::func_8006A7A4(s32 slots, s32 time) { D_800C8000->func_80036618(slots, time, 0); }

void Scenario::func_8006A7CC()
{
    D_800D8504[0] = malloc3(0x135C);
    D_800D8504[1] = malloc3(0x68);
    D_800D8504[2] = malloc3(0xB24);
}

void Scenario::func_8006A814()
{
    s32 no = 0;

    while (1)
    {
        if (no >= 3)
        {
            break;
        }

        s32 i = 0;

        while (1)
        {
            if (i >= 1)
            {
                break;
            }
            if (D_800D8504[i + no] != NULL)
            {
                free3(D_800D8504[i + no]);
            }
            i++;
        }
        no++;
    }
}

void Scenario::func_8006A890(s32 no)
{
    u32 id = D_800CA438[no];

    if (id != 0)
    {
        ModelFile* file = D_800C7664->func_80031CF8(id);

        if (file != NULL && file->items != NULL)
        {
            ModelData* model = file->items + file->itemCount;

            while (file->items < model)
            {
                model--;
                model->func_80031EDC();
            }
        }
    }
}

void Scenario::func_8006A934(s32 no)
{
    u32 id = D_800CA438[no];

    if (id != 0)
    {
        ModelFile* file = D_800C7664->func_80031CF8(id);

        if (file != NULL && file->items != NULL)
        {
            ModelData* model = file->items + file->itemCount;

            while (file->items < model)
            {
                model--;
                model->func_80031E68();
            }
        }
    }
}

s32 Scenario::func_8006A9D8(s32 no, s32 isStart)
{
    s32 result = 0;

    if (isStart == 1)
    {
        for (s32 i = 0; i < 1; i++)
        {
            D_800D8500[i] = D_800CA434[i + no];
        }
        D_800CA2E8.info->func_8007DDF4(1, D_800D8500, 1, (u32*)&D_800D8504[no]);
    }
    else if (D_800CA2E8.info->func_8007DDF4(1, D_800D8500, 0, (u32*)&D_800D8504[no]))
    {
        func_8006A890(no);
        result = 1;
    }
    return result;
}

void Scenario::func_8006AAC8(s32 no)
{
    s32 files[1];

    func_8006A934(no);
    for (s32 i = 0; i < 1; i++)
    {
        files[i] = D_800CA434[i + no];
    }
    D_800CA2E8.info->func_8007EE5C(1, files, (s32)&D_800D8504[no]);
}

s32 Scenario::func_8006AB3C(s32 no, s32 kind, s32 isStart)
{
    s32 result = 0;

    if (isStart == 1)
    {
        D_800D8510 = 0;

        s32 i = 0;

        while (1)
        {
            if (i >= 5)
            {
                break;
            }

            s32 file = D_800CA444[no][i] & 0xFF;
            u32 address = D_800CA444[no][i] & ~0xFF;
#ifdef PLATFORM_PC
            address = address != 0 ? PSX_WORK(address) : 0;
#endif

            if (file != 0 && (kind == 0 || (kind == 1 && address != 0)))
            {
                D_800D8514[D_800D8510] = file;
                D_800D8534[D_800D8510] = address;
                D_800D8510++;
            }
            i++;
        }
        D_800CA2E8.info->func_8007DDF4(D_800D8510, D_800D8514, 1, D_800D8534);
        return result;
    }
    if (D_800CA2E8.info->func_8007DDF4(D_800D8510, D_800D8514, 0, D_800D8534))
    {
        D_800D8510 = 0;
        result = 1;
    }
    return result;
}

void Scenario::func_8006AC88(s32 no, s32 kind)
{
    s32 files[6];
    u32 addresses[6];
    s32 count = 0;
    s32 i = 0;

    while (1)
    {
        if (i >= 5)
        {
            break;
        }

        s32 file = D_800CA444[no][i] & 0xFF;
        u32 address = D_800CA444[no][i] & ~0xFF;
#ifdef PLATFORM_PC
        address = address != 0 ? PSX_WORK(address) : 0;
#endif

        if (file != 0 && (kind == 0 || (kind == 1 && address != 0)))
        {
            files[count] = file;
            addresses[count] = address;
            count++;
        }
        i++;
    }
    D_800CA2E8.info->func_8007EE5C(count, files, (s32)addresses);
}

s32 Scenario::func_8006AD3C()
{
    s32 stage = func_80064424();
    s32 time = func_800643C8();
    s32 no = func_800675A0();
    s32 kind = D_800C87F8[no];

    if (kind == 8)
    {
        kind = time < 60 ? 8 : 6;
    }
    if (stage == 7)
    {
        if (func_8006ADEC() == 5)
        {
            kind = 5;
        }
        else if (func_8006ADEC() == 0)
        {
            kind = 12;
        }
        else
        {
            kind = 13;
        }
    }
    return kind;
}

s32 Scenario::func_8006ADEC()
{
    s32 time = func_800643C8();
    s32 flags = D_800C5640->func_8001CD04(0x698);

    if (flags & 1)
    {
        return (flags & 4) || time < 42 ? 4 : 5;
    }
    if ((flags & 4) || time < 42)
    {
        if ((flags & 0x20) || time < 55)
        {
            if ((flags & 8) && time >= 55)
            {
                return 1;
            }
            if ((flags & 0x40) || time < 58)
            {
                return 0;
            }
            return 1;
        }
        return 2;
    }
    return 3;
}

s32 Scenario::func_8006AEB8(s32* kinds, s32 isStart)
{
    s32 result = 0;

    if (isStart == 1)
    {
        D_800CA2F0 = new SceneInfo;
        D_800CA2F0->func_8007DAB8(0x15, 1);
        D_800D84F8 = 0;
        return result;
    }
    switch (D_800D84F8)
    {
    case 0:
        if (!D_800CA2F0->func_8007DAB8(0x15, 0))
        {
            break;
        }
        D_800D84F8++;
        /* fallthrough */
    case 1:
        D_800D8548 = 0;
        for (s32 n = 0; kinds[n] != -1; n++)
        {
            s32 i = 0;

            while (1)
            {
                if (i >= 2)
                {
                    break;
                }

                s32 file = D_800CA55C[kinds[n]][i];

                if (file != 0)
                {
                    D_800D8554[D_800D8548] = file;
                    D_800D8594[D_800D8548] = 0;
                    D_800D8548++;
                }
                i++;
            }
        }
        D_800CA2F0->func_8007DDF4(D_800D8548, D_800D8554, 1, D_800D8594);
        D_800D84F8++;
        /* fallthrough */
    case 2:
        if (D_800D8548 <= 0 || D_800CA2F0->func_8007DDF4(D_800D8548, D_800D8554, 0, D_800D8594))
        {
            result = 1;
        }
        break;
    }
    if (result)
    {
        D_800D8548 = 0;
    }
    return result;
}

void Scenario::func_8006B0CC(s32* kinds)
{
    s32 files[16];
    u32 addresses[16];
    s32 count = 0;

    while (*kinds != -1)
    {
        s32 i = 0;

        while (1)
        {
            if (i >= 2)
            {
                break;
            }

            s32 file = D_800CA55C[*kinds][i];

            if (file != 0)
            {
                files[count] = file;
                addresses[count] = 0;
                count++;
            }
            i++;
        }
        kinds++;
    }

    SceneFiles* scene = &D_800CA2E8;

    scene->extra->func_8007EE5C(count, files, (s32)addresses);
    scene->extra->func_8007ECDC();
    delete scene->extra;
    scene->extra = NULL;
}

void Scenario::func_8006B1B4()
{
    for (s32 i = 0; i < 4; i++)
    {
        unk2C4[i] = -1;
    }
    for (s32 i = 0; i < 2; i++)
    {
        unk2D4[i] = -1;
    }
    for (s32 i = 0; i < 8; i++)
    {
        unk2DC[i] = -1;
    }
    unk2FC = -1;
    unk300 = -1;
}

void Scenario::func_8006B218(s32 a, s32 b, s32 c, s32 d)
{
    unk2C4[0] = a;
    unk2C4[1] = b;
    unk2C4[2] = c;
    unk2C4[3] = d;
}

void Scenario::func_8006B230(s32 a, s32 b, s32, s32)
{
    unk2D4[0] = a;
    unk2D4[1] = b;
}

void Scenario::func_8006B23C(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h)
{
    unk2DC[0] = a;
    unk2DC[1] = b;
    unk2DC[2] = c;
    unk2DC[3] = d;
    unk2DC[4] = e;
    unk2DC[5] = f;
    unk2DC[6] = g;
    unk2DC[7] = h;
}

void Scenario::func_8006B274(s32 n) { unk2FC = n; }

void Scenario::func_8006B27C(s32 n) { unk300 = n; }

s32 Scenario::func_8006B284(s32 isStart)
{
    s32 result = 0;

    if (isStart == 1)
    {
        D_800D84F9 = 0;
        D_800D84FA = 0;
    }

    s32 state = D_800D84F9;

    func_8006C3C4(1, "SceneFile_Load = %d\n", state);
again:
    switch (D_800D84F9)
    {
    case 0:
    case 1:
        D_800D84F9 = 2;
        /* fallthrough */
    case 2:
        func_8006AEB8(unk2DC, 1);
        D_800D84F9++;
        /* fallthrough */
    case 3:
        if (!func_8006AEB8(unk2DC, 0))
        {
            break;
        }
        D_800D84F9 = 4;
        /* fallthrough */
    case 4:
        if (D_800D84FA >= 4)
        {
            D_800D84F9 = 6;
            break;
        }
        if (unk2C4[D_800D84FA] == -1)
        {
            D_800D84FA++;
            goto again;
        }
        func_800640F8(unk2C4[D_800D84FA]);
        D_800D84F9++;
        /* fallthrough */
    case 5:
        if (func_800640BC())
        {
            D_800D84FA++;
            D_800D84F9 = 4;
            goto again;
        }
        break;
    case 6:
        if (D_800D84FA >= 2)
        {
            D_800D84F9 = 8;
            break;
        }
        if (unk2D4[D_800D84FA] == -1)
        {
            D_800D84FA++;
            goto again;
        }
        func_80064370(unk2D4[D_800D84FA]);
        D_800D84F9++;
        /* fallthrough */
    case 7:
        if (func_80064334())
        {
            D_800D84FA++;
            D_800D84F9 = 6;
            goto again;
        }
        break;
    case 8:
        func_8006A890(0);
        if (func_80067B58() == 0)
        {
            func_8006A9D8(1, 1);
        }
        else
        {
            func_8006A9D8(2, 1);
        }
        D_800D84F9++;
        /* fallthrough */
    case 9:
        if (!LoadModels(this, 0))
        {
            break;
        }
        D_800D84F9 = 10;
        /* fallthrough */
    case 10:
        if (unk300 == -1)
        {
            D_800D84F9 = 12;
            break;
        }
        func_8006AB3C(unk300, 0, 1);
        D_800D84F9++;
        /* fallthrough */
    case 11:
        if (!func_8006AB3C(unk300, 0, 0))
        {
            break;
        }
        D_800D84F9++;
        /* fallthrough */
    default:
        result = 1;
        break;
    }
    if (D_800D84F9 != state)
    {
        D_800D84FA = 0;
    }
    return result;
}

void Scenario::func_8006B57C()
{
    s32 i;

    if (unk1A == 1)
    {
        if (unk300 != -1)
        {
            func_8006AC88(unk300, 0);
        }
        if (func_80067B58() == 0)
        {
            func_8006AAC8(1);
        }
        else
        {
            func_8006AAC8(2);
        }
        func_8006A934(0);
        for (i = 0; i < 2; i++)
        {
            if (unk2D4[i] != -1)
            {
                func_800642E4(unk2D4[i]);
                unk2D4[i] = -1;
            }
        }
        for (i = 0; i < 4; i++)
        {
            if (unk2C4[i] != -1)
            {
                func_80064078(unk2C4[i]);
                unk2C4[i] = -1;
            }
        }
        func_8006B0CC(unk2DC);
    }
    func_8006B1B4();
}

void Scenario::func_8006B68C()
{
    func_8006A650();
    func_8006A740();
    D_800CB61C->isInside = func_80067B58();
    if (func_800643C8() < 37)
    {
        D_800C5640->func_8001CE18(0x857, 0);
    }
    else
    {
        D_800C5640->func_8001CE18(0x857, 1);
    }
    func_800659BC();
    ScriptEnemy::func_8008C380();
    func_800931FC();
    unk390 = 0;
    if (unk30 == 0)
    {
        srand(VSync(-1));
    }
    else
    {
        srand(1);
    }
    func_8009BB78(0x20);
}

void Scenario::func_8006B750()
{
    s16 level;

    func_8005F1D8(1);
    event = 1;
    mode = 1;
    func_8006B930(func_80064480());
    func_80069BD4();
    func_800658C8();
    func_8005E4D8();
    func_800651FC();
    func_80064F5C();
    func_80064E98();
    func_80064E44();
    level = 0;
    if (IsMode1(this))
    {
        if (unk260 == NULL)
        {
            level = unk390;
        }
        else if (unk260->unk1D0 == 10)
        {
            level = 5;
        }
        else if (unk260->unk1D0 != 40)
        {
            if (IsBusy(this))
            {
                level = unk390;
            }
        }
    }
    func_80067498((s8)level);
    unk390 = 0;
}

void Scenario::func_8006B880()
{
    func_80076510(&found);
    D_800C8000->func_80036210();
    func_80065960();
    event = 2;
    mode = 2;
    unk00 &= ~1;
    func_8006B930(func_80064480());
    func_80065B88();
    func_8009BB2C();
    func_80066854();
    func_800670AC();
    func_800671A4();
    func_80069BA8();
    func_800673A4();
    VSync(2);
}

/* Calls the script of a stage */

s32 Scenario::func_8006B930(s32 stage)
{
    s32 result = -1;

    switch (stage)
    {
    case 43:
        result = func_800D90E0();
        break;
    case 1:
        result = func_800DE2F8();
        break;
    case 2:
        result = func_800DFD9C();
        break;
    case 8:
        result = func_800DCFDC();
        break;
    case 9:
        result = func_800DF0D0();
        break;
    case 3:
        result = func_800DFAD0();
        break;
    case 6:
        result = func_800E0D90();
        break;
    case 4:
        result = func_800DD5EC();
        break;
    case 5:
        result = func_800DF6D8();
        break;
    case 22:
        result = func_800DC258();
        break;
    case 23:
        result = func_800DCDF0();
        break;
    case 10:
        result = func_800DEA94();
        break;
    case 11:
        result = func_800DFC2C();
        break;
    case 20:
        result = func_800DBDE8();
        break;
    case 21:
        result = func_800DC29C();
        break;
    case 12:
        result = func_800DC6F0();
        break;
    case 13:
        result = func_800DFA3C();
        break;
    case 14:
        result = func_800DDD58();
        break;
    case 15:
        result = func_800DE6E4();
        break;
    case 25:
        result = func_800DC740();
        break;
    case 26:
        result = func_800DE0E8();
        break;
    case 37:
        result = func_800DCE64();
        break;
    case 38:
        result = func_800DDB34();
        break;
    case 39:
        result = func_800DEA74();
        break;
    case 40:
        result = func_800DEE94();
        break;
    case 41:
        result = func_800D8E14();
        break;
    case 16:
        result = func_800DC658();
        break;
    case 17:
        result = func_800DCF50();
        break;
    case 18:
        result = func_800DD7C8();
        break;
    case 19:
        result = func_800DDBD8();
        break;
    case 45:
        result = func_800DE468();
        break;
    case 46:
        result = func_800DF574();
        break;
    case 47:
        result = func_800DF96C();
        break;
    case 48:
        result = func_800DFEF0();
        break;
    case 49:
        result = func_800E0594();
        break;
    case 27:
        result = func_800E5318();
        break;
    case 28:
        result = func_800E1928();
        break;
    case 29:
        result = func_800E5A3C();
        break;
    case 30:
        result = func_800E2F94();
        break;
    case 31:
        result = func_800E44D8();
        break;
    case 32:
        result = func_800E2E00();
        break;
    case 33:
        result = func_800E25EC();
        break;
    case 34:
        result = func_800E27EC();
        break;
    case 50:
        result = func_800E25A4();
        break;
    case 24:
        result = func_8009C900();
        break;
    case 35:
    case 36:
        result = 1;
        break;
    case 7:
        break;
    default:
        unk30 = 1;
        break;
    }
    return result;
}

s32 Scenario::func_8006BC58()
{
    switch (func_80064424())
    {
    case 1:
        return 0x1C;
    case 2:
        return 0x1D;
    case 3:
        return 0x1E;
    case 4:
        return 0x1F;
    case 5:
        return 0x20;
    case 6:
        return 0x21;
    case 7:
        return 0x22;
    case 0:
    default:
        return 0x1B;
    }
}

/* Runs the screen of an event */

s32 Scenario::func_8006BCE0(s32 type, s32 no)
{
    s32 result = 0;
    Screen* screen;

    switch (type)
    {
    case 0:
        screen = new CardReader(no, &result);
        break;
    case 1:
        screen = new Keypad(no, &result);
        break;
    case 2:
        screen = new CardScreen(no, &result);
        break;
    case 3:
        screen = new TerminalScreen(no, &result);
        break;
    case 4:
        screen = new SystemScreen(no, &result);
        break;
    case 5:
        screen = new PlateScreen(no, &result);
        break;
    case 7:
        screen = new PhotoScreen(no, &result);
        break;
    case 8:
        screen = new TimerScreen(no, &result);
        break;
    case 9:
        screen = new MissileScreen(no, &result);
        break;
    case 10:
        screen = new ItemScreen(no, &result);
        break;
    case 11:
        screen = new ItemScreen2(no, &result);
        break;
    case 12:
        screen = new SlotScreen(no, &result);
        break;
    case 13:
        screen = new SafeScreen(no, &result);
        break;
    case 14:
        screen = new BreakerScreen(no, &result);
        break;
    case 15:
        screen = new SwitchScreen(no, &result);
        break;
    case 16:
        screen = new KeyScreen(no, &result);
        break;
    case 17:
        screen = new PlanScreen(no, &result);
        break;
    case 18:
        screen = new CaseScreen(no, &result);
        break;
    case 19:
        screen = new DeviceScreen(no, &result);
        break;
    case 20:
        screen = new BombScreen(no, &result, D_800CA2EC->loader);
        break;
    case 21:
        screen = new WireScreen(no, &result);
        break;
    case 22:
        screen = new ItemScreen3(no, &result);
        break;
    case 23:
        screen = new ContainerScreen(no, &result);
        break;
    case 24:
        screen = new PowerScreen(no, &result);
        break;
    case 25:
        screen = new LeverScreen(no, &result);
        break;
    case 26:
        screen = new CockpitScreen(no, &result);
        break;
    case 28:
        screen = new MailScreen(no, &result);
        break;
    case 29:
        screen = new CoatScreen(no, &result);
        break;
    case 34:
        screen = new CardWriterScreen(no, &result);
        break;
    case 31:
        screen = new EndoscopeScreen(no, &result);
        break;
    case 32:
        screen = new PackScreen(no, &result);
        break;
    case 33:
        screen = new BloodScreen(no, &result);
        break;
    default:
        return result;
    }
    screen->func_8001FD9C();
    delete screen;
    return result;
}

void Scenario::func_8006C164(s32 flags)
{
    s32 time = D_800C5640->func_8001CD04(0x5E0);

    if (time > 0)
    {
        s32 minutes = time / 1800;
        s32 seconds = time / 30 - minutes * 60;
        s32 minutes10 = time / 18000;
        s32 minutes1 = minutes % 10;
        s32 seconds10 = seconds / 10;
        s32 seconds1 = seconds % 10;
        s32 frames = time % 30;

        func_8006C3D8(1, -0x20, 0x50, 0xFF, "TIMER = %d%d : %d%d\n", minutes10, minutes1, seconds10, seconds1);
        D_800C5640->func_8001CDC0(0x5E0, time - 1);
        if (frames == 0)
        {
            if (flags & 2)
            {
                D_800C8000->func_80035C20(0x186);
            }
            else if (flags & 4)
            {
                if (func_80067B58() == 0)
                {
                    D_800C8000->func_80035C20(0xC7);
                }
                else
                {
                    D_800C8000->func_80035C20(0x204);
                }
            }
        }
        if (flags & 1)
        {
            unk30C->func_8007D350(minutes10, minutes1, seconds10, seconds1, frames, 0x7FFF);
        }
    }
}

s32 Scenario::func_8006C354()
{
    if (func_80067460() == 1)
    {
        func_8006495C(1);
    }
    func_8009E8C4();
    return 0;
}

s32 Scenario::func_8006C398() { return D_800C5640->func_8001CBD8(0x85B, 0) != 0; }

/* The debug texts are off */
void func_8006C3C4(s32, const char*, ...)
{
}

void func_8006C3D8(s32, s32, s32, s32, const char*, ...)
{
}
