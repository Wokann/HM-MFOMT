#include "saved_map_tree.hh"
#include <stdlib.h>

void EraseSavedMapTreeNodes(SavedMapTreeState * state, SavedMapTreeNode * node)
{
    while (node != nullptr) {
        EraseSavedMapTreeNodes(state, static_cast<SavedMapTreeNode *>(node->right));
        SavedMapTreeNode * left = static_cast<SavedMapTreeNode *>(node->left);
        if (node != nullptr)
            free(node);
        node = left;
    }
}
