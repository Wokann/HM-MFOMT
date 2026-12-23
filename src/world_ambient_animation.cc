#include "world_ambient_animation.hh"

#include "world_ambient_sprites.hh"
i16 GetWorldAmbientSpriteAnimationStep(WorldAmbientSprite const * self)
{
    IndexedResourceHandle const * handle = &self->sprite.handle;
    return handle->playback_step_q8;
}

void SetWorldAmbientSpriteAnimationStep(WorldAmbientSprite * self, i16 step)
{
    self->sprite.handle.SetPlaybackStep(step);
}

bool WouldWorldAmbientSpriteAnimationWrap(WorldAmbientSprite const * self)
{
    return WouldIndexedResourceHandleWrap(&self->sprite.handle);
}

bool IsWorldAmbientSpriteAnimationPlaying(WorldAmbientSprite const * self)
{
    IndexedResourceHandle const * handle = &self->sprite.handle;
    bool playing = false;
    if (handle->remaining_frames_q8 != 0)
        playing = handle->playback_step_q8 != 0;
    return playing;
}

void UpdateWorldAmbientSpriteAnimation(WorldAmbientSprite * self)
{
    self->sprite.UpdateAnimation();
}

void SetWorldAmbientSpriteAnimation(WorldAmbientSprite * self, u32 animation)
{
    ApplyWorldAmbientSpriteAnimation(self, animation);
}

GameObject * GetWorldAmbientSpriteWorld(WorldAmbientSprite const * self)
{
    return self->world;
}
