#include "main/panorama.h"
#include "main/unpacker.h"
#include "gte_ext.h"
#include "main/matrix_stack.h"
#include "menu_work.h"
#include "prim.h"
#include "main/z_table.h"
#include "main/travel_text.h"
#include <inline_c.h>

#ifdef PLATFORM_PC
/* Called without a declaration, which old versions of g++ allow */
extern "C"
{
int func_80046134(...);
int func_8004DF6C(...);
}
#endif

void Panorama::func_80088350()
{
    for (s32 i = 0; i < STEPS; i++)
    {
        s16 pitch = 0x400 - i * 64;
        s32 radius = RADIUS;
        for (s32 j = 0; j < STEPS; j++)
        {
            s16 yaw = j * 128;
            points[i][j].vx = (Sin(yaw) * Cos(pitch) >> 12) * radius >> 12;
            points[i][j].vy = -(Sin(pitch) * radius >> 12);
            points[i][j].vz = (Cos(yaw) * Cos(pitch) >> 12) * radius >> 12;
        }
    }
    pos.z = 0;
    pos.y = 0;
    pos.x = 0;
    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    loaded = 0;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/panorama", func_80088350__8Panorama);
}

void Panorama::func_800885D8()
{
    DrawSync(0);
    u8* file = picture;
    PanoramaData* next = newData;
    PictureBlock* block = (PictureBlock*)(file + 8);
    RECT rect;
    Unpacker unpacker;
    u32* lines[2];
    s32 no = 0;
    rect.y = block->y;
    rect.x = block->x;
    rect.h = block->h;
    rect.w = block->w;
    LoadImage(&rect, (u_long*)(file + 0x14));
    block = (PictureBlock*)((u32*)block + (block->size >> 2));
    s16 y = block->y;
    s16 h = block->h;
    s32 step = 2;
    rect.x = block->x;
    rect.y = y;
    rect.w = block->w;
    rect.h = step;
    unpacker.SetData((u32*)block + 4, ((u32*)block)[3]);
    s32 height = 2;
    u32* first = (u32*)malloc3(rect.w * 2 * height);
    s16 line = y;
    u32* second = (u32*)malloc3(rect.w * 2 * height);
    lines[0] = first;
    lines[1] = second;
    while (1)
    {
        if (!(line < (s16)y + (s16)h))
        {
            break;
        }
        rect.y = line;
        u32* out = lines[no];
        s32 bytes = rect.w * 2;
        unpacker.Read(out, bytes * height);
        while (DrawSync(1) > 48)
        {
        }
        LoadImage(&rect, (u_long*)out);
        no++;
        no &= 1;
        line += step;
    }
    if (first != NULL)
    {
        free3(first);
    }
    if (second != NULL)
    {
        free3(second);
    }
    if (buffer == NULL)
    {
        if (polys[0] == NULL)
        {
            polys[0] = new QuadPoly[count];
        }
        if (polys[1] == NULL)
        {
            polys[1] = new QuadPoly[count];
        }
    }
    else if (polys[0] == NULL)
    {
        polys[0] = new ((void*)buffer) QuadPoly[count * 2];
        polys[1] = polys[0] + count;
    }
    data = next;
    pos.x = *(s32*)((u8*)next + 8);
    pos.y = *(s32*)((u8*)next + 0xC);
    pos.z = *(s32*)((u8*)next + 0x10);
    rot.vx = *(u16*)((u8*)next + 0x14);
    rot.vy = *(u16*)((u8*)next + 0x16);
    rot.vz = *(u16*)((u8*)next + 0x18);
    unk00 = 0;
    loaded = 1;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/panorama", func_800885D8__8Panorama);
}

/* Camera of the world */
inline void SetView(MATRIX* m)
{
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
}

extern "C"
{
extern const s16 D_80018044[2][32];
extern const s8 D_800180C4[4][2];
}

/* Keeps a color in its range */
#define LIMIT(n) \
    if (n >= 256)   \
    {               \
        n = 255; \
    }                   \
    else if (n < 0)     \
    {                   \
        n = 0; \
    }

