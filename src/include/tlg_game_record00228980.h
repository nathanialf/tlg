/* src/include/tlg_game_record00228980.h: the record at +0x38 of the object
 * at 0x57c9390 as its update functions read it (FUN_00227660,
 * FUN_00228980 and FUN_002283a0, and FUN_00332910's record at +0x8f8; game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD00228980_H
#define TLG_GAME_RECORD00228980_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_simpleai2ext.h"
#include "tlg_game_object016b85e0.h"

struct Record00228980_8c8; /* derived name; not traced */
struct Object00481ec0;     /* tlg_game_soldiers00481ec0.h */

/* derived names: the record at +0x8f8: a name at +0x28 (FUN_00332910 looks
 * the joint of that name up) and two locked arrays of names the script
 * functions "Ai2GetTricoTailJointNames" (+0x30, lock +0x44) and
 * "Ai2GetTricoTailRagdollNames" (+0x50, lock +0x64) hand over as tables
 * (FUN_003695e0, FUN_003697d0; registered by FUN_002212a0, 0x223951 and
 * 0x223967) */
struct Record00228980_8f8 { /* derived name */
    u8 unknown0[0x28];
    Name name28;                        /* +0x28 */
    Array01343a80<Name> tailJointNames; /* +0x30 */
    u8 unknown48[0x8];
    Array01343a80<Name> tailRagdollNames; /* +0x50 */
};

static_assert(offsetof(Record00228980_8f8, tailRagdollNames) == 0x50, "Record00228980_8f8");

/* derived names: the record: its components at +0x28 (SimpleAi2Ext, whose
 * constructor hands each one to the record, FUN_00228490 at 0x42c9f7) and
 * two records it hands the time to */
struct Record00228980 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<SimpleAi2Ext *> components; /* +0x28 */
    u8 unknown40[0x888];
    Record00228980_8c8 *unknown8c8; /* +0x8c8 */
    u8 unknown8d0[0x28];
    Record00228980_8f8 *unknown8f8; /* +0x8f8 */
    Object00481ec0 *unknown900;     /* +0x900: the holder of the soldiers */
};

#endif
