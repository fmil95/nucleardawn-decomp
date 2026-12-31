#ifndef MAIN_PICTURE_VIEW_H
#define MAIN_PICTURE_VIEW_H

#pragma interface

#include "main/draw_screen.h"

/* Compressed picture that is drawn behind the scene */
class PictureView : public DrawNode
{
public:
    u32* table;    /* of the decoder */
    s32 data;      /* loaded picture, 0: none */
    u32* pixels;
    u32* codes;
    s32 width;
    s32 height;
    s32 stripSize; /* words of a strip of 16 pixels */

    PictureView(s32 priority);    /* func_800BE8BC */
    virtual ~PictureView();       /* func_800BE894 */
    virtual u32* GetOrderTable(); /* func_800BE824 */
    void func_800BE764(s32 addr); /* decode */
    void func_800BE68C();         /* copy to the video memory */
};

#endif /* MAIN_PICTURE_VIEW_H */
