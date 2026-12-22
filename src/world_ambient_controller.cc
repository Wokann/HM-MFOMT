#include "world_ambient_sprites.hh"
#include "utility/reverse_iterator.hh"

void WorldAmbientSpriteController::Draw(EntityDrawContext const & context)
{
    GameObject * world = GetGameWorld(*entity);
    WorldSpriteDrawBuffer * buffer = context.buffer;
    HardwareDmaQueue * queue = context.queue;
    SpriteOwner * first = sprites.Data();
    SpriteOwner * last = sprites.End();
    while (first != last) {
        if (first->Get())
            (*first)->Draw(world, buffer, queue);
        ++first;
    }
}

void WorldAmbientSpriteController::Update()
{
    SpriteOwner * first = sprites.Data();
    SpriteOwner * last = sprites.End();
    while (first != last) {
        if (first->Get())
            (*first)->Update();
        ++first;
    }
}

WorldAmbientSpriteController::~WorldAmbientSpriteController()
{
    typedef ReverseIterator<SpriteOwner *> Iterator;
    Iterator first(sprites.End());
    Iterator last(sprites.Data());
    while (first != last) {
        first->~SpriteOwner();
        ++first;
    }
}
