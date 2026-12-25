/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_name.h"
#include "tlg_game_query01345900.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_00503360 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 11 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_157057c[18];
extern const char D_157058e[31];
extern const char D_15705ad[31];
extern const char D_15abfbb[7];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15cb21f[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d9e60(D_15c627c);
Name D_57d9e64(D_15c62a5);
Name D_57d9e68(D_15cb5dd, false);
Name D_57d9e6c(D_15cb5e6, false);
Name D_57d9e70;
Name D_57d9e74(D_15cb21f);
Name D_57d9e78(D_15cb5dd, false);
Name D_57d9e7c(D_15abfbb, false);
Name D_57d9e80(D_157057c, false);
Name D_57d9e84(D_157058e, false);
Name D_57d9e88(D_15705ad, false);

/* derived names: one query of kind 2 of the world's scene (its slot 17,
 * under its reader count) along a ray from the point along the direction,
 * with the pointer the caller holds and this unit's VECTOR_W: the
 * distance to what it hits (FLT_MAX for no hit, the fraction negative),
 * the hit's surface when it has an index, and the whole result when asked.
 * FUN_00502600's sibling; called by FUN_004d3fc0 and FUN_004da270. */
// NONMATCHING: module only, 87/194, 887 bytes for 850 in the mini {this, leaf_00502600, leaf_01345900,
// leaf_01331c10} (round 2066C: in this unit, VECTOR_W copied through Float4A's constructor from the
// vector: both halves loaded before the stores, as 0x5028ae/0x502902; the first 84 instructions are
// the base's). Left: GVN's scalar PRE makes the address of the state's counted reference (+0x78) a
// phi when `*hit` is copied (`lea r14, [rbp-0x48]` in both arms); the base reads [rbp-0x48] directly
// after the join (0x502afc), and its release blocks fall through where the build moves one to the end.
float FUN_00502860(Result0134af20 *hit, Surface00502600 *surface, void *const &shape,
                   const Float4A *from, const Float4A *direction) /* derived name */
{
    surface->unknown2 = 0;
    surface->unknown0 = 0;
    State0134b090 state;
    state.part10.rotation0 = *from;
    state.part10.rotation10 =
        Float4A(direction->x + from->x, direction->y + from->y, direction->z + from->z, from->w);
    state.part10.position20 = Float4A(VECTOR_W);
    state.unknown0 = 2;
    state.unknown8 = shape;
    CommandQueue05938c40 *scene = D_5938c40->queue;
    scene->lockRead();
    scene->query(&state);
    scene->unlockRead();
    float distance;
    const float fraction = state.part10.result30.fraction;
    if (fraction < 0.0f) {
        distance = FLT_MAX;
    } else {
        const float x = state.part10.rotation10.x - state.part10.rotation0.x;
        const float y = state.part10.rotation10.y - state.part10.rotation0.y;
        const float z = state.part10.rotation10.z - state.part10.rotation0.z;
        distance = sqrtf(x * x + y * y + z * z) * fraction;
    }
    if (state.part10.result30.hit.index >= 0)
        *surface = state.part10.result30.hit.words.surface;
    if (hit)
        *hit = state.part10.result30;
    return distance;
}
