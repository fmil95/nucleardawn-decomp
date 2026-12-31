#include "main/hit_models.h"
#include "resource_list_code.h"

HitModelTable* D_800CA5B4 = NULL;

HitModelRef::~HitModelRef() { Release(D_800CA5B4); }

HitModelRef::HitModelRef()
{
}

HitModelFile* HitModelTable::func_8006C45C(HitModelFile* file)
{
    file->items = (HitModelItem*)(sizeof(HitModelFile) / 4);

    HitModelFile* added = file;

    if (Add(added) == NULL)
    {
        return NULL;
    }

    HitModelItem* item = added->items + added->itemCount;

    while (item > added->items)
    {
        item--;
        item->data = (u32*)file + (u32)item->data / 4;
    }
    return added;
}

HitModelTable::HitModelTable() { D_800CA5B4 = this; }
