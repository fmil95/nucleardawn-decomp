#ifndef RESOURCE_LIST_H
#define RESOURCE_LIST_H

/* Files of textures and models that are in memory. An id has the number of the file in the upper half and
 * the number of the info in the lower one. */

#include "main/link.h"

/* A file; the head of the list is an empty one */
template <class T>
class ResourceList : public LinkBase
{
public:
    u32 id;
    u16 useCount; /* references */
    u16 itemCount;
    T* items; /* until it is added: number of words from the start */

    ResourceList();
    ResourceList<T>* Find(u32 findId);
    ResourceList<T>* FindOwner(const T* info);
    ResourceList<T>* Add(ResourceList<T>* file);      /* NULL: there is one with the same id */
    ResourceList<T>* Remove(ResourceList<T>* file);   /* NULL: it isn't there */
    ResourceList<T>* RemoveId(u32 removeId);
};

/* Reference to an info */
template <class T>
class ResourceRef
{
public:
    T* info;

    ResourceRef();
    ResourceList<T>* Set(ResourceList<T>* list, u32 id);
    ResourceList<T>* Release(ResourceList<T>* list);
};

#endif /* RESOURCE_LIST_H */
