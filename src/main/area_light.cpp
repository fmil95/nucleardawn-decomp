#pragma implementation
#include "main/area_light.h"
#include "main/flag_table.h"

/* In the overlays of the stages */
extern AreaLightInfo D_800DBD34;
extern AreaLightInfo D_800DE2B8;
extern AreaLightInfo D_800DE424;
extern AreaLightInfo D_800DE460;
extern AreaLightInfo D_800E071C;
extern AreaLightInfo D_800E0758;
extern AreaLightInfo D_800E0EC4;
extern AreaLightInfo D_800E0ED0;
extern AreaLightInfo D_800E0EDC;
extern AreaLightInfo D_800E0EE8;
extern AreaLightInfo D_800E0EF4;
extern AreaLightInfo D_800E0F00;
extern AreaLightInfo D_800E0F0C;
extern AreaLightInfo D_800E0F18;
extern AreaLightInfo D_800E0F24;
extern AreaLightInfo D_800E0F30;
extern AreaLightInfo D_800E0F3C;
extern AreaLightInfo D_800E0F48;
extern AreaLightInfo D_800E190C;
extern AreaLightInfo D_800E195C;
extern AreaLightInfo D_800E3C98;
extern AreaLightInfo D_800E3CC0;
extern AreaLightInfo D_800E4B70;
extern AreaLightInfo D_800E4BCC;
extern AreaLightInfo D_800E4D20;
extern AreaLightInfo D_800E4D48;
extern AreaLightInfo D_800E5700;
extern AreaLightInfo D_800E5728;
extern AreaLightInfo D_800E5734;
extern AreaLightInfo D_800E5748;
extern AreaLightInfo D_800E575C;
extern AreaLightInfo D_800E5AA8;
extern AreaLightInfo D_800E5AE4;
extern AreaLightInfo D_800E5DFC;
extern AreaLightInfo D_800E5E1C;
extern AreaLightInfo D_800E7060;
extern AreaLightInfo D_800E706C;
extern AreaLightInfo D_800E7078;
extern AreaLightInfo D_800E7084;
extern AreaLightInfo D_800E7CBC;
extern AreaLightInfo D_800E7CF0;
extern AreaLightInfo D_800E8FB4;
extern AreaLightInfo D_800E9004;
extern AreaLightInfo D_800E91A4;
extern AreaLightInfo D_800E91EC;
extern AreaLightInfo D_800E9E98;
extern AreaLightInfo D_800E9EE8;

AreaLightInfo D_800CEF88 = { 0, 0, 0, 0, 0, 0 };

AreaLightInfo* D_800CEF94[51] = {
    &D_800DBD34,
    &D_800E5AE4,
    &D_800E5AA8,
    &D_800E9004,
    &D_800E4BCC,
    &D_800E4B70,
    &D_800E8FB4,
    &D_800DBD34,
    &D_800E9EE8,
    &D_800E9E98,
    &D_800E5E1C,
    &D_800E5DFC,
    &D_800E91EC,
    &D_800E91A4,
    &D_800E7CF0,
    &D_800E7CBC,
    &D_800E7060,
    &D_800E706C,
    &D_800E7078,
    &D_800E7084,
    &D_800DE460,
    &D_800DE424,
    &D_800E195C,
    &D_800E190C,
    &D_800DBD34,
    &D_800E4D48,
    &D_800E4D20,
    &D_800CEF88,
    &D_800CEF88,
    &D_800CEF88,
    &D_800CEF88,
    &D_800CEF88,
    &D_800CEF88,
    &D_800CEF88,
    &D_800CEF88,
    &D_800DBD34,
    &D_800DBD34,
    &D_800E0758,
    &D_800E071C,
    &D_800E3CC0,
    &D_800E3C98,
    &D_800DBD34,
    &D_800DBD34,
    &D_800DE2B8,
    &D_800DBD34,
    &D_800E5700,
    &D_800E5728,
    &D_800E5734,
    &D_800E5748,
    &D_800E575C,
    &D_800CEF88,
};

