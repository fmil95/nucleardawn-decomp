#ifndef MAIN_REF_PTR_H
#define MAIN_REF_PTR_H

/* Included by game.h */

class RefObj
{
public:
    s32 refCount;

    RefObj() { refCount = 0; }
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    virtual ~RefObj() {}
};

/* Smart pointer to a RefObj. The code is shared by all pointer types, so it
 * is instantiated for the base class only. */
template <class T>
class RefPtr
{
public:
    T* ptr;

    void* operator new[](size_t size) { return malloc3(size); }
    void operator delete[](void* ptr)
    {
        if (ptr != NULL)
        {
            free3(ptr);
        }
    }
    RefPtr() { ptr = NULL; }
    ~RefPtr() { Release(); }

    void Assign(T* p);
    void Release();
    void Clear()
    {
        if (ptr != NULL)
        {
            if (--ptr->refCount == 0)
            {
                delete ptr;
            }
            ptr = NULL;
        }
    }
};

template <class T>
class Ref : public RefPtr<RefObj>
{
public:
    Ref() {}
    Ref(T* p) { Assign(p); }

    T* operator->() { return (T*)ptr; }
    operator T*() { return (T*)ptr; }

    void operator=(T* p)
    {
        if (p != NULL)
        {
            Assign(p);
        }
    }

    void operator=(const Ref<T>& other) { Assign(other.ptr); }
    void Create() { *this = new T; }
};

#endif /* MAIN_REF_PTR_H */