#ifdef PLATFORM_PC
/* Columns more at each side, for a wider picture */
inline s32 WiderColumns(s32 width)
{
    if (nd_side != 0)
    {
        width += nd_side <= 96 ? 2 : 4;
        width = width > 16 ? 16 : width;
    }
    return width;
}
#else
#define WiderColumns(width) width
#endif

s32 Panorama::func_80088924(SVec* angles)
{
    enum { PIECES = 64 };

    if (loaded == 0)
    {
        return 0;
    }

    s32 rows[STEPS]; /* bits of the points that are visible */
    s32 pieces[5];
    Matrix m;
    s32 pris[16];
    s32 flag;

    D_800C7660->func_80030F54();
    m.Identity();
    func_80045FDC(&m, -rot.vz);
    func_8004607C(&m, -rot.vx);
    func_8004602C(&m, -rot.vy + 0x800);
    func_80045F84(&m, angles->vx, angles->vy, angles->vz);
    func_80046134(&m);
    SetView(&m);
#ifdef PLATFORM_PC
    nd_turn_panorama(&m, &angles->vx, &rot.vx);
#endif

    s32 isStill = data->isStill;
    s32 i;

    for (i = 3; i >= 0; i--)
    {
        pieces[i] = 0;
    }
    for (i = 31; i >= 0; i--)
    {
        rows[i] = 0;
    }

    s32 heading = (angles->vy - rot.vy + 0x800) & 0xFFF;
    s32 column = heading / 128;
    s32 start;
    s32 end;
    s32 dir;
    s32 row;

    if ((angles->vx & 0xFFF) < 0x800)
    {
        start = 15;
        end = -1;
        dir = -1;
        row = 16;
        s32 last = 23;
        while (1)
        {
            if (!(row < last))
            {
                break;
            }

            s32 width = WiderColumns(D_80018044[isStill][row]);

            for (s32 k = -width; k <= width; k++)
            {
                s32 x = column + k;

                rows[row] |= 1 << (x & 0x1F);
                pieces[row / 8] |= 1 << ((x / 4) & 7);
            }
            row++;
        }
    }
    else
    {
        start = 16;
        end = 32;
        dir = 1;
        row = 8;
        while (1)
        {
            if (!(row < start))
            {
                break;
            }

            s32 width = WiderColumns(D_80018044[isStill][row]);

            for (s32 k = -width; k <= width; k++)
            {
                s32 x = column + k;

                rows[row] |= 1 << (x & 0x1F);
                pieces[row / 8] |= 1 << ((x / 4) & 7);
            }
            row++;
        }
    }
    row = start;
    while (1)
    {
        if (row == end)
        {
            break;
        }

        s32 width = WiderColumns(D_80018044[isStill][row]);

        for (s32 k = -width; k <= width; k++)
        {
            s32 x = column + k;

            rows[row] |= 1 << (x & 0x1F);
            pieces[row / 8] |= 1 << ((x / 4) & 7);
        }
        row += dir;
    }

    /* Places on the screen of the points that are visible */
    i = 0;
#ifdef PLATFORM_PC
    if (nd_side != 0)
    {
        /* One by one: below, three go together, and one of them that is behind the camera
         * takes away pieces that a wider picture shows */
        u32 before = 0;
        u32 lost[STEPS + 1];

        rows[STEPS - 1] = 0;
        for (i = 0; i < STEPS; i++)
        {
            u32 used = rows[i] | before;

            before = rows[i];
            used |= used << 1 | used >> 31;
            lost[i] = 0;
            for (s32 j = 0; j < STEPS - 1; j++)
            {
                if (used >> j & 1)
                {
                    gte_ldv0(&points[i][j]);
                    gte_rtps();
                    gte_stsxy(&screen[i][j]);
                    gte_stflg(&flag);
                    if (flag < 0)
                    {
                        lost[i] |= 1u << j;
                    }
                }
            }
            screen[i][STEPS - 1] = screen[i][0];
            lost[i] |= lost[i] >> 1 | lost[i] << 31;
        }
        for (i = 0; i < STEPS - 1; i++)
        {
            rows[i] &= ~(lost[i] | lost[i + 1]);
        }
        i = STEPS;
    }
#endif
    while (1)
    {
        if (!(i < STEPS))
        {
            break;
        }

        s32 j = 0;

        while (1)
        {
            if (!(j < STEPS - 1))
            {
                break;
            }

            s32 j1 = (j + 1) & 0x1F;
            s32 j2 = (j + 2) & 0x1F;
            s32 j3 = (j + 3) & 0x1F;
            s32 last = 1 << j2;
            s32 mask = (1 << j) | (1 << j1) | last;
            s32 before = i - 1;

            if (before < 0)
            {
                before = 0;
            }

            s32 used = rows[i] | rows[before];

            if (used & mask)
            {
                gte_ldv3(&points[i][j], &points[i][j1], &points[i][j2]);
                gte_rtpt();
                gte_stsxy3(&screen[i][j], &screen[i][j1], &screen[i][j2]);
                gte_stflg(&flag);
                s32 bit = 1 << j3;

                if (used & last && !(used & bit))
                {
                    gte_ldv0(&points[i][j3]);
                    gte_rtps();
                    gte_stsxy(&screen[i][j3]);
                }
                if (flag < 0)
                {
                    rows[i] &= ~mask;

                    s32 to = i - 1;

                    if (to < 0)
                    {
                        to = 0;
                    }

                    s32 from = i - 1;

                    if (from < 0)
                    {
                        from = 0;
                    }
                    rows[to] = rows[from] & ~mask;
                }
            }
            j += 3;
        }
        *(s32*)&screen[i][STEPS - 1] = *(s32*)&screen[i][0];
        i++;
    }

#ifdef PLATFORM_PC
    nd_turn_panorama_end();
#endif
    s32 shadeCount = 0;
    s32 polyCount = 0;

    func_80089818(angles);

    QuadPoly* poly = polys[unk00];
    GradPoly* shade = new (ot) GradPoly[PIECES];
    s32 no = 0;
    TPagePrim* mode = (TPagePrim*)ot->unk10[0];

    ot->unk10[0] = (s32)(mode + PIECES);
    while (1)
    {
        if (!(no < data->partCount))
        {
            break;
        }

        PanoramaPart* part = func_80089C70(no);
        s32 flickers = (part->flags >> 27) & 1;
        s32 left = depths[no].left;
        s32 right = depths[no].right;
        s32 shift = ((ZTable*)ot)->GetPri(depths[no].middle) - ((ZTable*)ot)->GetPri(depths[no].middle);
        s32 step = ((right - left) << 8) / 16;

        s32 k = 0;

        while (1)
        {
            if (!(k < 16))
            {
                break;
            }

            s32 z;

            if (left < right)
            {
                z = left + (step * k >> 8);
            }
            else
            {
                z = left + (step * (k + 1) >> 8);
            }
            pris[k] = ((ZTable*)ot)->GetPri(z) + shift;
            if (pris[k] >= ot->unk24)
            {
                pris[k] = ot->unk24 - 1;
            }
            else if (pris[k] <= 0)
            {
                pris[k] = 0;
            }
            k++;
        }

        s16 red = r;
        s16 green = g;
        s16 blue = b;

        if (isDark == 0)
        {
            if ((u16)unk3642 >> no & 1)
            {
                red >>= 2;
                green >>= 2;
                blue >>= 2;
            }
        }
        else if ((u16)unk3642 >> no & 1)
        {
            red <<= 1;
            green <<= 1;
            blue <<= 1;
        }
        else
        {
            red -= red >> 2;
            green -= green >> 2;
            blue -= blue >> 2;
        }
        if (flickers == 1 && unk00 == 0)
        {
            red -= red / 6;
            green -= red / 6;
            blue -= red / 6;
        }
        LIMIT(red)
        LIMIT(green)
        LIMIT(blue)

        s32 isLight = (part->flags >> 26) & 1;
        s16 clut = GetClut((part->flags & 0x3F) << 6, (part->flags >> 6) & 0x3FF);
        s32* offset = (s32*)((u8*)part + 0x48);

        i = 0;
        while (1)
        {
            if (!(i < 4))
            {
                break;
            }

            s32 j = 0;

            while (1)
            {
                if (!(j < 8))
                {
                    break;
                }

                s32* list = (s32*)((u8*)part + 0x48 + *offset++);

                if (*list != 0 && pieces[i] & (1 << j))
                {
                    s32* next = list + 1;

                    s32 k = 0;

                    while (1)
                    {
                        if (!(k < *list))
                        {
                            break;
                        }

                        s32 tile = *next++;
                        s32 x = j * 4 + (tile & 0xF);
                        s32 x1 = (x + 1) & 0x1F;
                        s32 y = i * 8 + ((tile >> 4) & 0xF);

                        if (rows[y] & (1 << x))
                        {
                            const s8* size = D_800180C4[(tile >> 8) & 3];
                            s8 w = size[0];
                            s8 h = size[1];
                            s32 place = tile >> 14;
                            s32 line = tile >> 22;
                            s32 u = (place & 0x3C) * 2;
                            s32 v = line & 0xFC;
                            s16 u1 = u + w;
                            s16 v1 = v + h;

                            poly->SetXY(screen[y][x], screen[y][x1], screen[y + 1][x], screen[y + 1][x1]);
                            poly->SetUV(u, v, u1, v, u, v1, u1, v1);
                            poly->SetTPage(getTPage(1, 0, place & 0x3C0, line & 0x300));
                            if (isLight)
                            {
                                poly->SetSemiTrans();
                            }
                            else
                            {
                                poly->ClearSemiTrans();
                            }
                            poly->SetClut(clut);

                            s32 pri = pris[(tile >> 12) & 0xF];

                            poly->SetRGB(red, green, blue);
                            if (tile & 0xC00 && data->isStill == 0)
                            {
                                shade->SetSemiTrans();
                                setDrawTPage(mode, 0, 1, getTPage(0, 2, 0, 0));
                                shade->SetXY(poly->xy0, poly->xy1, poly->xy2, poly->xy3);
                                if (tile & 0x400)
                                {
                                    shade->SetColor0(255, 255, 255);
                                    shade->SetColor1(0, 0, 0);
                                    shade->SetColor2(255, 255, 255);
                                    shade->SetColor3(0, 0, 0);
                                }
                                else
                                {
                                    shade->SetColor0(0, 0, 0);
                                    shade->SetColor1(255, 255, 255);
                                    shade->SetColor2(0, 0, 0);
                                    shade->SetColor3(255, 255, 255);
                                }
                                shade->Add(ot->GetTag(pri));
                                shade++;
                                mode->Add(ot->GetTag(pri));
                                mode++;
                                shadeCount++;
                                if (shadeCount == PIECES)
                                {
                                    func_80089DB0(1, "Panorama::TPageOver\n");
                                    goto end;
                                }
                            }
                            poly->Add(ot->GetTag(pri));
                            poly++;
                            polyCount++;
                            if (polyCount == count)
                            {
                                func_80089DB0(1, "Panorama::PacketOver\n");
                                goto end;
                            }
                        }
                        k++;
                    }
                }
                j++;
            }
            i++;
        }
        no++;
    }
end:
    unk00 = (unk00 + 1) & 1;
    D_800C7660->func_80030EFC();
    return 1;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/panorama", func_80088924__8PanoramaP4SVec);
}

