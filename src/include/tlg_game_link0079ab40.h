/* src/include/tlg_game_link0079ab40.h: a member of two game classes
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LINK0079AB40_H
#define TLG_GAME_LINK0079AB40_H

#include "tlg_game_pair00777d30.h"
#include "tlg_math.h"

/* derived names: a 0x30-byte member of Object016ad930 and Object016ad7a0 (reset at
 * +0x100 and +0x130 by their constructors FUN_0079ab40 and FUN_007970d0),
 * 16-byte aligned: a pair, null from its constructor (one memset with the
 * members before it) and copied as one by FUN_00777d30 (0x797b3f), with a
 * distance and a value that only reset() sets there; reset() empties the
 * reference by an exchange, then clears the pair's value and the distance
 * and sets the last to (0, 0, 0, 1) (`vmovaps`: the value carries the
 * alignment). Not traced further. */
struct Link0079ab40 : public Pair00777d30 /* derived name */
{
    void reset() /* derived name */
    {
        held8.clear();
        unknown0 = 0;
        distance = 0.0f;
        unknown20.set(0.0f, 0.0f, 0.0f, 1.0f);
    }

    /* a support's value and object, as Link0078de30's: both are read before
     * the copy's count is raised (0x797b54, 0x797b58), the object goes in by
     * compare-and-swap, then the value (0x797c30) */
    void setTarget(u64 value, Ref00503fb0<Object016b9108> object) /* derived name */
    {
        held8.set(object.get());
        unknown0 = value;
    }

    float distance;    /* +0x10: from a point of the path (0x797d0c), handed on at 0x797697 */
    Float4A unknown20; /* +0x20: the place the distance was taken to (0x797d1a) */
};

#endif
