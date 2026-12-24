/* src/include/tlg_game_box00ff2bf0.h: a box by two corners, which
 * FUN_00ff2bf0 makes about a pose and FUN_010532f0 about each triangle (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_BOX00FF2BF0_H
#define TLG_GAME_BOX00FF2BF0_H

#include "tlg_types.h"
#include "tlg_game_aimslot00fef530.h"
#include "tlg_math.h"

/* derived names: a box by its lowest and highest corners, each on 16 bytes
 * (FUN_010532f0 asks the heap for an array of them at that alignment,
 * 0x1053e19 and 0x1053e2a) */
struct Box00ff2bf0 { /* derived name */

    Box00ff2bf0() : low(1e9f, 1e9f, 1e9f, 1.0f), high(-1e9f, -1e9f, -1e9f, 1.0f) {}

    /* the box of one point, its w kept in both corners (0x1053f09, stored at
     * 0x105413e and 0x1054158); that it is a constructor is inferred */
    explicit Box00ff2bf0(const Float4A &point) : low(point), high(point) {}

    void add(float x, float y, float z) /* derived name */
    {
        low = Float4A(least(x, low.x), least(y, low.y), least(z, low.z), low.w);
        high = Float4A(greatest(x, high.x), greatest(y, high.y), greatest(z, high.z), high.w);
    }

    static float least(float a, float b) /* derived name */
    {
        return b < a ? b : a;
    }

    static float greatest(float a, float b) /* derived name */
    {
        return b > a ? b : a;
    }

    /* its corners moved out, the highest first (0x1053f5c to 0x1053fa6 as well) */
    void grow(float x, float y, float z) /* derived name */
    {
        add(high.x + x, high.y + y, high.z + z);
        add(low.x - x, low.y - y, low.z - z);
    }

    /* the two have a point in common: the same two tests for each lane in turn (0x1054bc2 to
     * 0x1054c05). Where the other box is an array's element both corners' addresses are made once,
     * ahead of the lanes (0x1054bcd with 0x1054bd2, 0x1054bea and 0x1054c00; 0x1054bdc with
     * 0x1054bdf and 0x1054bf5); that the lanes are a loop's is inferred from that */
    bool meets(const Box00ff2bf0 &other) const /* derived name */
    {
        for (int i = 0; i < 3; ++i) {
            if (high[i] < other.low[i] || low[i] > other.high[i])
                return false;
        }
        return true;
    }

    /* the box a node's state gives, moved to the node, lies outside this one:
     * the node's lanes are read at the node's own address (0xff31f6), not
     * through the reference to its position its caller names before (0xff3295);
     * both corners are made before the first test (the base's tests, 0xff31f6 to
     * 0xff328f, are x low and then the other five backwards) */
    bool misses(const Object016b85e0 &node, const State00ff5660 &state) const /* derived name */
    {
        const Float4 lowest(node.unknown120.x + state.low.x, node.unknown120.y + state.low.y,
                            node.unknown120.z + state.low.z, 1.0f);
        const Float4 highest(node.unknown120.x + state.high.x, node.unknown120.y + state.high.y,
                             node.unknown120.z + state.high.z, 1.0f);
        return lowest.x > high.x || lowest.y > high.y || highest.x < low.x || highest.y < low.y ||
               lowest.z > high.z || highest.z < low.z;
    }

    Float4A low;
    Float4A high;
};

#endif