/* Columns that are visible to the left and right of the view, for each row: when it turns and when it does not */
const s16 D_80018044[2][32] = {
    { 10, 10, 10, 10, 8, 8, 8, 8, 8, 7, 6, 6, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 7, 8, 8, 8, 8, 8, 10, 10, 10, 10 },
    { 14, 14, 14, 14, 12, 12, 12, 12, 10, 10, 10, 10, 8, 8, 8, 8, 8, 8, 8, 8, 10, 10, 10, 10, 12, 12, 12, 12, 14, 14, 16, 16 },
};

/* Sizes of the pieces of the pictures */
const s8 D_800180C4[4][2] = { { 7, 7 }, { 7, 15 }, { 15, 15 }, { 31, 15 } };

void Panorama::func_80089818(SVec* angles)
{
    D_800C7660->func_80030F54();
    for (s32 i = 0; i < data->partCount; i++)
    {
        PanoramaPart* part = func_80089C70(i);
        PanoramaDepth depth;
        s32 kind = (u32)part->flags >> 30;
        s32 left = (((part->flags >> 16) & 0x1F) - 16) * 32;
        s32 right = (((part->flags >> 21) & 0x1F) - 16) * 32;

        if (part->depth == 0)
        {
            depth.middle = depth.left = depth.right = ((DepthTable*)ot)->max - 1;
        }
        else if (part->depth == -1)
        {
            depth.middle = depth.left = depth.right = ((DepthTable*)ot)->min;
        }
        else
        {
            Vec3 place;
            Vec3 out[3];
            s16 y;
            s32 z;

            if (part->top != part->height)
            {
                s32 sin = Sin(angles->vx * 2);
                s32 height = pos.y;
                s32 lift = (s16)(sin * height >> 12);

                y = (lift * 3 >> 2) + height;
            }
            else
            {
                y = part->top;
            }
            if (kind == PanoramaDepth::eMiddle)
            {
                SetView((MATRIX*)&D_800C8004->unkC4[8]);
                place.Set(part->middle[0], y, part->middle[2]);
                func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], place);
                gte_sttr(&out[0]);

                z = out[0].z;

                depth.left = depth.right = depth.middle = z;
            }
            else
            {
                SetView((MATRIX*)&D_800C8004->unkC4[8]);
                place.Set(part->left[0], y, part->left[2]);
                func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], place);
                gte_sttr(&out[1]);
                SetView((MATRIX*)&D_800C8004->unkC4[8]);
                place.Set(part->right[0], y, part->right[2]);
                func_8004DF6C((MATRIX*)&D_800C8004->unkC4[8], place);
                gte_sttr(&out[2]);

                if (kind == PanoramaDepth::eNear)
                {
                    s32 z0 = out[1].z;
                    s32 z1 = out[2].z;

                    z = z1 >= z0 ? z0 : z1;

                    depth.left = depth.right = depth.middle = z;
                }
                else if (kind == PanoramaDepth::eFar)
                {
                    s32 z1 = out[2].z;
                    s32 z0 = out[1].z;

                    z = z0 <= z1 ? z1 : z0;

                    depth.left = depth.right = depth.middle = z;
                }
                else
                {
                    depth.left = out[1].z;
                    depth.right = out[2].z;
                    depth.middle = (depth.left + depth.right) >> 1;
                }
            }
        }
        depths[i].middle = (depth.middle + ((left + right) >> 1)) >> 1;
        depths[i].left = depth.left + left;
        depths[i].right = depth.right + right;
    }
    D_800C7660->func_80030EFC();
}

