#include "resource_sprite_cache.hh"
#include "resource_sprite_renderer.hh"
#include <new>
#include <stdlib.h>

void RotateRedBlackTreeLeft(RedBlackTreeNode * node, RedBlackTreeNode *& root)
{
    RedBlackTreeNode * right = node->right;
    node->right = right->left;
    if (right->left != 0)
        right->left->parent = node;
    right->parent = node->parent;
    if (node == root)
        root = right;
    else if (node == node->parent->left)
        node->parent->left = right;
    else
        node->parent->right = right;
    right->left = node;
    node->parent = right;
}

void RotateRedBlackTreeRight(RedBlackTreeNode * node, RedBlackTreeNode *& root)
{
    RedBlackTreeNode * left = node->left;
    node->left = left->right;
    if (left->right != 0)
        left->right->parent = node;
    left->parent = node->parent;
    if (node == root)
        root = left;
    else if (node == node->parent->right)
        node->parent->right = left;
    else
        node->parent->left = left;
    left->right = node;
    node->parent = left;
}

void RebalanceRedBlackTreeAfterInsert(RedBlackTreeNode * node, RedBlackTreeNode *& root)
{
    node->black = false;
    while (node != root && !node->parent->black) {
        if (node->parent == node->parent->parent->left) {
            RedBlackTreeNode * uncle = node->parent->parent->right;
            if (uncle != nullptr && !uncle->black) {
                node->parent->black = true;
                uncle->black = true;
                node->parent->parent->black = false;
                node = node->parent->parent;
            } else {
                if (node == node->parent->right) {
                    node = node->parent;
                    RotateRedBlackTreeLeft(node, root);
                }
                node->parent->black = true;
                node->parent->parent->black = false;
                RotateRedBlackTreeRight(node->parent->parent, root);
            }
        } else {
            RedBlackTreeNode * uncle = node->parent->parent->left;
            if (uncle != nullptr && !uncle->black) {
                node->parent->black = true;
                uncle->black = true;
                node->parent->parent->black = false;
                node = node->parent->parent;
            } else {
                if (node == node->parent->left) {
                    node = node->parent;
                    RotateRedBlackTreeRight(node, root);
                }
                node->parent->black = true;
                node->parent->parent->black = false;
                RotateRedBlackTreeLeft(node->parent->parent, root);
            }
        }
    }
    root->black = true;
}

extern "C" ResourceSpriteCacheIterator InsertResourceSpriteTileNode(ResourceSpriteTileCache * cache,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    ResourceSpriteTileEntry const & entry, RedBlackTreeNode * right_hint)
{
    RedBlackTreeNode * parent = parent_base;
    ResourceSpriteTileNode * node;
    if (parent == cache->header || (right_hint == nullptr
        && (position != nullptr || RedBlackTreeKeyLess(entry.source,
            static_cast<ResourceSpriteTileNode *>(parent)->entry.source)))) {
        node = ConstructRedBlackTreeNode<ResourceSpriteTileNode>(entry);
        parent->left = node;
        if (parent == cache->header) {
            parent->parent = node;
            cache->header->right = node;
        } else if (parent == cache->header->left) {
            cache->header->left = node;
        }
    } else {
        node = ConstructRedBlackTreeNode<ResourceSpriteTileNode>(entry);
        parent->right = node;
        if (parent == cache->header->right)
            cache->header->right = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, cache->header->parent);
    ++cache->node_count;
    return ResourceSpriteCacheIterator(node);
}

RedBlackTreeNode * PreviousRedBlackTreeNode(RedBlackTreeNode * node)
{
    if (!node->black && node->parent->parent == node)
    {
        node = node->right;
    }
    else if (node->left != 0)
    {
        RedBlackTreeNode * child = node->left;
        while (child->right != 0)
            child = child->right;
        node = child;
    }
    else
    {
        RedBlackTreeNode * parent = node->parent;
        while (node == parent->left)
        {
            node = parent;
            parent = parent->parent;
        }
        node = parent;
    }
    return node;
}

