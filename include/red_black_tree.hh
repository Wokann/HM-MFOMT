#ifndef RED_BLACK_TREE_HH
#define RED_BLACK_TREE_HH

#include "prelude.h"
#include "allocation_failure.hh"
#include <placement_new.h>

// Map, shop and sprite-cache nodes share these links and keep their own values.
struct RedBlackTreeNode {
    bool black;
    RedBlackTreeNode * parent;
    RedBlackTreeNode * left;
    RedBlackTreeNode * right;
};

// Empty trees allocate a full node but only initialize the sentinel links.
template<class Node, class Tree>
inline void InitializeRedBlackTree(Tree & tree)
{
    RedBlackTreeNode * node = static_cast<RedBlackTreeNode *>(AllocateBytesWithRetry(sizeof(Node)));
    tree.header = node;
    tree.node_count = 0;
    tree.tree_trailer = 0;
    node->black = false;
    node->parent = nullptr;
    tree.header->left = tree.header;
    tree.header->right = tree.header;
}

template<class Node, class Entry>
inline Node * ConstructRedBlackTreeNode(Entry const & entry)
{
    Node * node = static_cast<Node *>(AllocateBytesWithRetry(sizeof(Node)));
    new (&node->entry) typename Node::StoredEntry(entry);
    return node;
}

// Keep both keys by reference when comparing insertion positions.
template<class Key>
inline bool RedBlackTreeKeyLess(Key const & first, Key const & second)
{
    return first < second;
}

EXTERN_C
void RotateRedBlackTreeLeft(RedBlackTreeNode * node, RedBlackTreeNode *& root);
void RotateRedBlackTreeRight(RedBlackTreeNode * node, RedBlackTreeNode *& root);
void RebalanceRedBlackTreeAfterInsert(RedBlackTreeNode * node, RedBlackTreeNode *& root);
RedBlackTreeNode * PreviousRedBlackTreeNode(RedBlackTreeNode * node);
RedBlackTreeNode * NextRedBlackTreeNode(RedBlackTreeNode * node);
// The caller releases the detached node.
RedBlackTreeNode * EraseRedBlackTreeNode(RedBlackTreeNode * node, RedBlackTreeNode *& root,
    RedBlackTreeNode *& first, RedBlackTreeNode *& last);
EXTERN_C_END

#endif // RED_BLACK_TREE_HH
