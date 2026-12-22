/* src/include/tlg_game_element013742e0.h: the 16-byte element of the
 * arrays whose destructor is FUN_013742e0 (leaf_013742e0.cpp) (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ELEMENT013742E0_H
#define TLG_GAME_ELEMENT013742E0_H

#include "tlg_game_node.h"
#include "tlg_game_object016b06b0.h"
#include "tlg_math.h"

/* derived names: a pointer to the function that gives the point of a water
 * target's surface under a position (FUN_0136afd0 is the one at 0x57adf60) */
typedef Float4A (*SurfacePoint013742e0)(void *object, const float *vector);

/* derived names: a water target counted, and where the pointer to its
 * surface's function is kept. FUN_00900dc0 lists the objects of the type at
 * 0x581fa40, which the registration names CustomWaterTarget
 * (tlg_game_object016b06b0.h), and stores 0x57adf60 at +0x8 (0x900edc). */
struct Element013742e0 {                /* derived name */
    Ref00503fb0<Object016b06b0> target; /* +0x0 */
    SurfacePoint013742e0 *surfacePoint; /* +0x8 */
};

#endif
