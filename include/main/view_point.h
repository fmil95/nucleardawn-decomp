#ifndef MAIN_VIEW_POINT_H
#define MAIN_VIEW_POINT_H

/* Included by game.h */

/* Position and lens of the camera of a world */
struct ViewPoint : public Matrix
{
    SVec sides[4];  /* normals of the planes at the sides of the view */
    Vec3 min;       /* box around the part of the world that is visible */
    Vec3 max;
    Vec3 middle;    /* the positions are relative to it */
    Vec3 pos;
    s32 left;       /* sides at the far plane */
    s32 top;
    s32 right;
    s32 bottom;
    u16 nearZ;
    u16 farZ;
    u32 distance;

    ViewPoint();
    void func_8004D644(u32 zoom, u32 distance, s32 nearZ, s32 farZ); /* lens */
    void SetZoom(s32 zoom) { func_8004D644(zoom, distance, nearZ, farZ); }
};

#endif /* MAIN_VIEW_POINT_H */
