#ifndef GL_28_MODULE_H
#define GL_28_MODULE_H

#include "game.h"
#include <stdio.h>

/* A place of a stage */
struct Place
{
    s16 x, y, z;
    s16 unk06;
    s32 angle;
    s32 no; /* -1: end */
};

/* Resources that belong to a stage; the lists end with 0 */
struct StageDef
{
    const u32* models;
    const u32* textures;
    const Place* places;
    s32 id;
    s32 unk10;
};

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
    static const char* name2 = "PSxModule< type >* PSxModule< type >::Unregist( PSxModule< type >* )";

    if (module->refCount != 0)
    {
        printf("Error in funciton '%s'\n", name);
        printf("This module is referred.\n");
    }
    return module;
}

class StageModule : public PSxModule<StageDef>
{
public:
    void Release() { Unregist(this); }
};

#endif /* GL_28_MODULE_H */