extern "C" ResourceSpriteTileInsertResult InsertResourceSpriteTile(ResourceSpriteTileCache * cache,
    ResourceSpriteTileEntry const * entry)
{
    RedBlackTreeNode * parent = cache->header;
    ResourceSpriteTileNode * position = static_cast<ResourceSpriteTileNode *>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = RedBlackTreeKeyLess(entry->source, position->entry.source);
        position = less ? static_cast<ResourceSpriteTileNode *>(position->left)
            : static_cast<ResourceSpriteTileNode *>(position->right);
    }
    ResourceSpriteCacheIterator previous(parent);
    if (less) {
        ResourceSpriteCacheIterator begin(cache->header->left);
        if (previous == begin)
            return ResourceSpriteTileInsertResult(InsertResourceSpriteTileNode(cache, position, parent, *entry, nullptr), true);
        previous.node = PreviousRedBlackTreeNode(previous.node);
    }
    if (RedBlackTreeKeyLess(
        static_cast<ResourceSpriteTileNode *>(previous.node)->entry.source, entry->source))
        return ResourceSpriteTileInsertResult(InsertResourceSpriteTileNode(cache, position, parent, *entry, nullptr), true);
    return ResourceSpriteTileInsertResult(previous, false);
}

template <class Key>
struct ResourceSpriteKeyOfValue {
    template <class Entry>
    Key const * const & operator()(Entry const & value) const
    {
        return value.source;
    }
};

typedef ResourceSpriteKeyOfValue<IndexedResourceTileUnit> TileKey;

static inline IndexedResourceTileUnit const * const & TileNodeKey(RedBlackTreeNode * node)
{
    return TileKey()(static_cast<ResourceSpriteTileNode *>(node)->entry);
}

ResourceSpriteCacheIterator ResourceSpriteTileCache::InsertWithHint(
    ResourceSpriteCacheIterator hint, ResourceSpriteTileEntry const & entry)
{
    if (hint.node == header->left) {
        if (node_count == 0)
            return InsertResourceSpriteTile(this, &entry).iterator;
        if (RedBlackTreeKeyLess(
            TileKey()(entry), TileNodeKey(hint.node))) {
            return InsertResourceSpriteTileNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            bool after_position = RedBlackTreeKeyLess(
                TileNodeKey(hint.node), TileKey()(entry));
            if (!after_position)
                return hint;
            ResourceSpriteCacheIterator after(hint);
            after.node = NextRedBlackTreeNode(after.node);
            if (after.node == header)
                return InsertResourceSpriteTileNode(this, nullptr, hint.node, entry, hint.node);
            if (RedBlackTreeKeyLess(
                TileKey()(entry), TileNodeKey(after.node))) {
                if (hint.node->right == nullptr)
                    return InsertResourceSpriteTileNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertResourceSpriteTileNode(this, after.node, after.node, entry, nullptr);
            } else {
                return InsertResourceSpriteTile(this, &entry).iterator;
            }
        }
    } else if (hint.node == header) {
        if (RedBlackTreeKeyLess(
            TileNodeKey(header->right), TileKey()(entry)))
            return InsertResourceSpriteTileNode(this, nullptr, header->right, entry, header);
        else
            return InsertResourceSpriteTile(this, &entry).iterator;
    } else {
        ResourceSpriteCacheIterator before(hint);
        before.node = PreviousRedBlackTreeNode(before.node);
        bool before_position = RedBlackTreeKeyLess(
            TileKey()(entry), TileNodeKey(hint.node));
        if (before_position && RedBlackTreeKeyLess(
            TileNodeKey(before.node), TileKey()(entry))) {
            if (before.node->right == nullptr)
                return InsertResourceSpriteTileNode(this, nullptr, before.node, entry, before.node);
            else
                return InsertResourceSpriteTileNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            ResourceSpriteCacheIterator after(hint);
            after.node = NextRedBlackTreeNode(after.node);
            bool after_position = !before_position;
            if (!before_position)
                after_position = RedBlackTreeKeyLess(
                    TileNodeKey(hint.node), TileKey()(entry));
            if (!before_position && after_position && (after.node == header
                || RedBlackTreeKeyLess(
                    TileKey()(entry), TileNodeKey(after.node)))) {
                if (hint.node->right == nullptr)
                    return InsertResourceSpriteTileNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertResourceSpriteTileNode(this, after.node, after.node, entry, nullptr);
            } else {
                if (before_position == after_position)
                    return hint;
                else
                    return InsertResourceSpriteTile(this, &entry).iterator;
            }
        }
    }
}

