/* src/include/tlg_game_object009690d0.h: an object that fills the slots of
 * its target (game region; docs/TARGETS.md). derived names throughout. The
 * target at +0x10 is a particle's material (tlg_game_object016b91f0.h: the
 * constructor 0xcc9fa0 sizes the arrays through FUN_00cca460 too, 0xcca456)
 * and holds five arrays of counted references (+0x1e8, +0x200,
 * +0x218, +0x230 and +0x248), each slot replaced by exchange (FUN_009690d0,
 * FUN_00969250, FUN_00969330, FUN_009694b0, FUN_00969670: one function for
 * each array, all five called from FUN_00969e90) and each array sized by
 * FUN_0138c8d0, the clear of Object0134f620 (FUN_00cca460); at +0x50,
 * +0x58, +0x78 and +0x60, the object four of the arrays' slots fall back
 * to. This class is not traced further. */
#ifndef TLG_GAME_OBJECT009690D0_H
#define TLG_GAME_OBJECT009690D0_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b91f0.h"

/* what a slot refers to */
class Base009690d0 : public Object016b9108 /* derived name */
{
};

/* what goes into a slot: a class over the slot's (`cmp rsi, rbx` at
 * 0x969124: the pointer converted where it is exchanged and compared) */
class Value009690d0 : public Base009690d0 /* derived name */
{
};

struct Object009690d0 { /* derived name */
    u8 unknown0[0x10];
    Object016b91f0 *target; /* +0x10: the material it fills */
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
