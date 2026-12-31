#ifndef PAN_TABLE_H
#define PAN_TABLE_H

#pragma interface

#include "game.h"
#include "main/z_table.h"

/* Draws a list of objects. The files that use it see it as an OrderTable: scene.h */
class PanTable : public ZTable
{
public:
    Link objects; /* of DrawObj */

    PanTable(s32 newPriority, s32 newSize, s32 newCount, s32 newMin, s32 newMax);
    virtual ~PanTable();
    void func_80046B84();
};

#endif /* PAN_TABLE_H */