RedBlackTreeNode * EraseRedBlackTreeNode(RedBlackTreeNode * node, RedBlackTreeNode *& root,
    RedBlackTreeNode *& first, RedBlackTreeNode *& last)
{
    RedBlackTreeNode * removed = node;
    RedBlackTreeNode * child;
    RedBlackTreeNode * parent;
    if (removed->left == nullptr)
        child = removed->right;
    else if (removed->right == nullptr)
        child = removed->left;
    else {
        removed = removed->right;
        while (removed->left != nullptr)
            removed = removed->left;
        child = removed->right;
    }
    if (removed != node) {
        node->left->parent = removed;
        removed->left = node->left;
        if (removed != node->right) {
            parent = removed->parent;
            if (child != nullptr)
                child->parent = removed->parent;
            removed->parent->left = child;
            removed->right = node->right;
            node->right->parent = removed;
        } else {
            parent = removed;
        }
        if (root == node)
            root = removed;
        else if (node->parent->left == node)
            node->parent->left = removed;
        else
            node->parent->right = removed;
        removed->parent = node->parent;
        bool black = removed->black;
        removed->black = node->black;
        node->black = black;
        removed = node;
    } else {
        parent = removed->parent;
        if (child != nullptr)
            child->parent = removed->parent;
        if (root == node)
            root = child;
        else if (node->parent->left == node)
            node->parent->left = child;
        else
            node->parent->right = child;
        if (first == node) {
            if (node->right == nullptr)
                first = node->parent;
            else {
                RedBlackTreeNode * minimum = child;
                while (minimum->left != nullptr)
                    minimum = minimum->left;
                first = minimum;
            }
        }
        if (last == node) {
            if (node->left == nullptr)
                last = node->parent;
            else {
                RedBlackTreeNode * maximum = child;
                while (maximum->right != nullptr)
                    maximum = maximum->right;
                last = maximum;
            }
        }
    }
    if (removed->black != false) {
        while (child != root && (child == nullptr || child->black == true)) {
            if (child == parent->left) {
                RedBlackTreeNode * sibling = parent->right;
                if (sibling->black == false) {
                    sibling->black = true;
                    parent->black = false;
                    RotateRedBlackTreeLeft(parent, root);
                    sibling = parent->right;
                }
                if ((sibling->left == nullptr || sibling->left->black == true)
                    && (sibling->right == nullptr || sibling->right->black == true)) {
                    sibling->black = false;
                    child = parent;
                    parent = parent->parent;
                } else {
                    if (sibling->right == nullptr || sibling->right->black == true) {
                        if (sibling->left != nullptr)
                            sibling->left->black = true;
                        sibling->black = false;
                        RotateRedBlackTreeRight(sibling, root);
                        sibling = parent->right;
                    }
                    sibling->black = parent->black;
                    parent->black = true;
                    if (sibling->right != nullptr)
                        sibling->right->black = true;
                    RotateRedBlackTreeLeft(parent, root);
                    break;
                }
            } else {
                RedBlackTreeNode * sibling = parent->left;
                if (sibling->black == false) {
                    sibling->black = true;
                    parent->black = false;
                    RotateRedBlackTreeRight(parent, root);
                    sibling = parent->left;
                }
                if ((sibling->right == nullptr || sibling->right->black == true)
                    && (sibling->left == nullptr || sibling->left->black == true)) {
                    sibling->black = false;
                    child = parent;
                    parent = parent->parent;
                } else {
                    if (sibling->left == nullptr || sibling->left->black == true) {
                        if (sibling->right != nullptr)
                            sibling->right->black = true;
                        sibling->black = false;
                        RotateRedBlackTreeLeft(sibling, root);
                        sibling = parent->left;
                    }
                    sibling->black = parent->black;
                    parent->black = true;
                    if (sibling->left != nullptr)
                        sibling->left->black = true;
                    RotateRedBlackTreeRight(parent, root);
                    break;
                }
            }
        }
        if (child != nullptr)
            child->black = true;
    }
    return removed;
}

