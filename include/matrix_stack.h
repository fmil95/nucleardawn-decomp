#ifndef MATRIX_STACK_H
#define MATRIX_STACK_H

#include "game.h"

/* Stack of matrices of the GTE */
class MatrixStack {
public:
    s32 size;
    MATRIX* top;
    MATRIX* base;

    MatrixStack(s32 newSize);
    ~MatrixStack();
    void* operator new(size_t size) { return malloc3(size); }
    void func_80030F54(); /* push */
    void func_80030EFC(); /* pop */
};

extern MatrixStack* D_800C7660;

#endif /* MATRIX_STACK_H */
