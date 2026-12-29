#include "anim_sprite.h"

static s32 GetWidth(TextureInfo* info);
static s32 GetHeight(TextureInfo* info);

void AnimSprite::func_800BFB04() {
    Texture texture;

    if (!(stop & 1)) {
        if (--wait == 0) {
            changed = 2;
            frame++;
            wait = anim[frame].time;
            if (wait != 0) {
                if (wait == -1) {
                    wait = 1;
                    stop = 0;
                    frame = -1;
                    return;
                }
            } else {
                stop |= 1;
            }
            texture.Load(anim[frame].texture);

            s16 w = anim[frame].width << (D_800CA2E4->func_80067B58() ^ 1);
            s16 h = anim[frame].height << (D_800CA2E4->func_80067B58() ^ 1);
            s32 x = w;
            s32 y = h;

            corners[0].x = -x;
            corners[1].x = x;
            corners[2].x = -x;
            corners[3].x = x;
            corners[0].y = -y;
            corners[1].y = -y;
            corners[2].y = y;
            corners[3].y = y;
            tpage = texture.info->tpage;
            clut = texture.info->clut;
            u0 = texture.info->u;
            v0 = texture.info->v;

            s32 last = GetWidth(texture.info) * 4 - 1;
            s16 u = u0 + last;
            if (u >= 256) {
                u--;
            }

            last = GetHeight(texture.info) - 1;

            s16 v = v0 + last;
            if (v >= 256) {
                v--;
            }
            u1 = u;
            v1 = v;
        }
    }
}

void AnimSprite::func_800BFD60(s32 id) {
    anim = D_800D07E4[id];
    wait = 1;
    stop = 0;
    frame = -1;
}

void AnimSprite::func_800BFD90(s32 id) {
    anim = D_800D07E4[id];
}

AnimSprite::AnimSprite(Task* parent, s32 id) : Task(parent, id, 2) {
    wait = 1;
    stop = 0;
    frame = -1;
}

static s32 GetHeight(TextureInfo* info) { return info->h; }

static s32 GetWidth(TextureInfo* info) { return info->w; }
