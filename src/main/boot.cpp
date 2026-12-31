#include "main/boot.h"
#include "main/main_parts.h"
#include <libgpu.h>
#include <libetc.h>

void func_800E3C98(s32 no)
{
    TIM_IMAGE image;
    POLY_FT4 polys[2];
    RECT screen;
    s32 count = 0;
    s32 i = 0;
    s32 k;

    while (1)
    {
        if (!(i < 2))
        {
            break;
        }

        BootPicture* picture = &D_800D9800[no];
        u_long* file = i == 0 ? picture->files[0] : picture->files[1];

        if (file == NULL)
        {
            break;
        }

        POLY_FT4* poly = &polys[i];

        count++;
        OpenTIM(file);
        while (ReadTIM(&image) == NULL)
        {
        }
        if (image.caddr != NULL)
        {
            LoadImage(image.crect, image.caddr);
            setClut(poly, image.crect->x, image.crect->y);
        }
        if (image.paddr != NULL)
        {
            LoadImage(image.prect, image.paddr);
            setTPage(poly, picture->mode, 0, image.prect->x & 0x3C0, image.prect->y);
        }
        setPolyFT4(poly);
        setRGB0(poly, 0x70, 0x70, 0x70);

        s32 h = image.prect->h;

        if (h == 256)
        {
            h = 255;
        }
        setUV4(poly, 0, 0, 0, h, 255, 0, 255, h);

        s32 x = picture->x + i * 256;
        s32 y = picture->y;

        setXY4(poly, x, y, x, y + h, x + 256, y, x + 256, y + h);
        i++;
    }
    func_8001C708(640, 480);
    setRECT(&screen, 0, 0, 640, 480);
    func_8002DB28(&screen, 0, 0, 0);
    DrawSync(0);
    for (k = 0; k < count; k++)
    {
        DrawPrim(&polys[k]);
    }
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
}