AreaLightInfo* D_800CF060[14] = {
    &D_800E0EC4,
    &D_800E0ED0,
    &D_800E0EDC,
    &D_800E0EE8,
    &D_800E0EF4,
    &D_800E0F00,
    &D_800E0F0C,
    &D_800E0F18,
    &D_800E0F24,
    &D_800E0F30,
    &D_800E0F3C,
    &D_800E0F48,
    &D_800E0F30,
    &D_800E0F30,
};

LightAngles D_800CF098[48] = {
    { -1040, 0 },
    { -1300, 0 },
    { -1200, 0 },
    { -1160, 0 },
    { -1520, -520 },
    { -800, 0 },
    { -1300, 200 },
    { -1300, 400 },
    { -1300, 300 },
    { 1040, 0 },
    { -1500, 0 },
    { -1400, 200 },
    { -1400, -200 },
    { 1160, -300 },
    { -900, 0 },
    { -1200, 200 },
    { -1440, 120 },
    { -600, 400 },
    { -700, 0 },
    { 1400, 0 },
    { -1200, 400 },
    { -1160, 300 },
    { -1160, 200 },
    { 1160, 0 },
    { -640, 1280 },
    { -1160, -300 },
    { -1300, -400 },
    { -1040, -400 },
    { -1040, 200 },
    { 1160, 1040 },
    { -1400, 0 },
    { -600, 0 },
    { -1600, 0 },
    { 1820, 360 },
    { -1460, 880 },
    { -1160, 400 },
    { -1160, -200 },
    { -1040, 400 },
    { -1460, -1040 },
    { -240, -1040 },
    { -880, -1040 },
    { -1220, -1040 },
    { -280, -1540 },
    { -1040, -1040 },
    { 1200, 520 },
    { -1880, -1040 },
    { -980, -1120 },
    { -920, -1040 },
};

s16 D_800CF158[10] = { 500, 600, 700, 800, 1000, 1200, 1400, 1600, 3000, 0 };

LightRgb D_800CF16C[49] = {
    { 1280, 1280, 1280 },
    { 1400, 1400, 1300 },
    { 1280, 1200, 1200 },
    { 1500, 1400, 1280 },
    { 1200, 1280, 1280 },
    { 1300, 1300, 1300 },
    { 660, 1000, 1140 },
    { 1100, 1100, 1100 },
    { 980, 980, 880 },
    { 1500, 1500, 1360 },
    { 1100, 1280, 1240 },
    { 1440, 1320, 1300 },
    { 1300, 1060, 960 },
    { 1500, 1200, 1100 },
    { 1600, 1400, 1380 },
    { 1100, 1200, 1200 },
    { 1060, 1280, 1120 },
    { 1100, 1280, 1140 },
    { 1400, 1500, 1500 },
    { 1200, 1200, 1280 },
    { 1440, 1500, 1540 },
    { 1400, 1300, 1300 },
    { 1360, 1300, 1240 },
    { 1500, 1500, 1400 },
    { 1100, 1100, 1200 },
    { 900, 1000, 1200 },
    { 1300, 1000, 1000 },
    { 1500, 1500, 1500 },
    { 1680, 1680, 1680 },
    { 1280, 1280, 1200 },
    { 1280, 1500, 2200 },
    { 1140, 1240, 1280 },
    { 900, 900, 900 },
    { 1200, 1200, 1200 },
    { 1000, 1000, 1100 },
    { 1500, 1000, 300 },
    { 1240, 1240, 1240 },
    { 1800, 1800, 1800 },
    { 2000, 2000, 1900 },
    { 840, 900, 1040 },
    { 1240, 1400, 1600 },
    { 1060, 1060, 1280 },
    { 940, 940, 1100 },
    { 740, 720, 720 },
    { 180, 180, 180 },
    { 320, 320, 320 },
    { 1080, 1080, 1260 },
    { 360, 520, 700 },
    { 1280, 1280, 1280 },
};

