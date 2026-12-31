#ifndef HIT_TABLE_H
#define HIT_TABLE_H

#include "game.h"

/* Shapes that things can be tested against; the tables are in a ring */
struct HitTable
{
    HitTable* next;
    HitTable* prev;
    u32 bank; /* upper half of the ids */
    u16 users;
    u16 count;
    void** shapes;
};

/* Finds a table by its bank, or by one of its shapes */
inline HitTable* GetBankTable(HitTable* first, u32 bank)
{
    HitTable* table = first;

    do
    {
        if (table->bank == bank)
        {
            return table;
        }
        table = table->next;
    } while (table != first);
    return NULL;
}

inline HitTable* GetShapeTable(HitTable* first, void** shape)
{
    HitTable* table = first;

    do
    {
        if (shape >= table->shapes && shape < table->shapes + table->count)
        {
            return table;
        }
        table = table->next;
    } while (table != first);
    return NULL;
}

class HitShape
{
public:
    void** ptr;

    HitShape();  /* func_8006C68C */
    ~HitShape(); /* func_8006C638 */

    HitTable* Find(HitTable* first, u32 id);
    HitTable* Free(HitTable* first);
    void Load(HitTable* first, u32 id)
    {
        if (ptr == NULL || Free(first) != NULL)
        {
            Find(first, id);
        }
    }
};

struct AreaInfo
{
    u8 unk00[0xC];
    struct AreaPlaces* floorCount;
    u8 unk10[4];
    class RouteFinder* finder;
    AreaCollider* collider;
    u8 unk1C[0x10];
    EdgeCollider** floors;
    EdgeCollider** walls;
};

extern "C"
{
extern AreaInfo* D_800CA2F4[];
extern HitTable* D_800CA5B8;
}

#endif /* HIT_TABLE_H */
