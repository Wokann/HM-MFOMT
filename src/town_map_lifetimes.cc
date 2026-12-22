#pragma implementation "town_map.hh"
#include "town_map.hh"
#include "utility/container_algorithms.hh"
#include <stdlib.h>

void EraseTownMapMarkerNodes(TownMapMarkerCounts * counts, TownMapMarkerNode * node)
{
    while (node != nullptr) {
        EraseTownMapMarkerNodes(counts, static_cast<TownMapMarkerNode *>(node->right));
        TownMapMarkerNode * left = static_cast<TownMapMarkerNode *>(node->left);
        if (node != nullptr)
            free(node);
        node = left;
    }
}

extern "C" TownMapMarkerIterator InsertTownMapMarkerNode(TownMapMarkerCounts * counts,
    RedBlackTreeNode * position, RedBlackTreeNode * parent_base,
    TownMapMarkerCountEntry const & entry, RedBlackTreeNode * right_hint)
{
    RedBlackTreeNode * parent = parent_base;
    TownMapMarkerNode * node;
    if (parent == counts->header || (right_hint == nullptr
        && (position != nullptr || entry.position < static_cast<TownMapMarkerNode *>(parent)->entry.position))) {
        node = ConstructRedBlackTreeNode<TownMapMarkerNode>(entry);
        parent->left = node;
        if (parent == counts->header) {
            parent->parent = node;
            counts->header->right = node;
        } else if (parent == counts->header->left) {
            counts->header->left = node;
        }
    } else {
        node = ConstructRedBlackTreeNode<TownMapMarkerNode>(entry);
        parent->right = node;
        if (parent == counts->header->right)
            counts->header->right = node;
    }
    node->parent = parent;
    node->left = nullptr;
    node->right = nullptr;
    RebalanceRedBlackTreeAfterInsert(node, counts->header->parent);
    ++counts->node_count;
    return TownMapMarkerIterator(node);
}

extern "C" TownMapMarkerInsertResult InsertTownMapMarkerCount(TownMapMarkerCounts * counts,
    TownMapMarkerCountEntry const * entry)
{
    RedBlackTreeNode * parent = counts->header;
    TownMapMarkerNode * position = static_cast<TownMapMarkerNode *>(parent->parent);
    bool less = true;
    while (position != nullptr) {
        parent = position;
        less = entry->position < position->entry.position;
        position = less ? static_cast<TownMapMarkerNode *>(position->left)
            : static_cast<TownMapMarkerNode *>(position->right);
    }
    TownMapMarkerIterator previous(parent);
    if (less) {
        TownMapMarkerIterator begin(counts->header->left);
        if (previous == begin)
            return TownMapMarkerInsertResult(InsertTownMapMarkerNode(counts, position, parent, *entry, nullptr), true);
        previous.node = PreviousRedBlackTreeNode(previous.node);
    }
    if (static_cast<TownMapMarkerNode *>(previous.node)->entry.position < entry->position)
        return TownMapMarkerInsertResult(InsertTownMapMarkerNode(counts, position, parent, *entry, nullptr), true);
    return TownMapMarkerInsertResult(previous, false);
}

struct TownMapMarkerKeyOfValue {
    TownMapMarkerPosition const & operator()(TownMapMarkerCountEntry const & value) const
    {
        return value.position;
    }
};

static inline TownMapMarkerPosition const & TownMapMarkerKey(RedBlackTreeNode * node)
{
    return static_cast<TownMapMarkerNode *>(node)->entry.position;
}

TownMapMarkerIterator TownMapMarkerCounts::InsertWithHint(
    TownMapMarkerIterator const & hint, TownMapMarkerCountEntry const & entry)
{
    if (hint.node == header->left) {
        if (node_count == 0)
            return InsertTownMapMarkerCount(this, &entry).iterator;
        if (RedBlackTreeKeyLess(TownMapMarkerKeyOfValue()(entry), TownMapMarkerKey(hint.node))) {
            return InsertTownMapMarkerNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            bool after_position = RedBlackTreeKeyLess(
                TownMapMarkerKey(hint.node), TownMapMarkerKeyOfValue()(entry));
            if (!after_position)
                return hint;
            TownMapMarkerIterator after(hint);
            after.node = NextRedBlackTreeNode(after.node);
            if (after.node == header)
                return InsertTownMapMarkerNode(this, nullptr, hint.node, entry, hint.node);
            if (RedBlackTreeKeyLess(TownMapMarkerKeyOfValue()(entry), TownMapMarkerKey(after.node))) {
                if (hint.node->right == nullptr)
                    return InsertTownMapMarkerNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertTownMapMarkerNode(this, after.node, after.node, entry, nullptr);
            } else {
                return InsertTownMapMarkerCount(this, &entry).iterator;
            }
        }
    } else if (hint.node == header) {
        if (RedBlackTreeKeyLess(TownMapMarkerKey(header->right), TownMapMarkerKeyOfValue()(entry)))
            return InsertTownMapMarkerNode(this, nullptr, header->right, entry, hint.node);
        else
            return InsertTownMapMarkerCount(this, &entry).iterator;
    } else {
        TownMapMarkerIterator before(hint);
        before.node = PreviousRedBlackTreeNode(before.node);
        bool before_position = RedBlackTreeKeyLess(
            TownMapMarkerKeyOfValue()(entry), TownMapMarkerKey(hint.node));
        if (before_position && RedBlackTreeKeyLess(TownMapMarkerKey(before.node), TownMapMarkerKeyOfValue()(entry))) {
            if (before.node->right == nullptr)
                return InsertTownMapMarkerNode(this, nullptr, before.node, entry, before.node);
            else
                return InsertTownMapMarkerNode(this, hint.node, hint.node, entry, nullptr);
        } else {
            TownMapMarkerIterator after(hint);
            after.node = NextRedBlackTreeNode(after.node);
            bool after_position = !before_position;
            if (!before_position)
                after_position = RedBlackTreeKeyLess(
                    TownMapMarkerKey(hint.node), TownMapMarkerKeyOfValue()(entry));
            if (!before_position && after_position && (after.node == header
                || RedBlackTreeKeyLess(
                    TownMapMarkerKeyOfValue()(entry), TownMapMarkerKey(after.node)))) {
                if (hint.node->right == nullptr)
                    return InsertTownMapMarkerNode(this, nullptr, hint.node, entry, hint.node);
                else
                    return InsertTownMapMarkerNode(this, after.node, after.node, entry, nullptr);
            } else {
                if (before_position == after_position)
                    return hint;
                else
                    return InsertTownMapMarkerCount(this, &entry).iterator;
            }
        }
    }
}

inline TownMapMarkerCounts::~TownMapMarkerCounts()
{
    if (node_count != 0) {
        EraseTownMapMarkerNodes(this, static_cast<TownMapMarkerNode *>(header->parent));
        header->left = header;
        header->parent = nullptr;
        header->right = header;
        node_count = 0;
    }
    if (header != nullptr)
        free(header);
}