LightRgb D_800CF294[107] = {
    { 3256, 3216, 2336 },
    { 3436, 2736, 2376 },
    { 3756, 2816, 516 },
    { 2596, 2476, 2396 },
    { 3276, 3276, 3036 },
    { 4096, 4096, 2976 },
    { 2900, 2900, 2800 },
    { 3356, 3336, 3196 },
    { 3736, 3796, 3496 },
    { 4096, 4096, 3616 },
    { 3936, 3436, 2256 },
    { 3256, 3156, 2336 },
    { 2416, 3336, 3296 },
    { 3216, 3296, 3156 },
    { 3196, 2656, 2276 },
    { 1316, 2776, 3976 },
    { 2476, 2636, 2256 },
    { 3276, 4096, 0 },
    { 4096, 2116, 296 },
    { 2656, 3136, 2136 },
    { 4096, 4096, 2016 },
    { 3076, 3076, 2996 },
    { 3276, 3416, 3516 },
    { 2756, 4096, 3736 },
    { 4096, 1216, 0 },
    { 4076, 3816, 4016 },
    { 4096, 1916, 2616 },
    { 4096, 1016, 856 },
    { 4096, 916, 1036 },
    { 2636, 2716, 3696 },
    { 2596, 2716, 4036 },
    { 4096, 0, 0 },
    { 4076, 3496, 4016 },
    { 2936, 4096, 3416 },
    { 4096, 4096, 4096 },
    { 3276, 4096, 3296 },
    { 4096, 4096, 0 },
    { 2576, 3016, 4096 },
    { 2216, 2476, 2956 },
    { 4096, 3876, 3876 },
    { 4096, 4036, 3236 },
    { 4096, 2256, 636 },
    { 3736, 3996, 4096 },
    { 1576, 2676, 4096 },
    { 2656, 2716, 3276 },
    { 2816, 3216, 4036 },
    { 2996, 3216, 4016 },
    { 1236, 1616, 3716 },
    { 776, 1996, 4076 },
    { 416, 1956, 4096 },
    { 2856, 3696, 3556 },
    { 2456, 2856, 3996 },
    { 4096, 2376, 456 },
    { 3416, 3776, 4056 },
    { 2516, 2556, 2616 },
    { 3436, 4016, 4096 },
    { 3056, 4096, 3836 },
    { 3396, 3976, 4096 },
    { 2836, 3436, 4036 },
    { 3836, 4056, 3456 },
    { 1256, 1956, 4096 },
    { 1316, 1596, 2136 },
    { 2356, 3476, 4036 },
    { 2196, 2496, 2656 },
    { 1636, 3916, 4096 },
    { 2596, 2976, 3936 },
    { 1416, 2676, 4096 },
    { 3396, 4016, 4096 },
    { 1096, 2616, 4096 },
    { 4096, 0, 1236 },
    { 2336, 2396, 2516 },
    { 1696, 3396, 3576 },
    { 3036, 3036, 1536 },
    { 1956, 2916, 3156 },
    { 4096, 3456, 0 },
    { 0, 3156, 4096 },
    { 2596, 3256, 3396 },
    { 4096, 1816, 286 },
    { 3396, 3356, 3076 },
    { 2616, 2636, 2496 },
    { 1816, 2616, 3056 },
    { 2236, 2396, 2616 },
    { 3016, 3236, 2676 },
    { 2896, 2876, 2816 },
    { 4096, 3236, 616 },
    { 2776, 2916, 3836 },
    { 2776, 2676, 2416 },
    { 2636, 2636, 2676 },
    { 2636, 2636, 2676 },
    { 2636, 2636, 2676 },
    { 3456, 3236, 3136 },
    { 3496, 3376, 2976 },
    { 2316, 2356, 2036 },
    { 2296, 2316, 2336 },
    { 1800, 1800, 1700 },
    { 1900, 1900, 1700 },
    { 3316, 3216, 3336 },
    { 1656, 1456, 2356 },
    { 2536, 2896, 3276 },
    { 4096, 4096, 3536 },
    { 3036, 3036, 2896 },
    { 1236, 776, 576 },
    { 936, 1236, 1836 },
    { 2116, 2136, 2116 },
    { 2776, 2716, 2216 },
    { 616, 616, 736 },
    { 2496, 2496, 2496 },
};

