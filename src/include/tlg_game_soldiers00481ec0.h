/* src/include/tlg_game_soldiers00481ec0.h: the holder of the soldiers, the
 * object at +0x900 of the game's world (game region; docs/TARGETS.md), apart
 * from tlg_game_object00481ec0.h so that a file with another view of the
 * object at 0x57c9390 can walk the soldiers. Every name here is derived. */
#ifndef TLG_GAME_SOLDIERS00481EC0_H
#define TLG_GAME_SOLDIERS00481EC0_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00431030.h"

struct Manager004ae010; /* tlg_game_target004ad600.h */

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
    u8 unknown0[0x8];
    Object00431030 *unknown8;                            /* +0x8: FUN_00467000's second choice */
    Object00431030 *unknown10;                           /* +0x10: FUN_00467000's first choice */
    Array05943280<Ref00503fb0<Object00431030>> soldiers; /* +0x18 */
    int count30;                                         /* +0x30 */
    int next34;                                          /* +0x34 */
    u8 unknown38[0x14];
    float unknown4c; /* +0x4c: a length FUN_004b3630 halves; nothing below 0 counts; not traced */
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

#endif
