#include "main/skeleton.h"
#include "main/startup.h"
#include "node_list.h"
#include "gte_matrix.h"
#include "main/gte_turn.h"

#define SCRATCH_MATRIX ((MATRIX*)PSX_SPAD(0x1F8003DC))


inline void operator+=(Vec3& a, const Vec3& b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}

void BoneMotion::func_800515A8(s32 isLoop)
{
    if (posTime != 0)
    {
        if (++posFrame >= posTime)
        {
            if (++posKey >= track->posCount)
            {
                if (isLoop)
                {
                    posKey = 0;
                    pos.x = track->x;
                    pos.y = track->y;
                    pos.z = track->z;
                }
                else
                {
                    posTime = 0;
                }
            }
            else
            {
                pos += posStep;
            }
            if (track->posCount != 0 && posTime != 0)
            {
                posTime = track->keys[posKey].time;
            }
            else
            {
                posTime = 0;
            }
            posStep.x = track->keys[posKey].x;
            posStep.y = track->keys[posKey].y;
            posStep.z = track->keys[posKey].z;
            posFrame = 0;
        }
        if (posTime != 0)
        {
            bone->pos.x = pos.x + posStep.x * posFrame / posTime;
            bone->pos.y = pos.y + posStep.y * posFrame / posTime;
            bone->pos.z = pos.z + posStep.z * posFrame / posTime;
        }
        else
        {
            bone->pos.x = pos.x;
            bone->pos.y = pos.y;
            bone->pos.z = pos.z;
        }
    }
    if (rotTime != 0)
    {
        if (++rotFrame >= rotTime)
        {
            if (++rotKey >= track->rotCount)
            {
                if (isLoop)
                {
                    rotKey = 0;
                    rot.x = track->rx;
                    rot.y = track->ry;
                    rot.z = track->rz;
                }
                else
                {
                    rotTime = 0;
                }
            }
            else
            {
                rot += rotStep;
            }
            if (track->rotCount != 0 && rotTime != 0)
            {
                rotTime = track->keys[track->posCount + rotKey].time;
            }
            else
            {
                rotTime = 0;
            }
            rotStep.x = track->keys[track->posCount + rotKey].x * 8;
            rotStep.y = track->keys[track->posCount + rotKey].y * 8;
            rotStep.z = track->keys[track->posCount + rotKey].z * 8;
            rotFrame = 0;
        }
        if (rotTime != 0)
        {
            bone->rot.vx = rot.x + rotStep.x * rotFrame / rotTime;
            bone->rot.vy = rot.y + rotStep.y * rotFrame / rotTime;
            bone->rot.vz = rot.z + rotStep.z * rotFrame / rotTime;
        }
        else
        {
            bone->rot.vx = rot.x;
            bone->rot.vy = rot.y;
            bone->rot.vz = rot.z;
        }
    }
}

