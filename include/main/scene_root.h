#ifndef MAIN_SCENE_ROOT_H
#define MAIN_SCENE_ROOT_H

#pragma interface

#include "game.h"
#include "main/collider.h"

extern Task* D_800CA374; /* parent of the effects */

/* What the camera looks at, for the search of the walls */
class CameraBody : public ColliderBase
{
public:
    CameraBody(Vec3* pos) { ColliderBase::SetPos(pos); }
    virtual s32 GetType() { return 13; } /* func_80067C60 */
};

/* Parent of the things of a scene */
class SceneRoot : public Task
{
public:
    s32 result; /* not 0: it ends */

    SceneRoot(Task* parent) : Task(parent, 0, eEnabled)
    {
        D_800CA374 = this;
        result = 0;
    }
    virtual s32 Update() { return result; }          /* func_80067BC4 */
    virtual ~SceneRoot() { D_800CA374 = NULL; } /* func_80067BD0 */
};

#endif /* MAIN_SCENE_ROOT_H */
