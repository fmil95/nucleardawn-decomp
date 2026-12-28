#include "outside.h"
#include "event_screen.h"

Outside::Outside(Task* parent, u32 kind) : Task(parent, 0x84, 2) {
    s32 sceneryId = 0;
    s32 height = 0;
    s32 width = 0;
    s32 depth = 0;
    s32 trainKind = 0;
    u32 range = D_800C7654->fogRange;
    s32 speed = 0x80;
    s32 skyId;
    s32 trainId;
    s32 fogR;
    s32 fogG;
    s32 fogB;
    s32 backR;
    s32 backG;
    s32 backB;

    switch (kind) {
    case 0:
    default:
        sceneryId = 0x14010000;
        height = -0x1C00;
        width = 0x37;
        depth = 0x20;
        speed = 0x40;
        skyId = 0x14010000;
        trainId = 0x14010000;
        fogR = 0x1C;
        fogG = 0x29;
        fogB = 0x4C;
        backR = 0;
        backG = 0xB;
        backB = 0x2C;
        range = D_800C7654->fogRange * 6U / 4;
        break;
    case 1:
        sceneryId = 0x14020000;
        height = -0x3900;
        width = 0x3F;
        depth = 0x3A;
        speed = 0x24;
        skyId = 0x14020000;
        trainId = 0x14020000;
        fogR = 0x45;
        fogG = 0x5F;
        fogB = 0x7F;
        backR = 0xA4;
        backG = 0xA9;
        backB = 0xC8;
        range = D_800C7654->fogRange * 6U / 4;
        break;
    case 2:
        sceneryId = 0x14030005;
        height = -0x1F80;
        width = 0x3F;
        depth = 0x32;
        speed = 0x24;
        skyId = 0x14030000;
        trainId = 0x14030000;
        fogR = 0x50;
        fogG = 0x60;
        fogB = 0x73;
        backR = 0x9E;
        backG = 0xA7;
        backB = 0xFA;
        range = D_800C7654->fogRange * 6U / 4;
        break;
    case 3:
        sceneryId = 0x14040000;
        height = -0x1E00;
        width = 0x35;
        depth = 0x32;
        speed = 0x24;
        skyId = 0x14040000;
        trainId = 0x14040000;
        fogR = 0x6E;
        fogG = 0x96;
        fogB = 0xB6;
        backR = 0xBD;
        backG = 0xD3;
        backB = 0xFF;
        range = D_800C7654->fogRange * 6U / 4;
        break;
    case 4:
        sceneryId = 0x14050012;
        height = -0x1180;
        width = 0x66;
        depth = 0x32;
        speed = 0x30;
        skyId = 0x14050000;
        trainId = 0x14050001;
        fogR = 0x1D;
        fogG = 0x1E;
        fogB = 0x1E;
        backR = 0x24;
        backG = 0x2A;
        backB = 0x37;
        range = D_800C7654->fogRange * 6U / 4;
        break;
    case 5:
        height = -0x2000;
        width = 0x30;
        depth = 0x36;
        speed = 0x40;
        skyId = 0x14060000;
        trainId = 0x14060000;
        fogR = 0;
        fogG = 0;
        fogB = 0;
        backR = 0;
        backG = 0;
        backB = 0;
        range = D_800C7654->fogRange;
        break;
    case 6:
        trainKind = 1;
        sceneryId = 0;
        skyId = 0;
        trainId = 0x14070000;
        fogR = 0;
        fogG = 0;
        fogB = 0;
        backR = 0;
        backG = 0;
        backB = 0;
        break;
    case 12:
        sceneryId = 0x14080027;
        height = -0x3200;
        width = 0x55;
        depth = 0x20;
        speed = 0x2D;
        skyId = 0x14080000;
        trainId = 0x14080000;
        fogR = 0x39;
        fogG = 0x44;
        fogB = 0x53;
        backR = 0;
        backG = 0x23;
        backB = 0x3C;
        range = D_800C7654->fogRange * 2;
        break;
    case 7:
        sceneryId = 0x14090003;
        height = -0x2080;
        width = 0x73;
        depth = 0x32;
        speed = 0x23;
        skyId = 0x14090000;
        trainId = 0x14090000;
        fogR = 0x41;
        fogG = 0x4B;
        fogB = 0x5A;
        backR = 0x32;
        backG = 0x41;
        backB = 0x5A;
        range = D_800C7654->fogRange * 2;
        break;
    case 8:
        sceneryId = 0x140A000E;
        height = -0x2F80;
        width = 0x73;
        depth = 0x20;
        speed = 0x23;
        skyId = 0x140A0000;
        trainId = 0x140A0000;
        fogR = 0xF;
        fogG = 0xF;
        fogB = 0x14;
        backR = 0;
        backG = 0x14;
        backB = 0x2D;
        range = D_800C7654->fogRange * 2;
        break;
    case 9:
        sceneryId = 0x140B0000;
        height = -0x1F80;
        width = 0x3F;
        depth = 0x32;
        speed = 0x24;
        skyId = 0x140B0000;
        trainId = 0x140B0000;
        fogR = 0x50;
        fogG = 0x60;
        fogB = 0x7F;
        backR = 0xC2;
        backG = 0xCD;
        backB = 0xFA;
        range = D_800C7654->fogRange * 6U / 4;
        break;
    case 10:
        sceneryId = 0x140C0000;
        height = -0xA00;
        width = 0x64;
        depth = 0x50;
        speed = 0x97;
        skyId = 0x140C0000;
        trainId = 0x140C0000;
        fogR = 0x25;
        fogG = 0x41;
        fogB = 0x65;
        backR = 0x27;
        backG = 0x33;
        backB = 0x67;
        range = D_800C7654->fogRange * 6U / 5;
        break;
    case 11:
        sceneryId = 0x140D0000;
        height = -0x1080;
        width = 0x3F;
        depth = 0x32;
        speed = 0x24;
        skyId = 0x140D0000;
        trainId = 0x140D0000;
        fogR = 0x45;
        fogG = 0x6A;
        fogB = 0x8E;
        backR = 0x72;
        backG = 0x8F;
        backB = 0xFF;
        range = D_800C7654->fogRange * 6U / 4;
        break;
    }
    D_800C7654->SetBack(backR, backG, backB);
    if (sceneryId != 0) {
        scenery.Load(sceneryId, 0x2AA, height, width, depth, range, speed);
    }
    palettes[0] = new FogPalette(0xA700, 0x4000, 0x3E0, 0x110, 0x20, GetDepthTable());
    palettes[1] = new FogPalette(0xA700, 0x4000, 0x300, 0x100, 0x100, GetDepthTable());
    palettes[2] = new FogPalette(0xA700, 0x4000, 0x300, 0x108, 0x100, GetDepthTable());
    palettes[3] = new FogPalette(0xA700, 0x4000, 0x380, 0x110, 0x60, GetDepthTable());
    palettes[0]->MakeFades(0x80, 0x80, 0x80, 0x1000);
    palettes[1]->MakeFades(fogR, fogG, fogB, 0x1000);
    palettes[2]->MakeFades(fogR, fogG, fogB, 0x1000);
    palettes[3]->MakeFades(fogR, fogG, fogB, 0x1000);
    gte_SetFarColor(fogR, fogG, fogB);
    if (skyId != 0) {
        sky.func_800356E0(D_800C7FF8, skyId);
    }

    CarInfo** cars;
    s32 firstArea = 0;
    s32 bank = 0x08060000;

    if (kind == 0) {
        cars = D_800E82E8;
        bank = 0x08090000;
    } else if (D_800CA2E4->func_80064480() == 50) {
        cars = D_800E0E08;
    } else if (D_800C5640->func_8001CD64(0x850)) {
        cars = D_800E0E54;
        firstArea = 9;
    } else if (D_800C5640->func_8001CD64(0x851)) {
        cars = D_800E0E74;
    } else {
        switch (D_800C5640->func_8001CD64(0x6AC)) {
        case 1:
            cars = D_800E0E4C;
            break;
        case 2:
            cars = D_800E51B0;
            break;
        case 3:
            cars = D_800E51A0;
            bank = 0x080A0000;
            break;
        default:
            cars = D_800E0E08;
            break;
        }
    }
    train = new PlayerTrain(parent, 4, cars, trainId, trainKind, D_800C8004, &sky, firstArea, bank);
    switch (kind) {
    case 6:
        D_800C800C = 0;
        train->flags |= 8;
        break;
    case 3:
    case 10:
        D_800C800C = -0x100;
        if (D_800CA2E4->func_80063C58() != 13) {
            train->flags |= 8;
        }
        break;
    }
    D_800C7654->Enable();
}

