/* src/include/tlg_game_record00422a30.h: a line an area search drew through one of its segments
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD00422A30_H
#define TLG_GAME_RECORD00422A30_H

#include "tlg_math.h"

/* derived names: the element of the array at +0x7e0 of Object016a9838, appended to by FUN_00416db0
 * (0x41c78a) and FUN_0041c7c0 (0x41d885, 0x41dcde): 0x50 bytes, its points copied lane by lane from
 * a segment's (0x41d790 to 0x41d87e, 0x41dbeb to 0x41dcd7) */
struct Record00422a30 { /* derived name */

    Record00422a30(const Float4A &from, const Float4A &to, int met, const Float4A &point,
                   const Float4A &last)
        : from(from), to(to), met(met), point(point), unknown40(last)
    {
    }

    Float4A from;      /* +0x0 */
    Float4A to;        /* +0x10 */
    int met;           /* +0x20: whether something is met on the line (0x41d830) */
    Float4A point;     /* +0x30: the point of the line where it is met (0x41d83b to 0x41d858) */
    Float4A unknown40; /* +0x40: the segment's third four floats, not read here */
};

#endif
