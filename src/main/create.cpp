#include "main/create.h"
#include "main/alarm_screen.h"
#include "main/poison_screen.h"

extern "C" Task* func_800E4D88(Task* parent, u32 id, s32 flag, s32 unused); /* shade of gl_09 */

/* In the overlays of the stages */
extern "C" Task* func_800D8CE8(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800D8CF0(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DB214(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DBBD0(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DBE28(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DBE78(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DBF0C(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DC270(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DC32C(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DC9C8(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DCB64(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DD240(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DD7E4(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DDBB4(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DDBE4(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DDED0(Task*, u32, s32, s32, s32, s32);
extern "C" Task* func_800DF318(Task*, u32, s32, s32, s32, s32);

CreateFunction D_800CE168[51] = {
    NULL,
    func_800DDBE4,
    func_800DDBE4,
    func_800DF318,
    func_800DD240,
    func_800DD240,
    func_800DF318,
    NULL,
    func_800DC9C8,
    func_800DC9C8,
    func_800DD7E4,
    func_800DD7E4,
    func_800DBF0C,
    func_800DBF0C,
    func_800DDBB4,
    func_800DDBB4,
    func_800DC32C,
    func_800DC32C,
    func_800DC32C,
    func_800DC32C,
    func_800DBBD0,
    func_800DBBD0,
    func_800DB214,
    func_800DB214,
    NULL,
    func_800DC270,
    func_800DC270,
    func_800DBE78,
    func_800DBE78,
    func_800DBE78,
    func_800DBE78,
    func_800DBE78,
    func_800DBE78,
    func_800DBE78,
    func_800DBE78,
    NULL,
    NULL,
    func_800DCB64,
    func_800DCB64,
    func_800DBE28,
    func_800DBE28,
    func_800D8CE8,
    NULL,
    func_800D8CF0,
    NULL,
    func_800DDED0,
    func_800DDED0,
    func_800DDED0,
    func_800DDED0,
    func_800DDED0,
    NULL,
};

void DebugPrint(s32 color, const char* format, ...);

Task* func_800932FC(Task* parent, u32 id, s32 kind, s32 no, s32 value, s32 flag)
{
    CreateFunction create = D_800CE168[no];

    if (create != NULL)
    {
        Task* task = create(parent, id, kind, no, value, flag);

        if (task != NULL)
        {
            return task;
        }
    }
    return func_800933A0(parent, id, kind, no, value, flag);
}

Task* func_800933A0(Task* parent, u32 id, s32 kind, s32 no, s32 value, s32 flag)
{
    Task* task = NULL;

    switch (kind)
    {
    case 0xFFFF0A00:
        task = func_800B9A14(parent, id, flag);
        break;
    case 0xFFFF0B00:
        task = func_800B5A94(parent, id, flag, 0);
        break;
    case 0xFFFF0C00:
        task = func_800E4D88(parent, id, flag, 0);
        break;
    case 0xFFFF0A01:
        task = func_800B5A94(parent, id, flag, 1);
        break;
    case 0xFFFF3300:
        task = func_800B5A94(parent, id, flag, 3);
        break;
    default:
        DebugPrint(32, "(Yama:err)An object without designation %08lx called.", kind);
        break;
    }
    return task;
}

inline void DebugPrint(s32 color, const char* format, ...) {}