s32 Outside::Update() {
    if (sky.IsLoaded()) {
        Vec3 pos;

        D_800CC5FC->GetPos(&pos);
        SetView((MATRIX*)&D_800C8004->unkC4[8]);
        sky.func_80034888(&D_800C74D4->world->objects, &pos);
    }
    if (scenery.IsLoaded()) {
        SetView((MATRIX*)&D_800C8004->unkC4[8]);
        scenery.Draw(&D_800C8004->objects, (Matrix*)&D_800C8004->unkC4[8]);
    }
    if (palettes[0] != NULL) {
        palettes[0]->Add();
    }
    if (palettes[1] != NULL) {
        palettes[1]->Add();
    }
    if (palettes[2] != NULL) {
        palettes[2]->Add();
    }
    if (palettes[3] != NULL) {
        palettes[3]->Add();
    }
    return 0;
}

void Outside::AddLastCars() {
    train->motion.func_80038614(0);
    new LastCars(GetParent(), 4, D_800E9398, 0x14050000, D_800C8004, &sky, 0x11);
}

void Outside::AddOtherTrain() {
    train->motion.func_80038614(0);
    s32 id = 0x140B0001;
    if (D_800CA2E4->func_8006AD3C() == 2) {
        id = 0x14030001;
    }
    new OtherTrain(GetParent(), 4, D_800E9F08, id, D_800C8004, &sky, 0x10);
}

Outside::~Outside() {
    delete palettes[0];
    delete palettes[1];
    delete palettes[2];
    delete palettes[3];
}

extern "C" {

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", func_800DBE78);

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", func_800DBFAC);

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", func_800DC53C);

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", func_800DCC08);

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", func_800DCE6C);

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", func_800DCF20);

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", func_800DCF68);

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", Load__14SceneryTextureUiiiiiii);

INCLUDE_ASM("../asm/gl_20/nonmatchings/gl_20/outside", Draw__14SceneryTextureP7ObjListP6Matrix);

} // extern "C"
