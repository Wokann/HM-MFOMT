#include "saved_map_tree.hh"

inline SavedMapTreeState::SavedMapTreeState(Allocator const & allocator)
    : SavedMapTreeAllocation(NodeAllocator(allocator))
{
    InitializeRedBlackTree<SavedMapTreeNode>(*this);
}

SavedMapTree::SavedMapTree()
    : state()
{
}