extern "C" ResourceSpriteCacheIterator InsertResourceSpritePaletteNode(ResourceSpritePaletteCache * cache,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    ResourceSpritePaletteEntry const & entry, RedBlackTreeNode * right_hint)
{
    RedBlackTreeNode * parent = parent_base;
    ResourceSpritePaletteNode * node;
    if (parent == cache->header || (right_hint == nullptr
        && (position != nullptr || RedBlackTreeKeyLess(entry.source,
            static_cast<ResourceSpritePaletteNode *>(parent)->entry.source)))) {
        node = ConstructRedBlackTreeNode<ResourceSpritePaletteNode>(entry);
        parent->left = node;
        if (parent == cache->header) {
            parent->parent = node;
            cache->header->right = node;
        } else if (parent == cache->header->left) {
            cache->header->left = node;
        }
    } else {
        node = ConstructRedBlackTreeNode<ResourceSpritePaletteNode>(entry);
        parent->right = node;
        if (parent == cache->header->right)
            cache->header->right = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, cache->header->parent);
    ++cache->node_count;
    return ResourceSpriteCacheIterator(node);
}

extern "C" ResourceSpritePaletteInsertResult InsertResourceSpritePalette(ResourceSpritePaletteCache * cache,
    ResourceSpritePaletteEntry const * entry)
{
    RedBlackTreeNode * parent = cache->header;
    ResourceSpritePaletteNode * position = static_cast<ResourceSpritePaletteNode *>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = RedBlackTreeKeyLess(entry->source, position->entry.source);
        position = less ? static_cast<ResourceSpritePaletteNode *>(position->left)
            : static_cast<ResourceSpritePaletteNode *>(position->right);
    }
    ResourceSpriteCacheIterator previous(parent);
    if (less) {
        ResourceSpriteCacheIterator begin(cache->header->left);
        if (previous == begin)
            return ResourceSpritePaletteInsertResult(InsertResourceSpritePaletteNode(cache, position, parent, *entry, nullptr), true);
        previous.node = PreviousRedBlackTreeNode(previous.node);
    }
    if (RedBlackTreeKeyLess(
        static_cast<ResourceSpritePaletteNode *>(previous.node)->entry.source, entry->source))
        return ResourceSpritePaletteInsertResult(InsertResourceSpritePaletteNode(cache, position, parent, *entry, nullptr), true);
    return ResourceSpritePaletteInsertResult(previous, false);
}

typedef ResourceSpriteKeyOfValue<IndexedResourcePaletteBank> PaletteKey;

static inline IndexedResourcePaletteBank const * const & PaletteNodeKey(RedBlackTreeNode * node)
{
    return PaletteKey()(static_cast<ResourceSpritePaletteNode *>(node)->entry);
}

