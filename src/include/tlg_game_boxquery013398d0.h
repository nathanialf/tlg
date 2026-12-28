/* src/include/tlg_game_boxquery013398d0.h: a query of the physics by a box (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_BOXQUERY013398D0_H
#define TLG_GAME_BOXQUERY013398D0_H

#include "tlg_game_heaparray0029ce80.h"
#include "tlg_game_node.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_math.h"

/* derived names: a box by its lowest and its highest corner; empty from its constructor (0x1339fc1:
 * one 32-byte constant) */
struct Box013398d0 { /* derived name */

    Box013398d0() : low(1e9f, 1e9f, 1e9f, 1.0f), high(-1e9f, -1e9f, -1e9f, 1.0f) {}

    Box013398d0(const Float4A &low_, const Float4A &high_) : low(low_), high(high_) {}

    /* copied float by float through the subscript, as Matrix01343890: eight moves into an array's
     * element (0x2089ac to 0x2089ea in FUN_00208910), one 32-byte move into a command (0x2080a9 in
     * FUN_00207e70, 0x740ff5 in FUN_0073ea20) */
    Box013398d0(const Box013398d0 &o)
    {
        for (int i = 0; i < 4; ++i)
            low[i] = o.low[i];
        for (int i = 0; i < 4; ++i)
            high[i] = o.high[i];
    }

    /* derived name: made to hold a point (0x133afa6 to 0x133b026: each compare has the box's side
     * first). Defined in the grid's file (leaf_0021e350.cpp); that it is no inline function is
     * inferred, from the order of three additions its caller makes behind it (0x133b08d) */
    void extend(float x, float y, float z);

    /* derived name: made the box about a place, half its size to each side (0x206e5a to 0x206e94 in
     * FUN_00206df0, 0x2076f2 to 0x20774b in FUN_002075e0). Defined beside extend(); that it is no
     * inline function is inferred from the high corner's sums, the size ahead of the place in all
     * three (0x2076fe to 0x207706): the order of the loads in a function of its own */
    void setAround(const Float4A &place, const Float4A &half);

    Float4A low;  /* +0x0 */
    Float4A high; /* +0x10 */
};

/* derived names: the components a box touches (slot 18 of the physics' queue, 0x133a174). Its
 * constructor empties it once more (0x133a012 to 0x133a0dc: the box zero, the mask, the array and
 * its block) */
struct BoxQuery013398d0 { /* derived name */

    BoxQuery013398d0()
    {
        clear();
    }

    void clear() /* derived name */
    {
        box.low.set(0.0f, 0.0f, 0.0f, 0.0f);
        box.high.set(0.0f, 0.0f, 0.0f, 0.0f);
        mask = 0;
        found.clearOwned();
    }

    Box013398d0 box; /* +0x0 */
    int mask;        /* +0x20 */
    u8 unknown24[0x4];
    HeapArray0029ce80<Object01343880 *> found; /* +0x28 */
};

/* derived names: the faces of one body a box meets (slot 19 of the physics' queue, 0x21eb10). Its
 * constructor empties it once more (0x21ea43 to 0x21eaa9: the box zero, the mask, then the array) */
struct FaceQuery0021e920 { /* derived name */

    FaceQuery0021e920()
    {
        clear();
    }

    void clear() /* derived name */
    {
        box.low.set(0.0f, 0.0f, 0.0f, 0.0f);
        box.high.set(0.0f, 0.0f, 0.0f, 0.0f);
        mask = 0;
        faces.clear(0);
    }

    Box013398d0 box; /* +0x0 */
    int mask;        /* +0x20 */
    u8 unknown24[0x4];
    Object01343880 *body;               /* +0x28: not set by the constructor */
    Array01343a80<Entry01347230> faces; /* +0x30 */
};

#endif