void BoneMotion::func_80051A78(MotionTrack* newTrack, s32 blend)
{
s32 z, y, x, t, f;

    track = newTrack;
    if (blend == 0)
    {
        posKey = 0;
        posFrame = 0;
        pos.x = track->x;
        pos.y = track->y;
        pos.z = track->z;
        if (track->posCount != 0)
        {
            posTime = track->keys[0].time;
            posStep.x = track->keys[0].x;
            posStep.y = track->keys[0].y;
            posStep.z = track->keys[0].z;
        }
        else
        {
            posTime = 0;
        }
        rotKey = 0;
        rotFrame = 0;
        rot.x = track->rx;
        rot.y = track->ry;
        rot.z = track->rz;
        if (track->rotCount != 0)
        {
            rotTime = track->keys[track->posCount].time;
            rotStep.x = track->keys[track->posCount].x * 8;
            rotStep.y = track->keys[track->posCount].y * 8;
            rotStep.z = track->keys[track->posCount].z * 8;
        }
        else
        {
            rotTime = 0;
        }
    }
    else
    {
        if (posTime != 0)
        {
            pos.x += posStep.x * posFrame / posTime;
            pos.y += posStep.y * posFrame / posTime;
            pos.z += posStep.z * posFrame / posTime;
        }
        posKey = 0xFFFF;
        posFrame = 0;
        posTime = blend;
        posStep.x = track->x - pos.x;
        posStep.y = track->y - pos.y;
        posStep.z = track->z - pos.z;
        if (rotTime != 0)
        {
            rot.x += rotStep.x * rotFrame / rotTime;
            rot.y += rotStep.y * rotFrame / rotTime;
            rot.z += rotStep.z * rotFrame / rotTime;
        }
        rotKey = 0xFFFF;
        rotFrame = 0;
        rotTime = blend;
        rotStep.x = track->rx - (rot.x & 0xFFF);
        rotStep.y = track->ry - (rot.y & 0xFFF);
        rotStep.z = track->rz - (rot.z & 0xFFF);
        if (rotStep.x > 0x800)
        {
            rotStep.x -= 0x1000;
        }
        if (rotStep.y > 0x800)
        {
            rotStep.y -= 0x1000;
        }
        if (rotStep.z > 0x800)
        {
            rotStep.z -= 0x1000;
        }
        if (rotStep.x < -0x800)
        {
            rotStep.x += 0x1000;
        }
        if (rotStep.y < -0x800)
        {
            rotStep.y += 0x1000;
        }
        if (rotStep.z < -0x800)
        {
            rotStep.z += 0x1000;
        }
    }
    bone->pos.x = pos.x;
    bone->pos.y = pos.y;
    bone->pos.z = pos.z;
    bone->rot.vx = rot.x;
    bone->rot.vy = rot.y;
    bone->rot.vz = rot.z;
}

s32 Skeleton::func_80051E88(s32 n)
{
    u32* entry = table + n;
    u32 offset = entry[1];

    if (offset == 0)
    {
        return -1;
    }
    return ((Motion*)(offset + data))->length;
}

void Skeleton::func_80051EC4()
{
    for (s32 i = 0; i < list.GetCount(); i++)
    {
        motions[i].func_800515A8(isLoop);
    }
    if (++frame > length)
    {
        frame = 0;
    }
}

void Skeleton::func_80051F48(s32 n, s32 blend)
{
    no = n;
    u32* entry = table + n;
    u32 offset = entry[1];
    if (offset == 0)
    {
        offset = table[1];
    }
    Motion* motion = (Motion*)(offset += data);
    length = motion->length;
    frame = -blend;
    for (s32 i = 0; i < list.GetCount(); i++)
    {
        motions[i].func_80051A78((MotionTrack*)(data + motion->tracks[i]), blend);
    }
}

void Skeleton::func_80052010(s32* file)
{
    data = (u32)file;
    table = (u32*)(file + 1);
    motions = new BoneMotion[list.count];
    for (s32 i = 0; i < list.GetCount(); i++)
    {
        motions[i].bone = list.At(i);
    }
    func_80051F48(0, 0);
}

s32 Skeleton::func_800520D4(s32 motionId, s32 modelId)
{
    if (D_800C9444 == NULL)
    {
        return 1;
    }
    s32* file = GetFile(D_800C9444, motionId);
    if (list.func_80052B80(modelId))
    {
        return 1;
    }
    if (file != NULL)
    {
        func_80052010(file);
        return 0;
    }
    return 1;
}

Skeleton::~Skeleton()
{
    if (motions != NULL)
    {
        delete[] motions;
    }
}

Skeleton::Skeleton()
{
    no = 0;
    frame = 0;
    length = 0;
    motions = NULL;
    isLoop = 1;
}

BoneList::~BoneList()
{
    if (bones != NULL)
    {
        delete[] bones;
    }
}

void BoneList::func_800522E4(s32 n)
{
    count = n;
    bones = new Bone[n];
}

