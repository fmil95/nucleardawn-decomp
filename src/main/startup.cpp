#include "main/startup.h"

/* Debug print, removed from the final version */
inline void func_8003D194(s32 level, const char* format, ...) {}

s32 func_8003D0D8(Task* program)
{
    func_8003D194(4, "Ho_Init Start\n");
    func_8003D194(4, "..IndexMan Init");
    D_800C9444 = new FileIndex(16);
    D_800C9448 = new FileIndex(16);
    D_800C944C = new FileIndex(16);
    D_800C9F1C = new FileIndex(16);
    func_80058C04();
    func_8003D194(4, "Ho_Init End\n");
    return 0;
}
