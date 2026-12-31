#include "main/hit_shapes.h"
#include "resource_list_code.h"

ShapeTable* D_800CA5B8 = NULL;

HitShape::~HitShape() { Release(D_800CA5B8); }

HitShape::HitShape()
{
}

ShapeFile* ShapeTable::func_8006C6B4(ShapeFile* file)
{
    file->items = (ShapeItem*)(sizeof(ShapeFile) / 4);

    ShapeFile* added = file;

    if (Add(added) == NULL)
    {
        return NULL;
    }

    ShapeItem* item = added->items + added->itemCount;

    while (item > added->items)
    {
        item--;
        item->data = (u32*)file + (u32)item->data / 4;
    }
    return added;
}

ShapeTable::ShapeTable() { D_800CA5B8 = this; }
