#ifndef TREE_BASE_H
#define TREE_BASE_H

#include "link.h"

extern "C" void free3(void* ptr);

/* What the nodes of both kinds of trees share */
class TreeBase : public LinkBase {
public:
    void operator delete(void* ptr);
};

#endif /* TREE_BASE_H */
