#ifndef SAVED_MAP_TREE_HH
#define SAVED_MAP_TREE_HH

#include "prelude.h"
#include "red_black_tree.hh"

#define SAVED_MAP_NO_TILE_INDEX    0xFFFF
#define SAVED_MAP_NO_PALETTE_INDEX 0xFF

// Tiles are copied to VRAM at tile_index * 32; palettes are copied to the
// selected map palette buffer at palette_index * 32. The fourth byte is
// ordinary structure padding, copied with the value by the native helpers.
struct SavedMapGraphicsSlot {
    SavedMapGraphicsSlot() : tile_index(SAVED_MAP_NO_TILE_INDEX), palette_index(SAVED_MAP_NO_PALETTE_INDEX) {}

    SavedMapGraphicsSlot(u32 tile, u32 palette) : tile_index(tile), palette_index(palette) {}

    u16 tile_index;
    u8 palette_index;
};

struct SavedMapTreeEntry {
    SavedMapTreeEntry(i32 value, SavedMapGraphicsSlot const & mapped) : key(value), slot(mapped) {}
    SavedMapTreeEntry(SavedMapTreeEntry const & other) : key(other.key), slot(other.slot) {}
    i32 key;
    SavedMapGraphicsSlot slot;
};

// A linked map key is immutable; the graphics slot remains its mapped value.
struct SavedMapTreeStoredEntry {
    i32 const key;
    SavedMapGraphicsSlot slot;
    SavedMapTreeStoredEntry(SavedMapTreeEntry const & value)
        : key(value.key), slot(value.slot) {}
    SavedMapTreeStoredEntry(SavedMapTreeStoredEntry const & other)
        : key(other.key), slot(other.slot) {}
    static void * operator new(size_t, void * storage) throw() { return storage; }
};

// This is the same 16-byte link prefix used by the shared red-black-tree
// rotations. The sentinel allocation also reserves space for an entry.
struct SavedMapTreeNode : RedBlackTreeNode {
    typedef SavedMapTreeStoredEntry StoredEntry;
    StoredEntry entry;
};

template <class T>
struct SavedMapTreeAllocator {
    SavedMapTreeAllocator() {}
    SavedMapTreeAllocator(SavedMapTreeAllocator const &) {}
    template <class U>
    SavedMapTreeAllocator(SavedMapTreeAllocator<U> const &) {}
};

struct SavedMapTreeAllocation : SavedMapTreeAllocator<SavedMapTreeNode> {
    RedBlackTreeNode * header;
    SavedMapTreeAllocation(SavedMapTreeAllocator<SavedMapTreeNode> const & input)
        : SavedMapTreeAllocator<SavedMapTreeNode>(input), header(nullptr) {}
};

struct SavedMapTreeState : SavedMapTreeAllocation {
    typedef SavedMapTreeAllocator<SavedMapTreeStoredEntry> Allocator;
    typedef SavedMapTreeAllocator<SavedMapTreeNode> NodeAllocator;
    u32 node_count;
    u32 tree_trailer;
    inline SavedMapTreeState(Allocator const & allocator = Allocator());
};

struct SavedMapTree {
    SavedMapTree();
    ~SavedMapTree();

    u32 next_tile_index;
    u32 next_palette_index;
    SavedMapTreeState state;
};

struct SavedMapTreeIterator {
    SavedMapTreeIterator() {}
    explicit SavedMapTreeIterator(SavedMapTreeNode * value) : node(value) {}
    SavedMapTreeIterator(SavedMapTreeIterator const & other) : node(other.node) {}
    SavedMapTreeNode * node;
};

inline bool operator==(SavedMapTreeIterator const & first, SavedMapTreeIterator const & second)
{
    return first.node == second.node;
}
struct SavedMapTreeInsertResult {
    SavedMapTreeInsertResult(SavedMapTreeIterator const & position, bool success)
        : iterator(position), inserted(success) {}
    SavedMapTreeIterator iterator;
    bool inserted;
};

EXTERN_C
// Signed keys are unique; an existing key returns its original node.
SavedMapTreeInsertResult InsertSavedMapTreeEntry(SavedMapTreeState * state,
    SavedMapTreeStoredEntry const & entry);

void EraseSavedMapTreeNodes(SavedMapTreeState * state, SavedMapTreeNode * node);
EXTERN_C_END

#endif // SAVED_MAP_TREE_HH
