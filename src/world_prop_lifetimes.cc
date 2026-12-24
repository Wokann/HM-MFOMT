#pragma implementation "world_prop_entities.hh"
#include "world_prop_entities.hh"
#include <stdlib.h>

static inline u8 GetScrollingSpriteWidth(u32 kind)
{
    // Keep the width lookup independent of the animation index in agbcp.
    i32 reverse_index = -static_cast<i32>(kind);
    return (gEntityEventScrollingSpriteTypes - reverse_index)->width;
}

inline EventScrollingSprite::EventScrollingSprite(IndexedResourceProvider * archive,
    GameObject * world, u32 kind, bool new_year_sunrise, u32 x, i16 y, i32 speed)
    : sprite(archive,
          new_year_sunrise ? gEntityEventScrollingSpriteTypes[kind].sunrise_animation
                           : gEntityEventScrollingSpriteTypes[kind].normal_animation,
          world, 6, WORLD_PALETTE_EVENT_SCROLL, false),
      x_q16(x << 16), y(y), speed_q16(speed), width(GetScrollingSpriteWidth(kind)),
      draw_on_next_call(true)
{
}

inline EventScrollingSprite::EventScrollingSprite(GameObject * world, bool new_year_sunrise)
    : sprite(world->GetEventScrollingSpriteArchive(),
          new_year_sunrise ? gEntityEventScrollingSpriteTypes[0].sunrise_animation
                           : gEntityEventScrollingSpriteTypes[0].normal_animation,
          world, 6, WORLD_PALETTE_EVENT_SCROLL, false),
      x_q16(100 << 16), y(300), speed_q16(0x2666), width(GetScrollingSpriteWidth(0)),
      draw_on_next_call(true)
{
}

inline void EventScrollingSprites::Push(EventScrollingSprite const & value)
{
    if (count < CAPACITY) {
        new (End()) EventScrollingSprite(value);
        ++count;
    }
}

EventScrollingSprites::EventScrollingSprites(GameObject * world, bool new_year_sunrise)
    : count(0)
{
    {
        EventScrollingSprite first(world, new_year_sunrise);
        Push(first);
    }

    for (u32 index = 0; index < CAPACITY - 1; ++index) {
        i32 kind = rand() % 3;
        u32 x = rand();
        u32 const & raw_x = x;
        x = raw_x % 480u;
        u8 y = gEntityEventScrollingHeights[rand() % 3];
        i32 speed = gEntityEventScrollingSpeeds[rand() % 3];
        EventScrollingSprite next(world->GetEventScrollingSpriteArchive(), world,
            kind, new_year_sunrise, x, y, speed);
        Push(next);
    }
}

EventScrollingSprite::EventScrollingSprite(EventScrollingSprite const & other)
    : sprite(other.sprite), x_q16(other.x_q16), y(other.y),
      speed_q16(other.speed_q16), width(other.width),
      draw_on_next_call(other.draw_on_next_call)
{
}
