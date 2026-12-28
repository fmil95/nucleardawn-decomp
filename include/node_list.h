#ifndef NODE_LIST_H
#define NODE_LIST_H

/* Separate from game.h because it instantiates List<Link>::Add in every file
 * that includes it. */

#include "game.h"

inline void AddNode(Link* node) { D_800C8004->nodes.Add(node); }

#endif /* NODE_LIST_H */
