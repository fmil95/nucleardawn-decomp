#pragma implementation
#include "alert_mark.h"
#include "sound.h"

void AlertMark::func_8009003C() {
    OrderTable* table = GetScreenTable();
    QuadPoly* poly = &polys[table->buffer & 1];
    PrimXY xy[4];

    xy[0].x = xy[2].x = -24;
    xy[0].y = xy[1].y = -110;
    xy[1].x = xy[3].x = 24;
    xy[2].y = xy[3].y = -85;
    poly->SetXY(xy);
    poly->SetClut(clut);
    poly->Add(table->GetTag(10));
}

s32 AlertMark::Update() {
    if (loops >= 2 && time == 0) {
        return 2;
    }
    if (D_800C5640->func_8001CD64(0x856)) {
        return 0;
    }

    const s8 times[5] = {20, 4, 4, 4, 0};

    if (--time < 0) {
        frame++;
        time = times[frame];
        if (time == 0) {
            frame = 0;
            time = times[0];
            loops++;
        }
        if (frame == 1) {
            D_800C8000->func_80035C20(26);
        }
    }
    clut = texture.GetClut(frame);
    func_8009003C();
    return 0;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/alert_mark", Update__9AlertMark);
}

AlertMark::AlertMark(Task* parent, u32 id) : Task(parent, id, eEnabled) {
    texture.Load(0x2AF8002D);
    func_800A3B68(&texture, (TrailPoly*)polys, 0x20, 1, 1, 0, 0);
    time = 4;
    loops = 0;
    frame = 1;
    D_800C8000->func_80035C20(26);
}
