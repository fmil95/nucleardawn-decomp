#ifndef SCRATCH_STACK_H
#define SCRATCH_STACK_H

/* Moves the stack to the fast memory of the CPU while a function runs */

#define SCRATCH_END PSX_SPAD(0x1F8003FC)

#ifdef PLATFORM_PC
/* That was only for speed */
#define SetScratchStack(end) ((void)0)
#define ResetScratchStack() ((void)0)
#else
#define SetScratchStack(end) __asm__ volatile( \
    "addu $8, %0, $0;" \
    "sw $29, 0($8);" \
    "addiu $8, $8, -24;" \
    "addu $29, $8, $0" \
    : : "r"(end) : "$8", "memory")
#define ResetScratchStack() __asm__ volatile( \
    "addiu $29, $29, 24\n" \
    "\tlw $sp, 0($sp)" \
    : : : "memory")

#endif /* PLATFORM_PC */

#endif /* SCRATCH_STACK_H */
