#include "game.h"
#include "main/ref_ptr.h"

#ifdef PLATFORM_PC
template <>
#endif
void RefPtr<RefObj>::Assign(RefObj* p)
{
    Clear();
    if (p != NULL)
    {
        ptr = p;
        p->refCount++;
    }
}
