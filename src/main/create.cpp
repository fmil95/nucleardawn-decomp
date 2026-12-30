#include "create.h"
#include "alarm_screen.h"
#include "poison_screen.h"

extern "C" Task* func_800E4D88(Task* parent, u32 id, s32 flag, s32 unused); /* shade of gl_09 */

void DebugPrint(s32 color, const char* format, ...);

Task* func_800932FC(Task* parent, u32 id, s32 kind, s32 no, s32 value, s32 flag) {
    CreateFunction create = D_800CE168[no];

    if (create != NULL) {
        Task* task = create(parent, id, kind, no, value, flag);

        if (task != NULL) {
            return task;
        }
    }
    return func_800933A0(parent, id, kind, no, value, flag);
}

Task* func_800933A0(Task* parent, u32 id, s32 kind, s32 no, s32 value, s32 flag) {
    Task* task = NULL;

    switch (kind) {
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
