/* src/include/tlg_game_contact00ff5660.h: where a hand meets a node (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CONTACT00FF5660_H
#define TLG_GAME_CONTACT00FF5660_H

#include "tlg_game_axis01353470.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: where a hand meets a node: the two ends and the normal, in
 * the node's space once the slots keep it */
struct Contact00ff5660 { /* derived name */
    Float4A from;        /* +0x0 */
    Float4A to;          /* +0x10 */
    Float4A normal;      /* +0x20 */

    Contact00ff5660() {}

    /* each vector copied as four plain floats (0xff4a43: 32 bytes with a
     * float's alignment) */
    Contact00ff5660(const Contact00ff5660 &o)
        : from(o.from.unaligned()), to(o.to.unaligned()), normal(o.normal.unaligned())
    {
    }

    void set(const AxisValue01353470 &from_, const AxisValue01353470 &to_, const Float4A &normal_)
    {
        from.set(from_.x, from_.y, from_.z, from_.w);
        to.set(to_.x, to_.y, to_.z, to_.w);
        normal = normal_;
    }
};

#endif
