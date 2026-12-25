/* src/include/tlg_game_pathstate016cb318.h: a path between two points and the state of its query,
 * for the detectors that hold one (tlg_game_object0135e680.h) and the world's scene that answers it
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PATHSTATE016CB318_H
#define TLG_GAME_PATHSTATE016CB318_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: a path's entries, 64 bytes each, aligned 16, the reference at +0x38 (0x135f4e0: `shl rax,
 * 6; mov r15, [rcx+rax+0x38]`; the block made with alignment 16 in FUN_0135f390). An entry is what a part's
 * query fills in: FUN_007204d0 reads the normal, the fraction, the int, the 16 bytes and the object at one
 * set of offsets, whichever of the two it goes by (0x722271, 0x7222f7, 0x7226c5, 0x72271f) */
typedef Array05943280<Result0134af20> Object0135f4e0;

/* derived names: the part of Object016cb318 from +0xb0 (FUN_0135f390 is
 * called with its address: 0x6156ff, 0x723484, 0x723609, 0x7238b1,
 * 0x135ec83): two points the entries' values are taken between (+0x0 and
 * +0x10), the turn on the way, the entries at +0x30 and a pointer at +0x48 */
struct Object0135f390 /* derived name */
{
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    Float4A rotation;  /* +0x20: the turn the shape has on the way (0x135ecb5, 0x7238e3) */
    /* +0x30: with its lock (+0x44, cleared at 0x6156de) */
    Array01343a80<Result0134af20> entries30;
    void *unknown48; /* +0x48 */
};

/* FUN_0135f390 (leaf_0135f390.cpp): the path's pointer cleared and its
 * entries emptied to no capacity */
void FUN_0135f390(Object0135f390 *object);

/* derived names: the state of a path's query, State0134b090's shape over
 * the path: an int, a pointer and the path at +0x10, reset by the
 * constructor (0x6156e9 to 0x6156ff). 0x60 bytes. */
struct PathState016cb318 { /* derived name */

    PathState016cb318()
    {
        unknown0 = 0;
        unknown8 = 0;
        FUN_0135f390(&path10);
    }

    int unknown0;          /* +0x0 */
    void *unknown8;        /* +0x8 */
    Object0135f390 path10; /* +0x10: its entries at +0x40 */
};

static_assert(sizeof(PathState016cb318) == 0x60, "PathState016cb318");

#endif
