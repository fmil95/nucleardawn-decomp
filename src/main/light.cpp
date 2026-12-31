#include "game.h"

/* Its place in the file depends on where it is defined */
inline void RefPtr<RefObj>::Release()
{
    if (ptr != NULL)
    {
        if (--ptr->refCount == 0)
        {
            delete ptr;
        }
        ptr = NULL;
    }
}

#include "main/light.h"

/* What the lights write */
struct LightTable
{
    Matrix matrix;
    LightEntry entries[1];
};

#define SCRATCH ((LightTable*)PSX_SPAD(0x1F800000))

LightEntry* GlowNode::Shine(LightEntry* entry, const MATRIX* m)
{
    Model* p = model;

    if (p != NULL)
    {
        MATRIX* from = &p->unk0C;
        s32 x = from->t[0] - m->t[0];
        s32 y = from->t[1] - m->t[1];
        s32 z = from->t[2] - m->t[2];
        s32 distance = (u32)(x * x + y * y + z * z) >> 12;

        if (distance < range && distance != 0)
        {
            s32 r = color.x;
            s32 g = color.y;
            s32 b = color.z;

            entry->color.Set(r - r * distance / range, g - g * distance / range, b - b * distance / range);
            s32 length = SquareRoot12(distance);
            entry->direction.Set((x << 12) / length, (y << 12) / length, (z << 12) / length);
            entry++;
        }
    }
    return entry;
}

void Lights::func_8004F6EC()
{
    LightTable* table = SCRATCH;

    for (Link* l = (Link*)link.prev; l != &link; l = (Link*)l->prev)
    {
        if (((ModelNode*)l->owner)->flags & 1)
        {
            LightEntry* entry = table->entries;
            LightEntry* end = entry;
            LightEntry* first = entry;

            table->matrix.Copy(&((Model*)((ModelNode*)l->owner)->model)->unk0C);
            for (Link* p = (Link*)points.prev; p != &points; p = (Link*)p->prev)
            {
                Light* light = (Light*)p->owner;

                if (light->flags & 1)
                {
                    end = light->Shine(entry, &table->matrix);
                    if (entry != end)
                    {
                        s32 r = entry->color.vx;
                        s32 g = entry->color.vy;
                        s32 b = entry->color.vz;
                        s32 side = 0x1000 - entry->direction.vz;

                        if (side < 0x200)
                        {
                            r = r * side / 0x200;
                            g = g * side / 0x200;
                            b = b * side / 0x200;
                        }
                        entry->brightness = r * 1229 + g * 2016 + b * 451;
                        entry->color.Set(r, g, b);
                        entry = end;
                    }
                }
            }
            s32 n = end - first;
            ModelNode* node = (ModelNode*)l->owner;
            if (n < 4)
            {
                n = 3 - n;
                while (n != 0)
                {
                    n--;
                    node->colors.Set(2 - n, 0, 0, 0);
                    node->directions.Clear(2 - n);
                }
                for (; first < end; first++, n++)
                {
                    node->colors.Set(n, first->color.vx, first->color.vy, first->color.vz);
                    node->directions.Set(n, &first->direction);
                }
            }
            else
            {
                /* the three brightest */
                n = 3;
                do
                {
                    n--;
                    LightEntry* best = first;
                    for (entry = first + 1; entry < end; entry++)
                    {
                        if (best->brightness < entry->brightness)
                        {
                            best = entry;
                        }
                    }
                    node->colors.Set(n, best->color.vx, best->color.vy, best->color.vz);
                    node->directions.Set(n, &best->direction);
                    best->brightness = 0;
                } while (n > 0);
            }
            node->ambient.Set(ambient.vx, ambient.vy, ambient.vz);
        }
    }
}

inline Link::Link()
{
    prev = this;
    next = this;
    owner = NULL;
}

Lights::Lights() {}

ModelNode::ModelNode() : link(this) {}

GlowNode::GlowNode() { range = 0x1000; }

LightEntry* SunNode::Shine(LightEntry* entry, const MATRIX* m)
{
    Model* p = model;

    if (p != NULL)
    {
        MATRIX* from = &p->unk0C;

        entry->direction.SetAngles(-from->m[0][2], -from->m[1][2], -from->m[2][2]);
        ((s32*)&entry->color)[0] = ((s32*)&color)[0];
        ((s32*)&entry->color)[1] = ((s32*)&color)[1];
        entry++;
    }
    return entry;
}

SunNode::SunNode() {}
