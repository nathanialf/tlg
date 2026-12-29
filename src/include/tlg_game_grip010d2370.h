#ifndef TLG_GAME_GRIP010D2370_H
#define TLG_GAME_GRIP010D2370_H

#include "tlg_types.h"

#include "tlg_game_vector.h"

/* derived names: the owner's state, read for its kind only (0x10d23da to 0x10d23f2) */
struct GripState010d2370 {
    int unknown0;
    int kind; /* +0x4 */
};

struct GripModel010d2370 {
    u8 unknown0[0x228];
    const GripState010d2370 *state; /* +0x228 */
};

struct GripOwner010d2370 {
    void *unknown0;
    const GripModel010d2370 *model; /* +0x8 */
};

/* derived name: a list of points, by its first member */
struct Points010d2370 {
    Float4A *points; /* +0x0 */
};

#endif
