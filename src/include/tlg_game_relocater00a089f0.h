/* src/include/tlg_game_relocater00a089f0.h: the rigid bodies' relocater
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RELOCATER00A089F0_H
#define TLG_GAME_RELOCATER00A089F0_H

#include <stddef.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the relocater (RBRelocateExt's script functions,
 * leaf_00a089f0.cpp): the node at +0x28, its rotation (+0x140) and point
 * (+0x120) taken by RBRelocater_Prepare (+0x60, +0x70) and whether they were
 * (+0x80); the rigid bodies registered, moved with the node by
 * RBRelocater_Do (FUN_00b48a80) */
class Relocater00a089f0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x18];
    /* +0x48: the rigid bodies registered, a locked array: FUN_00b48a80
     * takes its lock (+0x5c: `lock cmpxchg [r14+0x5c]` at 0xb48b73) */
    Array01343a80<Ref00503fb0<Object01343880>> bodies;
    Float4A unknown60; /* +0x60 */
    Float4A unknown70; /* +0x70 */
    int unknown80;     /* +0x80 */
};

static_assert(offsetof(Relocater00a089f0, bodies) == 0x48 &&
                  offsetof(Relocater00a089f0, unknown80) == 0x80,
              "Relocater00a089f0");

#endif
