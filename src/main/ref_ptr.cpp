#include "game.h"

void RefPtr<RefObj>::Assign(RefObj* p) {
    Clear();
    if (p != NULL) {
        ptr = p;
        p->refCount++;
    }
}
