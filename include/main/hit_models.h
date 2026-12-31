#ifndef MAIN_HIT_MODELS_H
#define MAIN_HIT_MODELS_H

#include "main/hit_files.h"

/* Reference to a collision model */
class HitModelRef : public ResourceRef<HitModelItem>
{
public:
    HitModelRef();
    ~HitModelRef();
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
};

extern HitModelTable* D_800CA5B4;

#endif /* MAIN_HIT_MODELS_H */
