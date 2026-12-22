#include "shop_resource_slots.hh"

#include <new>
#include <stdlib.h>

void EraseShopResourceSlotNodes(ShopResourceSlotMap * cache, ShopResourceSlotNode * node)
{
    while (node) {
        EraseShopResourceSlotNodes(cache, static_cast<ShopResourceSlotNode *>(node->right));
        ShopResourceSlotNode * left = static_cast<ShopResourceSlotNode *>(node->left);
        if (node != nullptr)
            free(node);
        node = left;
    }
}

extern "C" ShopResourceSlotIterator InsertShopResourceSlotNode(ShopResourceSlotMap * cache,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    ShopResourceSlotEntry const & entry, RedBlackTreeNode * right_hint)
{
    RedBlackTreeNode * parent = parent_base;
    ShopResourceSlotNode * node;
    if (parent == cache->header || (right_hint == nullptr
        && (position != nullptr || RedBlackTreeKeyLess(entry.source,
            static_cast<ShopResourceSlotNode *>(parent)->entry.source)))) {
        node = ConstructRedBlackTreeNode<ShopResourceSlotNode>(entry);
        parent->left = node;
        if (parent == cache->header) {
            parent->parent = node;
            cache->header->right = node;
        } else if (parent == cache->header->left) {
            cache->header->left = node;
        }
    } else {
        node = ConstructRedBlackTreeNode<ShopResourceSlotNode>(entry);
        parent->right = node;
        if (parent == cache->header->right)
            cache->header->right = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, cache->header->parent);
    ++cache->node_count;
    return ShopResourceSlotIterator(node);
}

extern "C" ShopResourceSlotInsertResult InsertShopResourceSlot(ShopResourceSlotMap * cache,
    ShopResourceSlotEntry const * entry)
{
    RedBlackTreeNode * parent = cache->header;
    ShopResourceSlotNode * position = static_cast<ShopResourceSlotNode *>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = RedBlackTreeKeyLess(entry->source, position->entry.source);
        position = less ? static_cast<ShopResourceSlotNode *>(position->left)
            : static_cast<ShopResourceSlotNode *>(position->right);
    }
    ShopResourceSlotIterator previous(parent);
    if (less) {
        ShopResourceSlotIterator begin(cache->header->left);
        if (previous == begin)
            return ShopResourceSlotInsertResult(InsertShopResourceSlotNode(cache, position, parent, *entry, nullptr), true);
        previous.node = PreviousRedBlackTreeNode(previous.node);
    }
    if (RedBlackTreeKeyLess(
        static_cast<ShopResourceSlotNode *>(previous.node)->entry.source, entry->source))
        return ShopResourceSlotInsertResult(InsertShopResourceSlotNode(cache, position, parent, *entry, nullptr), true);
    return ShopResourceSlotInsertResult(previous, false);
}

struct ShopResourceSlotKeyOfValue {
    void const * const & operator()(ShopResourceSlotEntry const & value) const
    {
        return value.source;
    }
    void const * const & operator()(ShopResourceSlotStoredEntry const & value) const
    {
        return value.source;
    }
};

static inline void const * const & ShopResourceSlotKey(RedBlackTreeNode * node)
{
    return ShopResourceSlotKeyOfValue()(static_cast<ShopResourceSlotNode *>(node)->entry);
}

ShopResourceSlotIterator ShopResourceSlotMap::InsertWithHint(
    ShopResourceSlotIterator hint, ShopResourceSlotEntry const & entry)
{
    if (hint.node == header->left) {
        if (node_count == 0)
            return InsertShopResourceSlot(this, &entry).iterator;
        if (RedBlackTreeKeyLess(ShopResourceSlotKeyOfValue()(entry), ShopResourceSlotKey(hint.node))) {
            return InsertShopResourceSlotNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            bool after_position = RedBlackTreeKeyLess(
                ShopResourceSlotKey(hint.node), ShopResourceSlotKeyOfValue()(entry));
            if (!after_position)
                return hint;
            ShopResourceSlotIterator after(hint);
            after.node = NextRedBlackTreeNode(after.node);
            if (after.node == header)
                return InsertShopResourceSlotNode(this, nullptr, hint.node, entry, hint.node);
            if (RedBlackTreeKeyLess(ShopResourceSlotKeyOfValue()(entry), ShopResourceSlotKey(after.node))) {
                if (hint.node->right == nullptr)
                    return InsertShopResourceSlotNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertShopResourceSlotNode(this, after.node, after.node, entry, nullptr);
            } else {
                return InsertShopResourceSlot(this, &entry).iterator;
            }
        }
    } else if (hint.node == header) {
        if (RedBlackTreeKeyLess(ShopResourceSlotKey(header->right), ShopResourceSlotKeyOfValue()(entry)))
            return InsertShopResourceSlotNode(this, nullptr, header->right, entry, header);
        else
            return InsertShopResourceSlot(this, &entry).iterator;
    } else {
        ShopResourceSlotIterator before(hint);
        before.node = PreviousRedBlackTreeNode(before.node);
        bool before_position = RedBlackTreeKeyLess(
            ShopResourceSlotKeyOfValue()(entry), ShopResourceSlotKey(hint.node));
        if (before_position && RedBlackTreeKeyLess(ShopResourceSlotKey(before.node), ShopResourceSlotKeyOfValue()(entry))) {
            if (before.node->right == nullptr)
                return InsertShopResourceSlotNode(this, nullptr, before.node, entry, before.node);
            else
                return InsertShopResourceSlotNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            ShopResourceSlotIterator after(hint);
            after.node = NextRedBlackTreeNode(after.node);
            bool after_position = !before_position;
            if (!before_position)
                after_position = RedBlackTreeKeyLess(
                    ShopResourceSlotKey(hint.node), ShopResourceSlotKeyOfValue()(entry));
            if (!before_position && after_position && (after.node == header
                || RedBlackTreeKeyLess(
                    ShopResourceSlotKeyOfValue()(entry), ShopResourceSlotKey(after.node)))) {
                if (hint.node->right == nullptr)
                    return InsertShopResourceSlotNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertShopResourceSlotNode(this, after.node, after.node, entry, nullptr);
            } else {
                if (before_position == after_position)
                    return hint;
                else
                    return InsertShopResourceSlot(this, &entry).iterator;
            }
        }
    }
}
