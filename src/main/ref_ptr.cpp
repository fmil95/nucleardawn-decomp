#include "game.h"
#include "main/ref_ptr.h"

void RefPtr<RefObj>::Assign(RefObj* p)
{
    Clear();
    if (p != NULL)
    {
        ptr = p;
        p->refCount++;
    }
}
