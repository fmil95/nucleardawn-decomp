#pragma implementation "picture_view.h"
#include "picture_view.h"
#include <libpress.h>

inline PictureView::PictureView(s32 priority) : DrawNode(priority) {
    height = 240;
    width = 320;
    data = 0;
    pixels = (u32*)0x8010B000;
    codes = (u32*)0x800F3000;
    table = (u32*)0x8010B000;
    stripSize = height * 8;
    DecDCTReset(0);
    DecDCTvlcBuild((u16*)table);
}

inline PictureView::~PictureView() {
}

inline u32* PictureView::GetOrderTable() {
    s32 f = flags;

    if (!(f >> 2 & 1)) {
        if ((f >> 1 & 1) && data != 0) {
            func_800BE68C();
        }
        flags ^= 1;
    }
    return NULL;
}

inline void PictureView::func_800BE764(s32 addr) {
    data = addr;
    if (DecDCTvlc2((u_long*)addr, (u_long*)codes, (DECDCTTAB)table)) {
        PrintDebug(1, "DecDCTvlc2 Error\n");
        return;
    }
    DecDCTin((u_long*)codes, 0);
    for (s32 i = 0; i < width / 16; i++) {
        DecDCTout((u_long*)(pixels + stripSize * i), stripSize);
        DecDCToutSync(0);
    }
}

void PictureView::func_800BE68C() {
    RECT rect;
    s32 i;
    s32 y = ((D_800C7654->flags & 1) ^ 1) * 240;

    rect.w = 16;
    rect.x = 0;
    rect.y = y + (240 - height) / 2;
    rect.h = height;
    for (i = 0; i < width / 16; i++) {
        LoadImage(&rect, (u_long*)(pixels + stripSize * i));
        rect.x += 16;
    }
}

/* Not matching yet (tools/nonmatching.py) */
extern "C" {
INCLUDE_ASM("../asm/main/nonmatchings/main/picture_view", func_800BE68C__11PictureView);
}
