#ifndef MAIN_LINK_H
#define MAIN_LINK_H

#pragma interface

/* Circular list */
class LinkBase
{
public:
    LinkBase* prev;
    LinkBase* next;

    LinkBase* func_80044F78(LinkBase* list); /* insert this whole list */
    LinkBase* func_80044FE8(LinkBase* link); /* insert after this one */
    LinkBase* func_8004504C(LinkBase* link); /* insert before this one */
    void func_800450AC();            /* unlink */
    LinkBase* func_800450E8(LinkBase* link); /* find */
};

#endif /* MAIN_LINK_H */
