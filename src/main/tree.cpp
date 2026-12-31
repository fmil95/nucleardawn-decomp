#pragma implementation "tree.h"
#define TREE_LIBRARY
#include "common.h"
#include "main/tree.h"

/* Members of the nodes in the original: they are only used here */
static inline TreeNode* GetPrev(TreeNode* node)
{
    return (TreeNode*)node->prev;
}

static inline ChainNode* GetPrev(ChainNode* node)
{
    return (ChainNode*)node->prev;
}

static inline s32 CountDown(ChainNode* node, s32 n)
{
    n--;
    return n + node->count;
}

/* The compiler writes these functions in reverse order */

inline ChainNode::ChainNode()
{
    prev = this;
    next = this;
    parent = NULL;
    count = 0;
}

inline ChainNode::~ChainNode()
{
    func_800443A0();
    func_800450AC();
}

inline ChainNode* ChainNode::func_80044534()
{
    s32 n = 0;
    ChainNode* p = this;

    do
    {
        n = CountDown(p, n);
        p = GetPrev(p);
    } while (n >= 0);
    return p;
}

static inline ChainNode* Find(ChainNode* self, ChainNode* node)
{
    s32 n = 0;

    do
    {
        n = CountDown(self, n);
        if (node == self && n >= 0)
        {
            return node;
        }
        self = GetPrev(self);
    } while (n >= 0);
    return NULL;
}

inline ChainNode* ChainNode::func_80044488(ChainNode* node)
{
    if (node != NULL && Find(this, node) == NULL)
    {
        func_80044420();

        LinkBase* first = node->prev;
        LinkBase* last = next;

        last->prev = first;
        next = node;
        node->prev = this;
        first->next = last;
        node->count++;
        parent = node;
        return (ChainNode*)first;
    }
    return NULL;
}

inline void ChainNode::func_80044420()
{
    ChainNode* end = func_80044534();
    LinkBase* last = end->next;

    next->prev = end;
    end->next = next;
    last->prev = this;
    next = last;
    if (parent != NULL)
    {
        parent->count--;
        parent = NULL;
    }
}

inline void ChainNode::func_800443A0()
{
    ChainNode* newParent = parent;
    s32 n = count;
    ChainNode* p;

    if (newParent != NULL)
    {
        newParent->count--;
        newParent->count += n;
    }
    p = this;
    while (1)
    {
        if (n == 0)
        {
            break;
        }
        p = GetPrev(p);
        if (p->parent == this)
        {
            p->parent = newParent;
            n--;
        }
    }
    func_800450AC();
    parent = NULL;
    count = 0;
}

inline TreeNode::TreeNode()
{
    prev = this;
    next = this;
    child = NULL;
    parent = NULL;
}

inline TreeNode::~TreeNode()
{
    func_80044190();
    func_800450AC();
}

inline s32 TreeNode::func_80044300(TreeNode* node)
{
    if (this == node)
    {
        return 1;
    }
    return child != NULL ? child->func_80044290(node) : 0;
}

inline s32 TreeNode::func_80044290(TreeNode* node)
{
    TreeNode* p = this;

    do
    {
        if (p == node || (p->child != NULL && p->child->func_80044290(node)))
        {
            return 1;
        }
        p = GetPrev(p);
    } while (p != this);
    return 0;
}

inline void TreeNode::func_80044230()
{
    if (parent != NULL)
    {
        if (this == parent->child)
        {
            if (this == prev)
            {
                parent->child = NULL;
            }
            else
            {
                parent->child = GetPrev(this);
            }
        }
        parent = NULL;
    }
    func_800450AC();
}

inline void TreeNode::func_80044190()
{
    TreeNode* p = child;

    if (p != NULL)
    {
        do
        {
            p->parent = parent;
        } while (p != child);
        func_80044F78(p);
        child = NULL;
    }
    func_80044230();
}

inline TreeNode* TreeNode::func_800440D4(TreeNode* node)
{
    if (node != NULL)
    {
        if (node->func_80044300(this))
        {
            return NULL;
        }
        node->func_80044230();
        func_8004504C(node);
        node->parent = parent;
    }
    return node;
}

inline TreeNode* TreeNode::func_80044018(TreeNode* node)
{
    if (node != NULL)
    {
        if (node->func_80044300(this))
        {
            return NULL;
        }
        node->func_80044230();
        func_80044FE8(node);
        node->parent = parent;
    }
    return node;
}

inline TreeNode* TreeNode::func_80043ECC(TreeNode* node)
{
    if (node != NULL)
    {
        if (node->func_80044300(this))
        {
            return NULL;
        }
        if (child != NULL)
        {
            return child->func_80044018(node);
        }
        node->func_80044230();
        child = node;
        node->parent = this;
    }
    return node;
}

inline void TreeBase::operator delete(void* ptr)
{
    if (ptr != NULL)
    {
        free3(ptr);
    }
}
