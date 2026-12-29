#ifndef NEW_H
#define NEW_H

#include "game.h"

/* The game allocates with its own functions. Included by the files that create objects
 * whose class does not have its own operator new. */

inline void* operator new(size_t size) { return malloc3(size); }

#endif /* NEW_H */
