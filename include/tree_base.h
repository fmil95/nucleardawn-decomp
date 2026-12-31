#ifndef TREE_BASE_H
#define TREE_BASE_H

#include "main/link.h"

extern "C" void free3(void* ptr);

/* What the nodes of both kinds of trees share */
class TreeBase : public LinkBase
{
public:
#ifdef TREE_LIBRARY /* only the file of the trees knows it */
    void operator delete(void* ptr);
#endif
};

#endif /* TREE_BASE_H */
