#ifndef MAIN_TREE_H
#define MAIN_TREE_H

#include "tree_base.h"
#include <stddef.h>

#pragma interface

/* Node with a circular list of children */
class TreeNode : public TreeBase
{
public:
    TreeNode* parent;
    TreeNode* child; /* first one */

    TreeNode();
    ~TreeNode();
    TreeNode* func_80043ECC(TreeNode* node); /* add a child */
    TreeNode* func_80044018(TreeNode* node); /* add after this one */
    TreeNode* func_800440D4(TreeNode* node); /* add before this one */
    void func_80044190();                    /* remove, its children go to its parent */
    void func_80044230();                    /* remove with its children */
    s32 func_80044290(TreeNode* node);       /* this one, its siblings or their children have it */
    s32 func_80044300(TreeNode* node);       /* it is this one or below it */
};

/* Node of a tree that is one circular list: the children of a node follow it */
class ChainNode : public TreeBase
{
public:
    ChainNode* parent;
    s32 count; /* of children */

    ChainNode();
    ~ChainNode();
    void func_800443A0();                       /* remove, its children go to its parent */
    void func_80044420();                       /* remove with its children */
    ChainNode* func_80044488(ChainNode* node);  /* make it a child of a node */
    ChainNode* func_80044534();                 /* the one after all its children */
};

#endif /* MAIN_TREE_H */
