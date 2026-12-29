#ifndef DEBUG_PRINT_H
#define DEBUG_PRINT_H

/* Debug output that was compiled out */
inline void DebugPrintColor(s32 mask, s32 color, const char* format, ...) {}
inline void DebugPrint(s32 mask, const char* format, ...) {}

#endif /* DEBUG_PRINT_H */
