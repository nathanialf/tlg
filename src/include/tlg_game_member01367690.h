/* src/include/tlg_game_member01367690.h: a member of vectors, two names and a
 * counted reference reset as one (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_MEMBER01367690_H
#define TLG_GAME_MEMBER01367690_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the two ends of a way, in the order it is gone. FUN_00758e20 chooses both of an
 * edge's by one test, the lower first, and stores both into the member's +0x10 and +0x20 (0x758f0b to
 * 0x758f85); FUN_0078e160 chooses them so for a share of its own (0x78e8da to 0x78e900), FUN_0078ef00
 * by the side it stands on. That the two are one type is inferred from the three */
struct WayEnds01367690 { /* derived name */

    WayEnds01367690() {}

    WayEnds01367690(const Float4 &from_, const Float4 &to_) : from(from_), to(to_) {}

    /* derived name: an edge's two points in the order the way is gone, the first one first where
     * `forward` (leaf_00759270.cpp) */
    static WayEnds01367690 ordered(const Float4A &first, const Float4A &second, bool forward);

    Float4A from; /* +0x0 */
    Float4A to;   /* +0x10 */
};

/* derived name: how far `point` stands off the plane whose normal is `side` and which lies
 * `offset` along it. FUN_0078e160 has it four times in line, each time as one chain that starts
 * with the first product less the offset (0x78e59b to 0x78e5a7 and 0x78e5ba to 0x78e5c2 in the
 * first share, 0x78e95e to 0x78e967 and 0x78e97e to 0x78e986 in the second): the sum of the three
 * products is never a value of its own there, so the two readers of one end are two calls of
 * this, not one sum read twice */
inline float offPlane(const Float4 &side, const Float4A &point, float offset)
{
    return point.x * side.x + point.y * side.y + point.z * side.z - offset;
}

/* derived names: the member at +0x1c0 of the object FUN_01367690 resets
 * (leaf_01367690.cpp): five vectors at +0x0, a
 * vector at +0x80, two Names, a counted reference at +0xa0 and plain
 * fields between. The vectors are VECTOR_W, each copied whole
 * as plain floats and stored lane by lane (two 64-bit loads, then four
 * 32-bit stores, read again for each vector). They are the aligned vector:
 * FUN_00758e20 stores those at +0x0, +0x30 and +0x80 whole by aligned moves
 * (0x758f34, 0x758fa0, 0x75923d) and FUN_00759270 loads the first so
 * (0x7593be, 0x759533); that those at +0x10, +0x20 and +0x40, stored lane by
 * lane there, are of the same type is inferred. The fields' meaning is not
 * traced. */
struct Member01367690 {   /* derived name */
    Float4A unknown0;     /* +0x0 */
    WayEnds01367690 ends; /* +0x10, +0x20 */
    Float4A unknown30;    /* +0x30 */
    Float4A unknown40;    /* +0x40 */
    int unknown50;        /* +0x50: 1 where the member is filled (0x75920b) */
    u32 edgeFlags;        /* +0x54: the edge's own (0x759213) */
    int unknown58;        /* +0x58 */
    Name name5c;          /* +0x5c */
    /* +0x60 to +0x7c: one 32-byte store of a constant (0, then six
     * FLT_MAX, then 0) */
    float unknown60;
    float unknown64[6];
    float unknown7c;
    Float4A unknown80;                             /* +0x80 */
    Name name90;                                   /* +0x90 */
    float unknown94;                               /* +0x94 */
    void *unknown98;                               /* +0x98 */
    AtomicRef0045c470<Object016b9108> referencea0; /* +0xa0 */
    void *unknowna8;                               /* +0xa8 */
    void *unknownb0;                               /* +0xb0 */
    /* +0xb8: 1, or whether a side of the owner's is active (FUN_00790260); cleared with the next */
    int unknownb8;
    int unknownbc; /* +0xbc: FUN_0136b4f0's flags of the owner's sides (FUN_00790260) */

    /* derived name: FUN_013618c0 (func_006dbd70.cpp: the vectors are that
     * file's VECTOR_W) */
    void reset();
};

#endif
