#include "game_menu_command_queue.hh"

void GameSceneMenuCommandQueue::ClearNodes()
{
    GameSceneMenuCommandNode * node = allocation.sentinel->next;
    while (node != allocation.sentinel) {
        GameSceneMenuCommandNode * old = node;
        node = node->next;
        if (old != nullptr)
            free(old);
    }
    GameSceneMenuCommandNode * head = allocation.sentinel;
    head->next = head;
    head->previous = head;
}
