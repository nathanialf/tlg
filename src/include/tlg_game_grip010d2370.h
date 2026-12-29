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

/* derived name: a point moved by a direction, its w kept (defined in func_00f509e0.cpp beside relativeTo; used by
 * FUN_012de1e0 at 0x12de280 and by FUN_010d2370 at 0x10d2410; the point's x and y are the sums' first operands
 * there, 0x12de288 and 0x12de28c) */
Float4A offsetBy(const Float4A &point, const Float4A &v);

#endif