void Panorama::func_80089C5C(void* a, void* b)
{
    newData = (PanoramaData*)a;
    picture = (u8*)b;
    unk3642 = 0;
    isDark = 0;
}

PanoramaPart* Panorama::func_80089C70(s32 no)
{
    s32* table = data->offsets;

    return (PanoramaPart*)((u8*)table + data->offsets[no]);
}

Panorama::~Panorama()
{
    if (buffer == NULL)
    {
        delete[] polys[0];
        delete[] polys[1];
    }
}

Panorama::Panorama(OrderTable* newOt, void* newBuffer, s32 newSize)
{
    buffer = (QuadPoly*)newBuffer;
    unk00 = 0;
    data = NULL;
    polys[1] = NULL;
    polys[0] = NULL;
    unk34[1] = 0;
    unk34[0] = 0;
    unk3C[1] = 0;
    unk3C[0] = 0;
    size = newSize;
    if (buffer == NULL)
    {
        count = 620;
#ifdef PLATFORM_PC
        count *= 2; /* for a wider picture */
#endif
    }
    else
    {
        count = newSize / 10u;
    }
    r = g = b = 127;
    unk3642 = 0;
    isDark = 0;
    ot = newOt;
    newData = NULL;
    picture = NULL;
    func_80088350();
}
