/* src/include/tlg_game_object00481ec0.h: the holder of the soldiers
 * (FUN_00481a70 adds one, FUN_00481ec0 takes one off, FUN_00481c10 puts one
 * in a group by name) (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT00481EC0_H
#define TLG_GAME_OBJECT00481EC0_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00431030.h"
#include "tlg_game_target004ad600.h"

/* derived names: what the holder's +0x50 points to: at its +0x18 the
 * record whose mask at +0x570 has a bit per soldier */
struct Mask00481ec0 { /* derived name */
    u8 unknown0[0x570];
    u64 mask570; /* +0x570 */
};

struct Object00481ec0_50 { /* derived name */
    u8 unknown0[0x18];
    Mask00481ec0 *unknown18; /* +0x18 */
};

/* derived names: the holder of the soldiers FUN_00431030 hands itself to
 * (the record at +0x900 of the record at +0x38 of the object at 0x57c9390):
 * its references at +0x18 (FUN_00481a70 appends to them), a count at
 * +0x30, the base of the soldiers' numbers at +0x34 (it goes up by 32), the
 * manager at +0x88, the group of the soldiers without a name of their own
 * at +0xa8, the named groups at +0xb0 (FUN_00481c10), a mask with a bit per
 * soldier at +0x148 and a count at +0x150 */
struct Object00481ec0 { /* derived name */
    u8 unknown0[0x18];
    Array05943280<Ref00503fb0<Object00431030>> soldiers; /* +0x18 */
    int count30;                                         /* +0x30 */
    int next34;                                          /* +0x34 */
    u8 unknown38[0x18];
    Object00481ec0_50 *unknown50; /* +0x50 */
    u8 unknown58[0x30];
    Manager004ae010 *unknown88; /* +0x88 */
    u8 unknown90[0x18];
    Record00458fe0 *record;                 /* +0xa8 */
    Array05943280<Record00458fe0 *> groups; /* +0xb0 */
    u8 unknownc8[0x80];
    u64 mask148;  /* +0x148 */
    int count150; /* +0x150 */
};

static_assert(offsetof(Object00481ec0, record) == 0xa8 &&
                  offsetof(Object00481ec0, groups) == 0xb0 &&
                  offsetof(Object00481ec0, mask148) == 0x148,
              "Object00481ec0");

/* the soldier put in the group of the name, the group made when there is
 * none (leaf_00481c10.cpp) */
void FUN_00481c10(Object00481ec0 *holder, Object00431030 *soldier,
                  const Name &name); /* derived name */

#endif
