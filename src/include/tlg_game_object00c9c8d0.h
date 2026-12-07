/* src/include/tlg_game_object00c9c8d0.h: the object FUN_00c9c8d0 sets a
 * vector of (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00C9C8D0_H
#define TLG_GAME_OBJECT00C9C8D0_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the object FUN_00c9c8d0 is called on (by FUN_00301810,
 * FUN_00364a10, FUN_0036ba10, FUN_008380b0 and FUN_00b1fa70, which read the
 * array's count at +0x180 and its vectors before the call); a counted node
 * (FUN_00b1fa70 reaches it through Object01392720's array of counted
 * references at +0x58); its class is not traced */
class Object00c9c8d0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x154];
    Array05943280<Float4A> values; /* +0x178 */
};

static_assert(offsetof(Object00c9c8d0, values) == 0x178, "Object00c9c8d0::values");

/* sets the vector at an index, the array made long enough first
 * (leaf_00c9c8d0.cpp) */
void FUN_00c9c8d0(Object00c9c8d0 *self, int index, const Float4A &value); /* derived name */

#endif