void BoneList::func_80052420(s32* data)
{
    data++;
    file = (BoneFile*)data;
    count = file->count;
    func_800522E4(count);
    Ref<ModelNode> node;
    node.Create();
    for (s32 i = 0; i < GetCount(); i++)
    {
        Bone* bone = At(i);
        s32 no = file->bones[i].no - 1;
        bone->id = file->bones[i].file << 16 | no;
        s32 parent = file->bones[i].parent;
        if (parent > 0)
        {
            bone->parent = At(parent - 1);
        }
        else
        {
            At(i)->state |= 1;
        }
        if (no == -1)
        {
            At(i)->state |= 0x80;
        }
        bone->pos.x = file->bones[i].x;
        bone->pos.y = file->bones[i].y;
        bone->pos.z = file->bones[i].z;
        bone->rot.vx = file->bones[i].rx;
        bone->rot.vy = file->bones[i].ry;
        bone->rot.vz = file->bones[i].rz;
        SetModel(i, bone->id);
        bone->model->func_8004F2E0(D_800C8004->camera);
        bone->DrawObj::model = bone->model;
        bone->node = node;
#ifdef PLATFORM_PC
        bone->flags |= DrawObj::eBody;
#endif
        bone->AddTo(&D_800C8004->objects);
    }
    node->model = At(0)->model;
    AddNode(&node->link);
    func_800526E4(NULL);
    func_80052B18();
}

void BoneList::func_800526E4(MATRIX* base)
{
    for (s32 i = 0; i < GetCount(); i++)
    {
        if (At(i)->state & 1)
        {
            continue;
        }
        if (At(i)->parent != NULL)
        {
            Matrix* m = &At(i)->parent->model->local;
            gte_SetRotMatrix(m);
            gte_SetTransMatrix(m);
        }
        else if (base == NULL)
        {
            gte_ldIdentity();
        }
        else
        {
            gte_SetRotMatrix(base);
            gte_SetTransMatrix(base);
        }
        Bone* bone = At(i);
        if (!(bone->state & 2))
        {
            MultTranslation(&bone->pos);
            SVec* rot = &bone->rot;
            func_80030670(rot->vx, rot->vy, rot->vz, SCRATCH_MATRIX);
            gte_SetRotMatrix(SCRATCH_MATRIX);
        }
        Matrix* m = &At(i)->model->local;
        gte_ReadRotMatrix(m);
    }
}

void BoneList::func_80052934(s32 newFile)
{
    for (s32 i = 0; i < GetCount(); i++)
    {
        s32 id = At(i)->id;
        if (id != -1)
        {
            id = newFile << 16 | (id & 0xFFFF);
            SetModel(i, id);
        }
    }
}

void BoneList::func_80052A14(Model* parent)
{
    for (s32 i = 0; i < GetCount(); i++)
    {
        At(i)->model->func_8004F2E0(parent);
    }
}

void BoneList::func_80052A8C(s32 pri, s32 isShown)
{
    for (s32 i = 0; i < GetCount(); i++)
    {
        Bone* bone = At(i);
        if (!(bone->state & 0x80) && isShown == 1)
        {
            bone->unk1C = bone->pri + pri;
            bone->Show();
        }
        else
        {
            bone->Hide();
        }
    }
}

void BoneList::func_80052B18()
{
    for (s32 i = 0; i < GetCount(); i++)
    {
        Bone* bone = &bones[i];
        if (bone->parent != NULL)
        {
            bone->pri = bone->parent->pri + bone->priOffset;
        }
        else
        {
            bone->pri = 0;
        }
    }
}

s32 BoneList::func_80052B80(s32 id)
{
    if (D_800C9448 == NULL)
    {
        return 1;
    }
    s32* data = GetFile(D_800C9448, id);
    if (data != NULL)
    {
        func_80052420(data);
        return 0;
    }
    return 1;
}

inline BoneList::BoneList()
{
    count = 0;
    bones = NULL;
}
