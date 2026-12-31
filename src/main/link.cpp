#pragma implementation "link.h"
#include "common.h"
#include "main/link.h"

inline LinkBase* LinkBase::func_800450E8(LinkBase* link)
{
    LinkBase* p = this;

    do
    {
        if (p == link)
        {
            return p;
        }
        p = p->prev;
    } while (p != this);
    return NULL;
}

inline void LinkBase::func_800450AC()
{
    if (next != this)
    {
        next->prev = prev;
        prev->next = next;
        next = this;
        prev = this;
    }
}

LinkBase* LinkBase::func_80044F78(LinkBase* list)
{
    if (list == NULL)
    {
        return NULL;
    }
    if (list->func_800450E8(this) == NULL)
    {
        list->next->prev = prev;
        prev->next = list->next;
        list->next = this;
        prev = list;
    }
    else
    {
        return NULL;
    }
}

LinkBase* LinkBase::func_80044FE8(LinkBase* link)
{
    if (link != NULL)
    {
        link->func_800450AC();
        link->prev = this;
        link->next = next;
        next->prev = link;
        next = link;
    }
    return link;
}

LinkBase* LinkBase::func_8004504C(LinkBase* link)
{
    if (link != NULL)
    {
        link->func_800450AC();
        link->prev = prev;
        link->next = this;
        prev->next = link;
        prev = link;
    }
    return link;
}

/* Not matching yet (tools/nonmatching.py) */
extern "C"
{
INCLUDE_ASM("../asm/main/nonmatchings/main/link", func_80044F78__8LinkBaseP8LinkBase);
}
