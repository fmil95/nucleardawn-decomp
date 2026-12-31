#ifndef RESOURCE_LIST_CODE_H
#define RESOURCE_LIST_CODE_H

#include "resource_list.h"

template <class T>
ResourceRef<T>::ResourceRef()
{
    info = NULL;
}

template <class T>
ResourceList<T>::ResourceList()
{
    prev = this;
    next = this;
    id = 0;
    useCount = 0;
    itemCount = 0;
    items = NULL;
}

template <class T>
inline ResourceList<T>* ResourceList<T>::Find(u32 findId)
{
    ResourceList<T>* file = this;

    do
    {
        if (file->id == findId)
        {
            return file;
        }
        file = (ResourceList<T>*)file->prev;
    } while (file != this);
    return NULL;
}

template <class T>
inline ResourceList<T>* ResourceList<T>::FindOwner(const T* info)
{
    ResourceList<T>* file = this;

    do
    {
        if (info >= file->items && info < file->items + file->itemCount)
        {
            return file;
        }
        file = (ResourceList<T>*)file->prev;
    } while (file != this);
    return NULL;
}

template <class T>
ResourceList<T>* ResourceList<T>::Add(ResourceList<T>* file)
{
    if (Find(file->id) != NULL)
    {
        return NULL;
    }
    file->prev = file;
    file->next = file;
    if ((s32)file->items >= 0)
    {
        file->items = (T*)((u32*)file + (s32)file->items);
    }
    return (ResourceList<T>*)func_8004504C(file);
}

template <class T>
inline ResourceList<T>* ResourceList<T>::Remove(ResourceList<T>* file)
{
    if (func_800450E8(file) != NULL)
    {
        file->func_800450AC();
        file->prev = NULL;
        file->next = NULL;
        return file;
    }
    return NULL;
}

template <class T>
ResourceList<T>* ResourceList<T>::RemoveId(u32 removeId)
{
    ResourceList<T>* file = Find(removeId);

    return file != NULL ? file->Remove(file) : NULL;
}

template <class T>
ResourceList<T>* ResourceRef<T>::Set(ResourceList<T>* list, u32 id)
{
    ResourceList<T>* file = list->Find(id & 0xFFFF0000);

    if (file != NULL)
    {
        id &= 0xFFFF;
        if (id < file->itemCount)
        {
            file->useCount++;
            info = &file->items[id];
            return file;
        }
    }
    return NULL;
}

template <class T>
ResourceList<T>* ResourceRef<T>::Release(ResourceList<T>* list)
{
    if (info != NULL)
    {
        ResourceList<T>* file = list->FindOwner(info);

        if (file != NULL)
        {
            file->useCount--;
            info = NULL;
            return file;
        }
    }
    return NULL;
}

#endif /* RESOURCE_LIST_CODE_H */
