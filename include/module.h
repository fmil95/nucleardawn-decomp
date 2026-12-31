#ifndef MODULE_H
#define MODULE_H

#include "game.h"
#include <stdio.h>

/* Module shared by the objects that use it */
template <class type>
class PSxModule
{
public:
    s32 refCount;

    static PSxModule<type>* Unregist(PSxModule<type>* module);
};

template <class type>
PSxModule<type>* PSxModule<type>::Unregist(PSxModule<type>* module)
{
    static const char* name = "PSxModule< type >* PSxModule< type >::Unregist( PSxModule< type >* )";

    if (module->refCount != 0)
    {
        printf("Error in funciton '%s'\n", name);
        printf("This module is referred.\n");
    }
    return module;
}

#endif /* MODULE_H */
