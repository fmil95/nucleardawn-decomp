#ifndef MAIN_DEBUG_PRINTER_H
#define MAIN_DEBUG_PRINTER_H

/* Included by game.h */

#pragma interface

/* Writes texts with the small font */
class DebugPrinter
{
public:
    s32 isOff; /* only the texts with mask 0 are written */
    s32 mask;
    s32 x;
    s32 y;
    u32 color;
    OrderTable* table;
    DebugPrinter* previous;
    s32 unk1C;
    s32 hasPriority; /* the next ones are used */
    OrderTable* priorityTable;
    s32 priority;

    DebugPrinter(OrderTable* newTable);
    ~DebugPrinter();
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    void func_8003899C(s32 textMask, s32 textX, s32 textY, u32 textColor, const char* format, ...);
    void func_80038BC8(s32 textMask, s32 textColor, const char* format, ...);
    void func_80038DF4(s32 textMask, const char* format, ...);
    s8* func_80039024(s8* text, const s8* format, void* args); /* format a text */
    void func_800397BC(); /* to the top left */
    void func_800397D0(OrderTable* newTable, s32 newPriority);
    void func_800397E4(OrderTable* newTable); /* change the table */
};

extern DebugPrinter* D_800C8014;

#endif /* MAIN_DEBUG_PRINTER_H */
