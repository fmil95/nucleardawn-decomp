#include "main/fade.h"
#ifdef PLATFORM_PC
#include "main/screen.h"

/* A screen over the game, such as the menu, is up and draws all of its picture every step: what is
 * left of the slight darkening before it would only make that flicker, and be black for one at the end. */
static inline s32 IsScreenOver()
{
    return D_800C6904 != NULL && D_800C6904->previous != NULL;
}
#endif

static DR_ENV D_800D82D0[2];
static DR_ENV D_800D8350[2];

s32 D_800C8BD4 = 0;
s32 D_800C8BD8 = 0;
s32 D_800C8BDC = 0;
s32 D_800C8BE0 = 0;
s32 D_800C8BE4 = 0;
s32 D_800C8BE8 = 0;
u8 D_800C8BEC[4] = { 0, 0, 0, 0 };
u8 D_800C8BF0[4] = { 0, 0, 0, 0 };
Fade* D_800C8BF4 = NULL;

s32 Fade::Update()
{
    s32 state = D_800C8BD8;

    switch (state)
    {
    case 0:
        if (D_800C8BD4 < D_800C8BE8)
        {
            break;
        }
        D_800C8BD8 = 1;
    case 1:
        if (D_800C8BD4 < D_800C8BE4)
        {
            s32 color[3];

            for (s32 i = 0; i < 3; i++)
            {
                color[i] = D_800C8BF0[i] + (D_800C8BEC[i] - D_800C8BF0[i]) * D_800C8BD4 / D_800C8BE4;
            }
            func_80044A20(color[0], color[1], color[2]);
            func_800447B4();
            break;
        }
        D_800C8BD8++;
    case 2:
        if (D_800C8BD4 < D_800C8BE0)
        {
            func_800447B4();
            break;
        }
#ifdef PLATFORM_PC
        if (IsScreenOver())
        {
            D_800C8BD8 = -1;
            break;
        }
#endif
        if (!(D_800C8BDC & 1))
        {
            func_80044A30(0, 0, 0);
        }
        D_800C8BD8 = -1;
        break;
    }
    if (D_800C8BD8 != state)
    {
        D_800C8BD4 = 0;
    }
    else
    {
        D_800C8BD4++;
    }
    return 0;
}

void Fade::func_800447B4()
{
    DISPENV disp;
    DRAWENV draw;
    DRAWENV old;

#ifdef PLATFORM_PC
    if (IsScreenOver())
    {
        return;
    }
    psx_pictures_over();
#endif
    GetDispEnv(&disp);
    GetDrawEnv(&draw);
    old = draw;
    draw.clip = disp.disp;
    draw.ofs[0] = disp.disp.x + (disp.disp.w >> 1);
    draw.ofs[1] = disp.disp.y + (disp.disp.h >> 1);
    draw.dtd = 1;
    draw.dfe = 1;
    draw.isbg = 0;
    SetDrawEnv(&D_800D82D0[buffer], &draw);
    DrawPrim(&D_800D82D0[buffer]);

    TILE* tile = &tiles[buffer];
    tile->r0 = r;
    tile->g0 = g;
    tile->b0 = b;
    DrawPrim(&tpages[buffer]);
    DrawPrim(tile);
    old.isbg = 0;
    SetDrawEnv(&D_800D8350[buffer], &old);
    DrawPrim(&D_800D8350[buffer]);
    buffer ^= 1;
}

s32 func_80044960(void)
{
    return D_800C8BD8 == -1;
}

struct FadeColor
{
    u8 rgb[3];

    FadeColor(s32 n) { rgb[0] = rgb[1] = rgb[2] = n; }
};

inline void SetColors(const FadeColor* first, const FadeColor* last)
{
    for (s32 i = 0; i < 3; i++)
    {
        D_800C8BF0[i] = first->rgb[i];
        D_800C8BEC[i] = last->rgb[i];
    }
}

s32 func_80044978(s32 from, s32 to, s32 delay, s32 time, s32 hold)
{
    FadeColor first(from);
    FadeColor last(to);

    SetColors(&first, &last);
    D_800C8BE8 = delay;
    D_800C8BE4 = time;
    D_800C8BE0 = hold;
    D_800C8BD8 = 0;
    D_800C8BD4 = 0;
    D_800C8BDC = 0;
    return 1;
}

void Fade::func_80044A20(s32 newR, s32 newG, s32 newB)
{
    r = newR;
    g = newG;
    b = newB;
}

void Fade::func_80044A30(s32 newR, s32 newG, s32 newB)
{
    RECT rect;

    setRECT(&rect, 0, 0, 320, 480);
    func_8002DB28(&rect, newR, newG, newB);
}

Fade::~Fade()
{
    D_800C8BF4 = NULL;
}

Fade::Fade(Task* parent, s32 id) : Task(parent, id, 2)
{
    D_800C8BD8 = -1;
    D_800C8BD4 = 0;
    buffer = 0;
    setTile(&tiles[0]);
    setXY0(&tiles[0], WIDE_X(-160), -120);
    setWH(&tiles[0], WIDE_W(320), 240);
    setRGB0(&tiles[0], 0, 0, 0);
    setSemiTrans(&tiles[0], 1);
    tiles[1] = tiles[0];
    SetDrawTPage(&tpages[0], 0, 1, 0x40);
    tpages[1] = tpages[0];
    D_800C8BF4 = this;
}
