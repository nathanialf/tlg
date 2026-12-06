/* src/include/tlg_game_object009690d0.h: an object that fills the slots of
 * its target (game region; docs/TARGETS.md). derived names throughout. The
 * target at +0x10 holds five arrays of counted references (+0x1e8, +0x200,
 * +0x218, +0x230 and +0x248), each slot replaced by exchange (FUN_009690d0,
 * FUN_00969250, FUN_00969330, FUN_009694b0, FUN_00969670: one function for
 * each array, all five called from FUN_00969e90) and each array sized by
 * FUN_0138c8d0, the clear of Object0134f620 (FUN_00cca460); at +0x50,
 * +0x58, +0x78 and +0x60, the object four of the arrays' slots fall back
 * to. Neither class is traced further. */
#ifndef TLG_GAME_OBJECT009690D0_H
#define TLG_GAME_OBJECT009690D0_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"

/* what a slot refers to */
class Base009690d0 : public Object016b9108 /* derived name */
{
};

/* what goes into a slot: a class over the slot's (`cmp rsi, rbx` at
 * 0x969124: the pointer converted where it is exchanged and compared) */
class Value009690d0 : public Base009690d0 /* derived name */
{
};

/* the object an Object009690d0 fills (FUN_00cca460 sizes its five arrays,
 * FUN_009690d0, FUN_00969250, FUN_00969330, FUN_009694b0 and FUN_00969670
 * each fill one) */
struct Target009690d0 { /* derived name */
    u8 unknown0[0x50];
    Value009690d0 *default50; /* +0x50: what an empty slot of the array at +0x1e8 gets */
    Value009690d0 *default58; /* +0x58: the same for +0x218 */
    Value009690d0 *default60; /* +0x60: the same for +0x248 */
    u8 unknown68[0x10];
    Value009690d0 *default78; /* +0x78: the same for +0x230 */
    u8 unknown80[0x168];
    Object0134f620 slots1e8; /* +0x1e8 */
    Object0134f620 slots200; /* +0x200 */
    Object0134f620 slots218; /* +0x218 */
    Object0134f620 slots230; /* +0x230 */
    Object0134f620 slots248; /* +0x248 */
    u8 unknown260[0x58];
    int unknown2b8; /* +0x2b8: raised by FUN_00969e90 in its modes 3 and 4 */
};

/* the five arrays given a new size (leaf_00cca460.cpp, a draft) */
void FUN_00cca460(Target009690d0 *target, unsigned size); /* derived name */

struct Object009690d0 { /* derived name */
    u8 unknown0[0x10];
    Target009690d0 *target; /* +0x10 */
    int state18;            /* +0x18: 0 to 3, the mode FUN_00969e90 fills the target in */
    u8 unknown1c[0x54];
    int unknown70; /* +0x70: whether a slot other than the first, or an object, was set last (FUN_009694b0) */
};

/* each puts an object in slot `index` of one of the target's arrays */
void FUN_009690d0(Object009690d0 *self, Value009690d0 *value, int index); /* derived name */
void FUN_00969250(Object009690d0 *self, Value009690d0 *value, int index); /* derived name */
void FUN_00969330(Object009690d0 *self, Value009690d0 *value, int index); /* derived name */
void FUN_009694b0(Object009690d0 *self, Value009690d0 *value, int index); /* derived name */
void FUN_00969670(Object009690d0 *self, Value009690d0 *value, int index); /* derived name */

#endif
