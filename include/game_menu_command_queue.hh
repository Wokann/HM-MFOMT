#ifndef GAME_MENU_COMMAND_QUEUE_HH
#define GAME_MENU_COMMAND_QUEUE_HH

#include "prelude.h"
#include <stdlib.h>

struct HardwareLinkBase;

struct GameSceneMenuCommandNode {
    GameSceneMenuCommandNode * next;
    GameSceneMenuCommandNode * previous;
    HardwareLinkBase * command;
};
struct GameSceneMenuCommandIterator {
    GameSceneMenuCommandNode * current;
    explicit GameSceneMenuCommandIterator(GameSceneMenuCommandNode * node) : current(node) {}
    GameSceneMenuCommandIterator(GameSceneMenuCommandIterator const & other) : current(other.current) {}
    bool operator!=(GameSceneMenuCommandIterator const & other) const
    {
        return current != other.current;
    }
    GameSceneMenuCommandIterator & operator++()
    {
        current = current->next;
        return *this;
    }
    HardwareLinkBase * operator*() const { return current->command; }
};
template <class T>
struct GameSceneMenuCommandAllocator {
    GameSceneMenuCommandAllocator() {}
    GameSceneMenuCommandAllocator(GameSceneMenuCommandAllocator const &) {}
    template <class U>
    GameSceneMenuCommandAllocator(GameSceneMenuCommandAllocator<U> const &) {}
};

struct GameSceneMenuCommandQueue {
    typedef GameSceneMenuCommandAllocator<HardwareLinkBase *> Allocator;
    typedef GameSceneMenuCommandAllocator<GameSceneMenuCommandNode> NodeAllocator;
    struct Allocation : NodeAllocator {
        GameSceneMenuCommandNode * sentinel;
        Allocation(NodeAllocator const & input) : NodeAllocator(input), sentinel(nullptr) {}
    };

    Allocation allocation;
    void ClearNodes();
    GameSceneMenuCommandIterator Erase(GameSceneMenuCommandIterator position)
    {
        GameSceneMenuCommandNode * node = position.current;
        GameSceneMenuCommandNode * next = node->next;
        GameSceneMenuCommandNode * previous = node->previous;
        previous->next = next;
        next->previous = previous;
        free(node);
        return GameSceneMenuCommandIterator(next);
    }
    inline GameSceneMenuCommandIterator Insert(GameSceneMenuCommandIterator position,
        HardwareLinkBase * const & command);
    ~GameSceneMenuCommandQueue()
    {
        ClearNodes();
        if (allocation.sentinel != nullptr)
            free(allocation.sentinel);
    }
    GameSceneMenuCommandIterator Begin() const
    {
        return GameSceneMenuCommandIterator(allocation.sentinel->next);
    }
    GameSceneMenuCommandIterator End() const
    {
        return GameSceneMenuCommandIterator(allocation.sentinel);
    }
    inline GameSceneMenuCommandQueue(
        Allocator const & allocator = Allocator());
};

#endif // GAME_MENU_COMMAND_QUEUE_HH
