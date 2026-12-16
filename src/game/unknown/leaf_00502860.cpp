/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_query01345900.h"
#include "tlg_libc.h"

extern Float4 D_57d9d30; /* derived name: the query's third vector */

/* derived names: one query of kind 2 of the world's scene (its slot 17,
 * under its reader count) along a ray from the point along the direction,
 * with the pointer the caller holds and the vector at 0x57d9d30: the
 * distance to what it hits (FLT_MAX for no hit, the fraction negative),
 * the hit's surface when it has an index, and the whole result when asked.
 * FUN_00502600's sibling; called by FUN_004d3fc0 and FUN_004da270. */
// NONMATCHING: 9/191, 855 bytes against 850 (round 1603S, single-unit mini; 1 compile). The order of
// the body is the base's (FUN_00502600's with the kind-2 state and slot 17, the result copied member
// by member, the state's reference released). Left: the state's address is formed once and kept in
// r14 (`lea r14, [rbp-0xc0]`) where the base forms it at each call (`lea rdi` for the constructor,
// `lea rsi` for the query: two frame objects in one slot, cookbook 16420) and keeps the surface in
// r14, which moves every register after it; and the vector at 0x57d9d30 is one aligned 16-byte load
// here where the base reads it as two qwords and stores four dwords (cookbook 36947's widening).
// Round 1918C (the reader count through Scene05938c40::lockRead / unlockRead, module only): 23/191, 839 bytes
// in the mini {this, leaf_01345900, leaf_01331c10}: first residual the arguments' registers (from in rbx,
// direction in r12 here; the base r12, rbx: 0x502888).
float FUN_00502860(Result0134af20 *hit, Surface00502600 *surface, void *const &shape,
                   const Float4A *from, const Float4A *direction) /* derived name */
{
    surface->unknown2 = 0;
    surface->unknown0 = 0;
    State0134b090 state;
    state.part10.rotation0 = *from;
    state.part10.rotation10 =
        Float4A(direction->x + from->x, direction->y + from->y, direction->z + from->z, from->w);
    state.part10.position20 = D_57d9d30;
    state.unknown0 = 2;
    state.unknown8 = shape;
    Scene05938c40 *scene = D_5938c40->scene;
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
        *surface = state.part10.result30.hit.surface;
    if (hit)
        *hit = state.part10.result30;
    return distance;
}
