#pragma implementation "draw_node.h"

#include "main/draw_node.h"
#ifdef PLATFORM_PC
#include "main/system.h"
#include "main/screen.h"
#endif

DrawNode* D_800C7658 = NULL;

inline void operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}

DrawNode::DrawNode(u32 newPriority)
{
    prev = this;
    next = this;
    priority = newPriority;
    flags = eVisible;
    if (D_800C7658 == NULL)
    {
        D_800C7658 = this;
    }
    else
    {
        if (D_800C7658->flags & eBuffer)
        {
            flags = eVisible | eBuffer;
        }

        DrawNode* first = D_800C7658;

        if (first->priority < newPriority)
        {
            first->func_80044FE8(this);
            D_800C7658 = this;
        }
        else
        {
            DrawNode* node = (DrawNode*)first->prev;

            do
            {
                if (node->priority < newPriority)
                {
                    goto found;
                }
                node = (DrawNode*)node->prev;
            } while (node != first);
        found:
            node->func_80044FE8(this);
        }
    }
}

extern "C" void func_8002EF44()
{
    DrawNode* node = D_800C7658;
    DrawNode* first = node;

#ifdef PLATFORM_PC
    /* one more picture between two steps when there are 30 of them a second */
    int isHalf = D_800C6904 != NULL && D_800C6904->delay == 1;

    psx_pictures_begin(nd_wide || (isHalf && (D_800C6904->previous != NULL || nd_turning) && !nd_movie), isHalf);
    nd_turning = 0;
#endif
    if (node != NULL)
    {
        do
        {
            u32* table = node->GetOrderTable();

            if (table != NULL && node->IsVisible())
            {
                DrawOTag((u_long*)table);
            }
            node = (DrawNode*)node->prev;
        } while (node != first);
    }
#ifdef PLATFORM_PC
    psx_pictures_end();
#endif
}

DrawNode::~DrawNode()
{
    if (D_800C7658 == this)
    {
        if (prev == this)
        {
            D_800C7658 = NULL;
        }
        else
        {
            D_800C7658 = (DrawNode*)prev;
        }
    }
    func_800450AC();
}
