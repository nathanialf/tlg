/* src/include/tlg_game_object01367690.h: the object at +0x53c0 of the body
 * Object00774560 holds: a way along edges, walked for a point (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01367690_H
#define TLG_GAME_OBJECT01367690_H

#include "tlg_game_array.h"
#include "tlg_game_member01367690.h"
#include "tlg_game_node.h"
#include "tlg_game_object0136b4f0.h"
#include "tlg_game_pair00777d30.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_types.h"

/* derived names: a 16-byte element of the array at +0x298: a counted
 * reference at +0x8, dropped by FUN_01367690; the rest is not traced */
struct Element01367690 { /* derived name */
    u8 unknown0[0x8];
    Ref00503fb0<Object016b9108> reference; /* +0x8 */
};

/* derived names: the walker's elements and its edges behind them, one record: FUN_007a5270 is handed
 * the address of the whole (the walker's +0x298, 0x78f2fd) and reads the edges at +0x18 of it
 * (0x7a52a2). The edges are inferred to be borrowed: the reset drops no edge's support
 * (FUN_01367690) */
struct Edges007a5270 { /* derived name */
    Array05943280<Element01367690> elements;
    PathPoint00b0bbf0 *edges; /* +0x18 */
    unsigned edgeCount; /* +0x20: the number of the edges, cleared by the reset (FUN_01367690) */

    /* derived name: the same for a value and an object both read ahead of the edges, the value first
     * (FUN_00797d40, 0x797db0 to 0x797dfa; FUN_00799560, 0x799598 on) */
    int indexOfSupport(u64 value, const Object016b9108 *object) const
    {
        for (unsigned i = 0; i < edgeCount; ++i)
            if (edges[(int)i].support.is(value, object))
                return i;
        return -1;
    }

    /* derived names: the index of the edge whose support is what `object` holds and `value`, or -1:
     * the held object is read ahead of the edges, both behind the number's test (0x78eab3 to
     * 0x78eb04, 0x78efcd to 0x78efdd), and the support's own object is compared first (0x78eaeb) */
    template <class Holder> int indexOfEdge(u64 value, const Holder &object) const
    {
        for (unsigned i = 0; i < edgeCount; ++i) {
            const Object016b9108 *held = object.get();
            if (edges[(int)i].support.is(value, held))
                return i;
        }
        return -1;
    }

    /* derived name: the same for a link's own pair, handed over by reference. FUN_0079b9f0's loop reads
     * the held object, the edges and the value in this order (0x79ba67, 0x79ba6e, 0x79ba83); the search
     * written in place there, and the one above with its operands named ahead, do not give that order */
    int indexOfEdge(const Pair00777d30 &link) const
    {
        for (unsigned i = 0; i < edgeCount; ++i) {
            const Object016b9108 *held = link.held8.get();
            if (edges[(int)i].support.is(link.unknown0, held))
                return i;
        }
        return -1;
    }
};

/* derived names: the walker: flags at +0x2, an id at +0x8, two sides at
 * +0x30, where its answers go at +0x1c0, a reach at +0x28c and its edges at
 * +0x2b0. FUN_01367690 resets it (leaf_01367690.cpp); the body's at +0x53c0
 * is walked by FUN_00790260 (0x790345: the edges at +0x5670, 0x790484: the
 * member at +0x5580) */
struct Object01367690 { /* derived name */

    void FUN_00758e20(Member01367690 *target, int index, const PathPoint00b0bbf0 *edge,
                      const Float4A &a, const Float4A &b, const Float4A &c,
                      const Float4A &d); /* derived name */
    void FUN_00759270(Member01367690 *target, int index, const PathPoint00b0bbf0 *edge,
                      const Float4A &a, const Float4A &b, const Float4A &c,
                      const Float4A &d); /* derived name */

    /* +0x0: what the character's step leaves of its sensorAvailableFlags (FUN_00719c40); bit 20 makes
     * FUN_00790260 ask the sides */
    int sensorFlags; /* derived name */
    u8 unknown4[0x4];
    int id; /* +0x8 */
    /* +0xc: the length of one step along an edge: FUN_0078e160 counts the way gone and an edge's
     * whole length in it (0x78e6a8, 0x78e728, 0x78ea5b) */
    float step;
    u8 unknown10[0x20];
    Object0136b4f0 sides30; /* +0x30: read by FUN_0136b4f0 */
    u8 unknown1b0[0x10];
    Member01367690 member1c0; /* +0x1c0 */
    u8 unknown280[0xc];
    float reach; /* +0x28c */
    u8 unknown290[0x8];
    Edges007a5270 route; /* +0x298: its edges at +0x2b0 */
    u8 unknown2c0[0x14];
    /* +0x2d4: the reach FUN_007a5d90 is asked with beside the edges, 0x24 behind them as the body's
     * +0x46f4 is behind its path at +0x46d0; read through the walker's own register (0x78f310, the
     * edges' at 0x78f309) */
    float edgeReach; /* derived name */
};

#endif
