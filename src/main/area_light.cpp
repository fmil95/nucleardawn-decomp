#pragma implementation
#include "area_light.h"
#include "flag_table.h"

AreaLight::AreaLight(Task* parent, u32 id, s32 map, s32 no, s32 newFlag) : Task(parent, id, eEnabled) {
    AreaLightInfo* first;

    flag = newFlag;
    if (D_800CA2E4->func_80067B58()) {
        first = D_800CF060[map];
    } else {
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
    switch (kind) {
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

inline void Hide(AreaLight* light) {
    if (light->kind != AreaLight::eSun) {
        light->glow->flags &= ~1;
    } else {
        light->sun->flags &= ~1;
    }
}

inline void Show(AreaLight* light) {
    if (light->kind != AreaLight::eSun) {
        light->glow->flags |= 1;
    } else {
        light->sun->flags |= 1;
    }
}

s32 AreaLight::Update() {
    s32 isChanged = 0;
    s8 isOff;

    if (flag != 0) {
        isOff = D_800C5640->func_8001CBD8(flag, 0);
    } else {
        isOff = 0;
    }

    s8 change = wasOff ^ isOff;

    wasOff = isOff;
    if (change) {
        isChanged = 1;
    }
    if (isOff) {
        Hide(this);
        return 0;
    }

    s32 isSeen = 0;

    if (D_800CA2E4->unk74 == 0 && wasSeen == 0 && !isChanged) {
        return 0;
    }
    wasSeen = 0;
    if (D_800CA2E4->func_80067A00(0, &pos) || D_800CA2E4->func_80067B58()) {
        isSeen = 1;
    }
    if (isSeen) {
        Show(this);
        ((SVec*)D_800C74D4->world->unkC4)->SetAngles(ambient.r, ambient.g, ambient.b);
    } else {
        Hide(this);
    }
    return 0;
}
/* Not matching yet (tools/nonmatching.py) */
extern "C" { INCLUDE_ASM("../asm/main/nonmatchings/main/area_light", Update__9AreaLight); }
