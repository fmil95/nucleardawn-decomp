#ifndef GL_02_PICTURE_PAGE_H
#define GL_02_PICTURE_PAGE_H

#include "route_map.h"

/* Page of pictures of the result screens */
struct PagePicture {
    s32 texture;
    s16 x;
    s16 y;
};

struct PageInfo {
    enum { LANGUAGES = 7, PICTURES = 3 };

    s32 imageFile;
    s32 packFile;
    PagePicture pictures[LANGUAGES][PICTURES];
};

/* A picture wider than a texture page has two parts */
struct PagePoly {
    QuadPoly parts[2][2];

    QuadPoly* Left(s32 n) { return &parts[0][n]; }
    QuadPoly* Right(s32 n) { return &parts[1][n]; }
    void Add(OrderTable* table, s32 buffer, s32 z) {
        Left(buffer)->Add(table->GetTag(z));
        Right(buffer)->Add(table->GetTag(z));
    }
};

class PicturePage : public Task {
public:
    enum { eLoad, eShow, eFadeOut, eClose };
    enum { LAST = 4 };

    s16 no;
    s16 step;
    s32 frames;
    s32 total;
    s32* count;
    s32 image;
    s32 pack;
    s32 imageFile;
    s32 packFile;
    u32 shown; /* bit for each picture */
    const PageInfo* info;
    PagePoly polys[PageInfo::PICTURES];

    PicturePage(Task* parent, s32 id, s16 no, s32* count);
    virtual s32 Update();
    virtual ~PicturePage();

    void MakePolys();
    void Show();
};

extern s32 D_800C5628; /* language */

#endif /* GL_02_PICTURE_PAGE_H */
