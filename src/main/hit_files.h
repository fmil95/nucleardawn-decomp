#ifndef MAIN_HIT_FILES_H
#define MAIN_HIT_FILES_H

#include "game.h"
#include "resource_list.h"

/* Files of shapes and of collision models that are in memory */
struct ShapeItem {
    u32* data; /* until it is added: offset in the file */
};
struct HitModelItem {
    u32* data;
};
typedef ResourceList<ShapeItem> ShapeFile;
typedef ResourceList<HitModelItem> HitModelFile;

class ShapeTable : public ShapeFile {
public:
    ShapeTable(); /* func_8006C74C */
    void* operator new(size_t size) { return malloc3(size); }
    ShapeFile* func_8006C6B4(ShapeFile* file); /* add */
};

class HitModelTable : public HitModelFile {
public:
    HitModelTable(); /* func_8006C4F4 */
    void* operator new(size_t size) { return malloc3(size); }
    HitModelFile* func_8006C45C(HitModelFile* file); /* add */
};

#endif /* MAIN_HIT_FILES_H */
