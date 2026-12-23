#pragma implementation "saved_map_tree.hh"
#include "saved_map_tree.hh"
#include "world_saved_map.hh"
#include <stdlib.h>

extern "C" SavedMapTreeIterator InsertSavedMapTreeNode(SavedMapTreeState * state,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    SavedMapTreeStoredEntry const & entry, RedBlackTreeNode * right_hint)
{
    SavedMapTreeNode * parent = static_cast<SavedMapTreeNode *>(parent_base);
    SavedMapTreeNode * node;
    if (parent == state->header || (right_hint == nullptr
        && (position != nullptr || RedBlackTreeKeyLess(entry.key, parent->entry.key)))) {
        node = ConstructRedBlackTreeNode<SavedMapTreeNode>(entry);
        parent->left = node;
        if (parent == state->header) {
            parent->parent = node;
            state->header->right = node;
        } else if (parent == state->header->left) {
            state->header->left = node;
        }
    } else {
        node = ConstructRedBlackTreeNode<SavedMapTreeNode>(entry);
        parent->right = node;
        if (parent == state->header->right)
            state->header->right = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, state->header->parent);
    ++state->node_count;
    return SavedMapTreeIterator(node);
}

extern "C" SavedMapTreeInsertResult InsertSavedMapTreeEntry(SavedMapTreeState * state,
    SavedMapTreeStoredEntry const & entry)
{
    SavedMapTreeNode * parent = static_cast<SavedMapTreeNode *>(state->header);
    SavedMapTreeNode * position = static_cast<SavedMapTreeNode *>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = RedBlackTreeKeyLess(entry.key, position->entry.key);
        position = static_cast<SavedMapTreeNode *>(less ? position->left : position->right);
    }
    SavedMapTreeIterator previous(parent);
    if (less) {
        SavedMapTreeIterator begin(static_cast<SavedMapTreeNode *>(state->header->left));
        if (previous == begin)
            return SavedMapTreeInsertResult(InsertSavedMapTreeNode(state, position, parent, entry, nullptr), true);
        previous.node = static_cast<SavedMapTreeNode *>(PreviousRedBlackTreeNode(previous.node));
    }
    if (RedBlackTreeKeyLess(previous.node->entry.key, entry.key))
        return SavedMapTreeInsertResult(InsertSavedMapTreeNode(state, position, parent, entry, nullptr), true);
    return SavedMapTreeInsertResult(previous, false);
}

inline SavedMapTree::~SavedMapTree()
{
    SavedMapTreeState * tree = &state;
    if (tree->node_count != 0) {
        EraseSavedMapTreeNodes(tree, static_cast<SavedMapTreeNode *>(tree->header->parent));
        tree->header->left = tree->header;
        tree->header->parent = nullptr;
        tree->header->right = tree->header;
        tree->node_count = 0;
    }
    if (tree->header != nullptr)
        free(tree->header);
}