ResourceSpriteCacheIterator ResourceSpritePaletteCache::InsertWithHint(
    ResourceSpriteCacheIterator hint, ResourceSpritePaletteEntry const & entry)
{
    if (hint.node == header->left) {
        if (node_count == 0)
            return InsertResourceSpritePalette(this, &entry).iterator;
        if (RedBlackTreeKeyLess(
            PaletteKey()(entry), PaletteNodeKey(hint.node))) {
            return InsertResourceSpritePaletteNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            bool after_position = RedBlackTreeKeyLess(
                PaletteNodeKey(hint.node), PaletteKey()(entry));
            if (!after_position)
                return hint;
            ResourceSpriteCacheIterator after(hint);
            after.node = NextRedBlackTreeNode(after.node);
            if (after.node == header)
                return InsertResourceSpritePaletteNode(this, nullptr, hint.node, entry, hint.node);
            if (RedBlackTreeKeyLess(
                PaletteKey()(entry), PaletteNodeKey(after.node))) {
                if (hint.node->right == nullptr)
                    return InsertResourceSpritePaletteNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertResourceSpritePaletteNode(this, after.node, after.node, entry, nullptr);
            } else {
                return InsertResourceSpritePalette(this, &entry).iterator;
            }
        }
    } else if (hint.node == header) {
        if (RedBlackTreeKeyLess(
            PaletteNodeKey(header->right), PaletteKey()(entry)))
            return InsertResourceSpritePaletteNode(this, nullptr, header->right, entry, header);
        else
            return InsertResourceSpritePalette(this, &entry).iterator;
    } else {
        ResourceSpriteCacheIterator before(hint);
        before.node = PreviousRedBlackTreeNode(before.node);
        bool before_position = RedBlackTreeKeyLess(
            PaletteKey()(entry), PaletteNodeKey(hint.node));
        if (before_position && RedBlackTreeKeyLess(
            PaletteNodeKey(before.node), PaletteKey()(entry))) {
            if (before.node->right == nullptr)
                return InsertResourceSpritePaletteNode(this, nullptr, before.node, entry, before.node);
            else
                return InsertResourceSpritePaletteNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            ResourceSpriteCacheIterator after(hint);
            after.node = NextRedBlackTreeNode(after.node);
            bool after_position = !before_position;
            if (!before_position)
                after_position = RedBlackTreeKeyLess(
                    PaletteNodeKey(hint.node), PaletteKey()(entry));
            if (!before_position && after_position && (after.node == header
                || RedBlackTreeKeyLess(
                    PaletteKey()(entry), PaletteNodeKey(after.node)))) {
                if (hint.node->right == nullptr)
                    return InsertResourceSpritePaletteNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertResourceSpritePaletteNode(this, after.node, after.node, entry, nullptr);
            } else {
                if (before_position == after_position)
                    return hint;
                else
                    return InsertResourceSpritePalette(this, &entry).iterator;
            }
        }
    }
}

RedBlackTreeNode * NextRedBlackTreeNode(RedBlackTreeNode * node)
{
    if (node->right != 0)
    {
        node = node->right;
        while (node->left != 0)
            node = node->left;
    }
    else
    {
        RedBlackTreeNode * parent = node->parent;
        while (node == parent->right)
        {
            node = parent;
            parent = parent->parent;
        }
        if (node->right != parent)
            node = parent;
    }
    return node;
}

void EraseResourceSpriteTileNodes(ResourceSpriteTileCache * cache, ResourceSpriteTileNode * node)
{
    while (node) {
        EraseResourceSpriteTileNodes(cache, static_cast<ResourceSpriteTileNode *>(node->right));
        ResourceSpriteTileNode * left = static_cast<ResourceSpriteTileNode *>(node->left);
        if (node != nullptr)
            free(node);
        node = left;
    }
}

void EraseResourceSpritePaletteNodes(ResourceSpritePaletteCache * cache, ResourceSpritePaletteNode * node)
{
    while (node) {
        EraseResourceSpritePaletteNodes(cache, static_cast<ResourceSpritePaletteNode *>(node->right));
        ResourceSpritePaletteNode * left = static_cast<ResourceSpritePaletteNode *>(node->left);
        if (node != nullptr)
            free(node);
        node = left;
    }
}

static inline i32 ResolveCachedTileIndex(ResourceSpriteRendererStorage & storage, ResourceSpriteTileCache const & cache,
    IndexedResourceTileUnit const * const & source)
{
    RedBlackTreeNode const * candidate = cache.header;
    ResourceSpriteTileNode const * node = static_cast<ResourceSpriteTileNode const *>(candidate->parent);
    // Keep the cache address live for the end iterator after the search.
    ResourceSpriteTileCache const * end_cache = &cache;
    while (node != nullptr) {
        if (!RedBlackTreeKeyLess(node->entry.source, source)) {
            candidate = node;
            node = static_cast<ResourceSpriteTileNode const *>(node->left);
        } else {
            node = static_cast<ResourceSpriteTileNode const *>(node->right);
        }
    }
    if (candidate == cache.header ||
        RedBlackTreeKeyLess(source, static_cast<ResourceSpriteTileNode const *>(candidate)->entry.source))
        candidate = cache.header;

    ResourceSpriteCacheConstIterator entry(candidate);
    ResourceSpriteCacheConstIterator end(end_cache->header);
    return entry != end
        ? static_cast<i32>(GetObjTileIndex(&storage.tiles,
            static_cast<ResourceSpriteTileNode const *>(entry.node)->entry.handle))
        : -1;
}

