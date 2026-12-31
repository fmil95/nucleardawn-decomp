#pragma implementation "matrix_stack.h"

#include "main/matrix_stack.h"
#include "gte_ext.h"
#include <inline_c.h>

MatrixStack* D_800C7660 = NULL;

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

void MatrixStack::func_80030EFC()
{
    MATRIX* m = --top;

    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
}

void MatrixStack::func_80030F54()
{
    MATRIX* m = top;

    gte_ReadRot(m);
    gte_ReadTrans(m);
    top++;
}

MatrixStack::~MatrixStack()
{
    D_800C7660 = NULL;
    if (base != NULL)
    {
        free3(base);
    }
}

MatrixStack::MatrixStack(s32 newSize)
{
    base = (MATRIX*)malloc3(newSize * sizeof(MATRIX));
    size = newSize;
    top = base;
    D_800C7660 = this;
}
