#pragma implementation "model.h"

#include "gte_matrix.h"
#include "main/model.h"

/* Matrices of the parents whose children are not done yet */
struct MatrixEntry
{
    s32 count; /* children that are left */
    MATRIX matrix;
};

#define SCRATCH ((MatrixEntry*)PSX_SPAD(0x1F800000))

extern "C" void func_8004DF6C(MATRIX* view, Vec3 pos);

inline Model* GetNext(Model* model) { return GetOwner((ModelLink*)model->link.node.prev); }

/* The one after all its children */
inline Model* SkipChildren(Model* model)
{
    ModelLink* link = (ModelLink*)model->link.node.func_80044534();

    return link != NULL ? GetOwner(link) : NULL;
}

inline void Release(RefObj* object)
{
    if (object != NULL && --object->refCount == 0)
    {
        delete object;
    }
}

inline void PlaceAt(MATRIX* view, Vec3* p) { func_8004DF6C(view, *p); }

Model* func_8004ECC4(Model* model, MATRIX* view)
{
    gte_SetRotMatrix(view);
    gte_SetTransMatrix(view);
    gte_ReadRotMatrix(&model->unk0C);

    s32 left = model->link.node.count - 1;
    if (left < 0)
    {
        return GetNext(model);
    }
    MatrixEntry* entry = SCRATCH;
    entry->count = left;
    gte_ReadRotMatrix(&entry->matrix);
    Model* node = GetNext(model);
    do
    {
        s32 count = -1;
        if (node->unk08 & 1)
        {
            if (GetParent(node) == model)
            {
                PlaceAt(view, (Vec3*)node->local.t);
#ifdef PLATFORM_PC
                psx_exact_moved_tr(node->local.t);
#endif
                func_8002FBF8(&node->local);
            }
            else
            {
                MultTranslation(node->local.t);
                MultRotation(&node->local);
            }
            gte_ReadRotMatrix(&node->unk0C);
            count = node->link.node.count - 1;
            node = GetNext(node);
        }
        else
        {
            node = SkipChildren(node);
        }
        left += count;
        if (count >= 0)
        {
            if (count > 0)
            {
                entry++;
                entry->count = count;
                gte_ReadRotMatrix(&entry->matrix);
            }
        }
        else
        {
            if (left < 0)
            {
                break;
            }
            while (entry->count <= 0)
            {
                entry--;
            }
            entry->count--;
            gte_SetRotMatrix(&entry->matrix);
            gte_SetTransMatrix(&entry->matrix);
        }
    } while (1);
    return node;
}

void Model::func_8004F0E0(MATRIX* out, Model* base)
{
    if (base == this)
    {
        ((Matrix*)out)->Copy(&base->local);
    }
    else
    {
        MATRIX** entry = (MATRIX**)PSX_SPAD(0x1F800000);
        MATRIX** first = entry;
        Model* model = this;

        do
        {
            *entry++ = &model->local;
            model = GetParent(model);
        } while (model != NULL && model != base);
        entry -= 2;
        MATRIX* last = entry[1];
        MATRIX* m0 = entry[0];
        gte_SetRotMatrix(last);
        gte_SetTransMatrix(last);
        GteMatrix::func_8004F4D0(m0);
        while (entry > first)
        {
            entry--;
            MATRIX* m = *entry;
            GteMatrix::func_8004F498((Vec3*)m->t);
            func_8002FBF8(m);
        }
        gte_ReadRotMatrix(out);
    }
}

void Model::func_8004F26C()
{
    Model* parent = GetParent(this);

    if (parent != NULL)
    {
        link.node.func_80044420();
        Release(parent);
    }
}

s32 Model::func_8004F2E0(Model* newParent)
{
    Model* parent = GetParent(this);

    if (parent != newParent)
    {
        if (link.node.func_80044488(&newParent->link.node) == NULL)
        {
            return 0;
        }
        newParent->refCount++;
        Release(parent);
    }
    return 1;
}

Model::~Model() { func_8004F26C(); }

Model::Model() : link(this)
{
    unk0C.Identity();
    local.Identity();
    unk08 = 1;
}

void GteMatrix::func_8004F498(const Vec3* v) { MultTranslation(v); }

void GteMatrix::func_8004F4D0(MATRIX* m)
{
    func_8004F53C((Vec3*)m->t);
    func_8002FBF8(m);
}