static inline i32 ResolveCachedPaletteBank(ResourceSpriteRendererStorage & storage, ResourceSpritePaletteCache const & cache,
    IndexedResourcePaletteBank const * const & source)
{
    RedBlackTreeNode const * candidate = cache.header;
    ResourceSpritePaletteNode const * node = static_cast<ResourceSpritePaletteNode const *>(candidate->parent);
    // Keep the cache address live for the end iterator after the search.
    ResourceSpritePaletteCache const * end_cache = &cache;
    while (node != nullptr) {
        if (!RedBlackTreeKeyLess(node->entry.source, source)) {
            candidate = node;
            node = static_cast<ResourceSpritePaletteNode const *>(node->left);
        } else {
            node = static_cast<ResourceSpritePaletteNode const *>(node->right);
        }
    }
    if (candidate == cache.header ||
        RedBlackTreeKeyLess(source, static_cast<ResourceSpritePaletteNode const *>(candidate)->entry.source))
        candidate = cache.header;

    ResourceSpriteCacheConstIterator entry(candidate);
    ResourceSpriteCacheConstIterator end(end_cache->header);
    return entry != end
        ? static_cast<i32>(GetObjPaletteBank(&storage.palettes,
            static_cast<ResourceSpritePaletteNode const *>(entry.node)->entry.handle))
        : -1;
}

void DrawCachedResourceSprites(ResourceSpriteRendererStorage * storage, HardwareSpriteBufferState * buffer,
    IndexedResourceGroupResult const * group, i32 x, i32 y)
{
    IndexedResourceTileUnit const * tiles = group->tiles.GetData();
    IndexedResourcePaletteBank const * palettes = group->palettes.GetData();
    HardwareSpriteOamRecord const * current = group->sprites.Data();
    HardwareSpriteOamRecord const * end = current + group->sprites.Count();
    for (; current != end; ++current) {
        HardwareSpriteOamRecord sprite = *current;
        i16 const local_x = sprite.x;
        i32 screen_x = local_x;
        screen_x += x;
        if (screen_x >= 240)
            continue;
        i32 screen_y = sprite.y;
        screen_y += y;
        if (screen_y >= 160)
            continue;
        u32 cell = sprite.shape * 4 + sprite.size;
        u32 sizes = gResourceSpritePackedCellSizes[cell / 2] >> ((cell & 1) * 4);
        if (screen_x + (8 << (sizes & 3)) <= 0)
            continue;
        if (screen_y + (8 << ((sizes >> 2) & 3)) <= 0)
            continue;
        IndexedResourceTileUnit const * const tile_source = tiles + sprite.tile_index;
        ResourceSpriteTileCache const & tile_cache = storage->tile_cache;
        i32 tile_index = ResolveCachedTileIndex(*storage, tile_cache, tile_source);
        if (tile_index < 0)
            continue;
        IndexedResourcePaletteBank const * const palette_source = palettes + sprite.palette_bank;
        ResourceSpritePaletteCache const & palette_cache = storage->palette_cache;
        i32 palette_bank = ResolveCachedPaletteBank(*storage, palette_cache, palette_source);
        if (palette_bank < 0)
            continue;
        sprite.y = screen_y;
        sprite.x = screen_x;
        sprite.tile_index = tile_index;
        sprite.palette_bank = palette_bank;
        buffer->AppendSprite(sprite);
    }
}

inline ResourceSpriteTileCache::ResourceSpriteTileCache(Allocator const & input)
    : allocator(NodeAllocator(input)), header(nullptr)
{
    InitializeRedBlackTree<ResourceSpriteTileNode>(*this);
}

inline ResourceSpritePaletteCache::ResourceSpritePaletteCache(Allocator const & input)
    : allocator(NodeAllocator(input)), header(nullptr)
{
    InitializeRedBlackTree<ResourceSpritePaletteNode>(*this);
}

ResourceSpriteRendererStorage::ResourceSpriteRendererStorage()
    : tiles(), tile_cache(), palettes(), palette_cache()
{
}
