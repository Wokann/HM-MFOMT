#ifndef ACTOR_BOUNDS_HH
#define ACTOR_BOUNDS_HH

#include "prelude.h"

struct Box
{
    /* +00 */ i16 x1, y1;
    /* +04 */ i16 x2, y2;

    Box() {}

    Box(u32 x, u32 y)
        : x1(x), y1(y), x2(x), y2(y)
    {
    }

    Box(u32 x, u32 y, u32 w, u32 h)
    {
        x1 = x - w / 2;
        y1 = y - h / 2;
        x2 = x + w - w / 2;
        y2 = y + h - h / 2;
    }

    // An origin and extent, expanded by the same margin on all four edges.
    Box(u32 x, u32 y, u32 width, u32 height, u32 margin)
    {
        x1 = x - margin;
        y1 = y - margin;
        x2 = x + width + margin;
        y2 = y + height + margin;
    }

    Box(u32 x1, u32 y1, u32 x2, u32 y2, i32 x_off, i32 y_off)
        : x1(x_off + x1), y1(y_off + y1), x2(x_off + x2), y2(y_off + y2)
    {
    }

    bool Overlaps(Box const & other) const
    {
        return ((x1 - other.x2) & (other.x1 - x2) & (y1 - other.y2) & (other.y1 - y2)) < 0;
    }

    Box Moved(i32 x, i32 y) const { return Box(x1, y1, x2, y2, x, y); }
};

struct ActorBounds : public Box
{
    ActorBounds(Box const & box)
        : Box(box)
    {
    }
};

#endif // ACTOR_BOUNDS_HH
