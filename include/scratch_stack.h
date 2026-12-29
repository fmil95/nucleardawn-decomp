#ifndef SCRATCH_STACK_H
#define SCRATCH_STACK_H

/* Moves the stack to the fast memory of the CPU while a function runs */

#define SCRATCH_END 0x1F8003FC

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

#endif /* SCRATCH_STACK_H */
