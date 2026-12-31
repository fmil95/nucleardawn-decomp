#ifndef HEAP_OBJ_H
#define HEAP_OBJ_H

/* Object that lives on the heap */

#include "game.h"

class HeapObj
{
public:
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
};

#endif /* HEAP_OBJ_H */
