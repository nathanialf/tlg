/* src/include/tlg_game_segment0135ead0.h: the segment of an Object016cb318
 * set in the file's own VECTOR_W, for the files that hold one (game region;
 * docs/TARGETS.md). Every name here is derived.
 *
 * Included only by files that include tlg_game_vector.h already, as
 * tlg_game_jointpoint.h is: the functions are static, so each file's copy
 * reads that file's VECTOR_W. */
#ifndef TLG_GAME_SEGMENT0135EAD0_H
#define TLG_GAME_SEGMENT0135EAD0_H

#include "tlg_math.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_vector.h"

/* derived names: sets the drawer's segment, colour and kind (1418 bytes,
 * not written): the three vectors copied whole by aligned moves (0x135ec88
 * to 0x135ecb5), the kind kept at +0x1c0, the counted object swapped into
 * +0x1c8. The drawer is a camera's Object016cb318 (one of two in
 * FUN_00719c40's object, +0x2700 and +0x2900; the third at +0x530 of
 * PointingCamera), its sphere at +0x1e0 (tlg_game_object0135e680.h) */
void FUN_0135ead0(Object016cb318 *drawer, const Float4A &from, const Float4A &to,
                  const Float4A &colour, int kind, void *owner, int unknown,
                  int unknown2); /* derived name */

/* derived name: the drawer's segment set in this file's VECTOR_W, taken as
 * four plain floats and made the aligned vector the function asks for (both
 * 64-bit halves read, then the four stores: 0x691747, 0x725fee and
 * 0x726011; its slot lies above the two ends', which the caller makes) */
static inline void setSegment(Object016cb318 *drawer, const Float4A &from, const Float4A &to,
                              int kind, void *owner, int unknown2) /* derived name */
{
    FUN_0135ead0(drawer, from, to, Float4(VECTOR_W), kind, owner, 0, unknown2);
}

/* derived name: the detector's shape sent from one point to another without being turned: the rotation
 * is made here, behind the filter (0xb08d39, then 0xb08d4b), and its slot lies above the caller's own
 * (0xb08d3f: -0x40 over -0x50 to -0xa0). FUN_00b07b90 asks the same detector so at 0xb0825f, 0xb08673 and
 * 0xb0892c, its three rotations in one slot, -0xf0 */
static inline void detectUnturned(Object016cb318 *detector, const Float4A &from, const Float4A &to,
                                  int filter, void *owner, int mask,
                                  int immediate) /* derived name */
{
    FUN_0135ead0(detector, from, to, Float4A(0.0f, 0.0f, 0.0f, 1.0f), filter, owner, mask,
                 immediate);
}

/* derived names: the detector's question (tlg_game_object0135e680.h). NOT written: the way without
 * `immediate`, where the sphere's instance leaves a command for the scene (0x135edb2 to 0x135f046) */
template <class Shape>
void Detector0135e680<Shape>::detect(const Float4A &from, const Float4A &to,
                                     const Float4A &rotation, int filter, Object016b9108 *owner,
                                     int mask, int immediate)
{
    unknown1c0 = filter;
    held1c8.set(owner);
    mask1d0 = mask;
    if (mask || held1c8.get()) {
        FUN_0135f390(&statea0.path10);
        statea0.path10.unknown0 = from;
        statea0.path10.unknown10 = to;
        statea0.path10.rotation = rotation;
        unknown1c4 = 1;
    } else {
        state10.part10.reset();
        state10.part10.rotation0 = from;
        state10.part10.rotation10 = to;
        state10.part10.position20 = rotation;
        unknown1c4 = 0;
    }
    if (immediate && held1e0.get()->body) {
        if (unknown1c4) {
            statea0.unknown0 = filter;
            statea0.unknown8 = held1e0.get();
            CommandQueue05938c40 *scene = D_5938c40->queue;
            scene->lockRead();
            scene->query(&statea0);
            scene->unlockRead();
            pick1d4.choose(&statea0.path10, held1c8.get(), mask1d0);
        } else {
            state10.unknown0 = filter;
            state10.unknown8 = held1e0.get();
            CommandQueue05938c40 *scene = D_5938c40->queue;
            scene->lockRead();
            scene->query(&state10);
            scene->unlockRead();
        }
    }
}

#endif