AreaLight::AreaLight(Task* parent, u32 id, s32 map, s32 no, s32 newFlag) : Task(parent, id, eEnabled)
{
    AreaLightInfo* first;

    flag = newFlag;
    if (D_800CA2E4->func_80067B58())
    {
        first = D_800CF060[map];
    }
    else
    {
        first = D_800CEF94[map];
    }

    AreaLightInfo* info = (AreaLightInfo*)(no * sizeof(AreaLightInfo) + (u32)first);
    s32 n = info->type & 0x3F;

    color.r = D_800CF294[info->color].r;
    color.g = D_800CF294[info->color].g;
    color.b = D_800CF294[info->color].b;
    ambient.r = D_800CF16C[info->ambient].r;
    ambient.g = D_800CF16C[info->ambient].g;
    ambient.b = D_800CF16C[info->ambient].b;
    pos.x = info->x;
    pos.y = info->y;
    pos.z = info->z;
    wasSeen = -1;
    wasOff = 1;
    kind = info->type >> 6;
    switch (kind)
    {
    case eSun:
        sun.Create();
        model.Create();
        model->local.Identity();
        func_80045694(&model->local, D_800CF098[n].x, D_800CF098[n].y, 0);
        model->func_8004F2E0(D_800C74D4->world->camera);
        sun->model = model;
        sun->color.Set(color.r, color.g, color.b);
        D_800C74D4->world->nodes.AddGlow(&sun->link);
        break;
    case eGlow:
        glow.Create();
        model.Create();
        model->local.Identity();
        model->local.SetTrans(&pos);
        model->func_8004F2E0(D_800C74D4->world->camera);
        glow->model = model;
        glow->color.Set(color.r, color.g, color.b);
        glow->range = (u32)(D_800CF158[n] * D_800CF158[n]) >> 12;
        D_800C74D4->world->nodes.AddGlow(&glow->link);
        break;
    }
}

inline void Hide(AreaLight* light)
{
    if (light->kind != AreaLight::eSun)
    {
        light->glow->flags &= ~1;
    }
    else
    {
        light->sun->flags &= ~1;
    }
}

inline void Show(AreaLight* light)
{
    if (light->kind != AreaLight::eSun)
    {
        light->glow->flags |= 1;
    }
    else
    {
        light->sun->flags |= 1;
    }
}

s32 AreaLight::Update()
{
    s8 isChanged = 0;
    s8 isOff;

    if (flag != 0)
    {
        isOff = D_800C5640->func_8001CBD8(flag, 0);
    }
    else
    {
        isOff = 0;
    }

    s8 change = wasOff ^ isOff;

    wasOff = isOff;
    if (change)
    {
        isChanged = 1;
        if (isOff)
        {
            goto hide;
        }
    }
    else if (isOff)
    {
    hide:
        Hide(this);
        return 0;
    }

    if (D_800CA2E4->unk74 == 0 && wasSeen == 0 && !isChanged)
    {
        return 0;
    }
    wasSeen = 0;
    if (D_800CA2E4->func_80067A00(0, &pos) || D_800CA2E4->func_80067B58())
    {
        Show(this);
        ((SVec*)D_800C74D4->world->unkC4)->SetAngles(ambient.r, ambient.g, ambient.b);
    }
    else
    {
        Hide(this);
    }
    return 0;
}
