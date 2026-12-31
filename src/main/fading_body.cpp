#pragma implementation
#include "main/fading_body.h"
#include "main/main_program.h"
#include "gte_ext.h"

#include <inline_c.h>

extern "C" void func_8002F5D0(s32 x, s32 y, s32 z);

static s32 GetWidth(TextureInfo* info);
static s32 GetHeight(TextureInfo* info);
inline void LoadV0(u32 xy, s32 z);
inline void LoadV1(u32 xy, s32 z);
inline void LoadV2(u32 xy, s32 z);

FadingBody::FadingBody(World* world, s32 id, s32 newCount) : Task((Task*)world, id, eEnabled)
{
    unk8E = 1;
    models = new Ref<Model>[newCount];
    count = newCount;
    for (s32 i = 0; i < eCount; i++)
    {
        anims[i] = D_800D07E4[11];
        time[i] = 1;
        frame[i] = rand() % 6 - 1;
        color[i] = 0x80;
        polys[i][0].SetSemiTrans();
        polys[i][1] = polys[i][0];
    }
    brightness = 0;
}

void FadingBody::func_800A88F8()
{
    Texture texture;

    for (s32 i = 0; i < count && i < eCount; i++)
    {
        time[i]--;
        if (time[i] == 0)
        {
            frame[i]++;
            time[i] = anims[i][frame[i]].time;
            if (time[i] == 0 || time[i] == -1)
            {
                time[i] = 1;
                frame[i] = -1;
            }
            else
            {
                time[i] += rand() & 1;
                texture.func_8002F074(D_800C765C, anims[i][frame[i]].texture);
                size[i] = anims[i][frame[i]].width;
                tpage[i] = texture.info->tpage;
                clut[i] = texture.info->clut;
                left[i] = texture.info->u;
                top[i] = texture.info->v;

                s32 last = GetWidth(texture.info) * 4 - 1;
                s16 x = left[i] + last;
                if (x >= 256)
                {
                    x--;
                }
                last = GetHeight(texture.info) - 1;
                s16 y = top[i] + last;
                if (y >= 256)
                {
                    y--;
                }
                right[i] = x;
                bottom[i] = y;
            }
        }
    }
}

s32 FadingBody::Update()
{
    PrimXY xy[4];
    long otz;

    if (brightness == 0)
    {
        return 0;
    }
    func_800A88F8();
    for (s32 i = 0; i < count && i < eCount; i++)
    {
        s16 scale = brightness * size[i] >> 8;
        Matrix* m = &models[i]->unk0C;

        gte_SetRotMatrix(m);
        gte_SetTransMatrix(m);
        func_8002F5D0(0, 0, 0);
        LoadV2((scale & 0xFFFF) | (scale << 16), 0);
        gte_rtpt();
        gte_stsxy3c(&xy[1]);
        LoadV0((-scale & 0xFFFF) | (-scale << 16), 0);
        LoadV1((scale & 0xFFFF) | (-scale << 16), 0);
        LoadV2((-scale & 0xFFFF) | (scale << 16), 0);
        gte_rtpt();
        gte_stsxy3c(&xy[0]);
        gte_avsz3();
        gte_stszotz(&otz);

        QuadPoly* poly = &polys[i][GetPrimTable()->buffer & 1];

        poly->SetXY(xy);
        poly->SetUV0(left[i], top[i]);
        poly->SetUV1(right[i], top[i]);
        poly->SetUV2(left[i], bottom[i]);
        poly->SetUV3(right[i], bottom[i]);
        poly->SetTPage(tpage[i] | 0x20);
        poly->SetClut(clut[i]);
        poly->SetRGB(color[i], color[i], color[i]);

        s32 offset = pri;
        OrderTable* table = (OrderTable*)&D_800C74D4->world->objects;
        s32 n = table->func_80046ACC(otz << 2);
        if (n >= 0)
        {
            n += offset;
            if (n >= 0 && n < table->unk24)
            {
                u32* tag = table->GetTag(n);

                addPrim(tag, poly);
            }
        }
    }
    return 0;
}

void FadingBody::func_800A8E68(Ref<Model>* model, s32 no) { models[no] = *model; }

FadingBody::~FadingBody() { delete[] models; }

static s32 GetHeight(TextureInfo* info) { return info->h; }

static s32 GetWidth(TextureInfo* info) { return info->w; }

inline void LoadV0(u32 xy, s32 z) { gte_ldV0(xy, z); }

inline void LoadV1(u32 xy, s32 z) { gte_ldV1(xy, z); }

inline void LoadV2(u32 xy, s32 z) { gte_ldV2(xy, z); }
