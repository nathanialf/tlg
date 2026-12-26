/* src/include/tlg_game_bodyparams00726d00.h: the rigid-body parameters that a character's clip
 * picks by its name, gathered by FUN_00726d00 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_BODYPARAMS00726D00_H
#define TLG_GAME_BODYPARAMS00726D00_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016cb958.h"

/* derived names: an entry of the table FUN_00719c40 makes for the call (16 buckets, entries of
 * 0x18 bytes: 0x71e57c, 0x71e587): a rigid body's parameters under its name */
struct BodyParams00726d00 {   /* derived name */
    u32 hash;                 /* +0x0 */
    Name name;                /* +0x4 */
    Object016cb958 *value;    /* +0x8 */
    BodyParams00726d00 *next; /* +0x10 */
};

/* derived name: leaf_00726d00.cpp; called at 0x71e5b5. The clip is the animation's own
 * (0x71b6f2, kept at [rsp + 0x40] to 0x71e37b): its name at +0x28 picks the group */
void FUN_00726d00(Object016ac7c8 *self, const CustomAnimationClip *clip,
                  Array01343a80<Object016cb958 *> *found,
                  NameTable<BodyParams00726d00, 16> *byName);

#endif
