/* src/include/tlg_game_object00b0a9f0.h: the objects whose functions fill
 * the tables at 0x16b48f0 and 0x5802f08 (game region; docs/TARGETS.md).
 * derived names throughout. */
#ifndef TLG_GAME_OBJECT00B0A9F0_H
#define TLG_GAME_OBJECT00B0A9F0_H

#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_value004af700.h"

/* derived names: a point or a mark of the owner and the object's offset:
 * three floats and an int, copied whole (FUN_00b0acf0 and FUN_00b0adf0 move
 * the last lane through an integer register: `mov edx, [rdx]; mov [rdi +
 * 0x1c], edx`). A 16-byte aligned type: FUN_00b0ac30 copies one with aligned
 * moves (`vmovaps xmm0, [rdx + 0xf0]; vmovaps [r14 + 0x10], xmm0`, 0xb0ac30),
 * and every instance sits at a 16-byte offset (the owner's +0x3ad0, +0x4140,
 * +0x4ba0, +0x5580, +0x5b30, +0x5e30, +0x6290; the object's +0x10; the
 * mover's +0xf0). */
struct alignas(16) Mark00b0a9f0 { /* derived name */
    float x, y, z;
    int id;
};

/* derived names: the owner a reference points to, as the functions read
 * it: its node at +0x28, a mode at +0x2550 that picks one of four marks
 * (FUN_00b0acf0) and three points each with an int before it that tells
 * whether it is set (FUN_00b0adf0, FUN_00b0ae70, FUN_00b0b550). The rest is
 * not traced. */
struct Owner00b0a9f0 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *body; /* +0x28 */
    u8 unknown30[0x520 - 0x30];
    float turnRate; /* +0x520: degrees a second at most (FUN_00b0a9f0, 0xb0ab78) */
    u8 unknown524[0xae8 - 0x524];
    unsigned flagsae8; /* +0xae8: bit 0x20 tested by FUN_00b09d20 (0xb09f3a) */
    u8 unknownaec[0xb64 - 0xaec];
    float slideSpeed; /* +0xb64: down a slope; negative, the limits' (FUN_00b0a4f0, 0xb0a635) */
    u8 unknownb68[0x14e0 - 0xb68];
    Float4A rotation14e0; /* +0x14e0: its up the slope's normal (0xb0a523 to 0xb0a5a2) */
    u8 unknown14f0[0x20e0 - 0x14f0];
    int hasNormal; /* +0x20e0: the next one is set (0xb0a5a8) */
    u8 unknown20e4[0x2110 - 0x20e4];
    Float4A normal; /* +0x2110: the slope's (0xb0a5b5) */
    u8 unknown2120[0x2550 - 0x2120];
    int mode; /* +0x2550 */
    u8 unknown2554[0x3ad0 - 0x2554];
    Mark00b0a9f0 fifthMark; /* +0x3ad0 */
    u8 unknown3ae0[0x4130 - 0x3ae0];
    int firstSet; /* +0x4130 */
    u8 unknown4134[0xc];
    Mark00b0a9f0 firstPoint; /* +0x4140 */
    u8 unknown4150[0x4ba0 - 0x4150];
    Mark00b0a9f0 secondMark; /* +0x4ba0 */
    u8 unknown4bb0[0x5580 - 0x4bb0];
    Mark00b0a9f0 firstMark; /* +0x5580 */
    u8 unknown5590[0x5b24 - 0x5590];
    int secondSet; /* +0x5b24 */
    u8 unknown5b28[0x8];
    Mark00b0a9f0 secondPoint; /* +0x5b30 */
    u8 unknown5b40[0x5e30 - 0x5b40];
    Mark00b0a9f0 fourthMark; /* +0x5e30 */
    u8 unknown5e40[0x6280 - 0x5e40];
    int thirdSet; /* +0x6280 */
    u8 unknown6284[0xc];
    Mark00b0a9f0 thirdPoint; /* +0x6290 */
};

struct Limits0059d4e0;

/* derived names: what the entries of the tables and slot 4 of the vtable at
 * 0x16b4780 are handed: the owner, the record of limits (FUN_00b0b5e0's
 * reading, its float at +0x48, tlg_game_mover0059d4e0.h), the step's time and
 * the rotation the functions turn (FUN_00b09d20; FUN_00b0a9f0, 0xb0abc8) */
struct Reference00b0a9f0 { /* derived name */
    Owner00b0a9f0 *owner;
    const Limits0059d4e0 *limits; /* +0x8 */
    float step;                   /* +0x10 */
    Float4A rotation;             /* +0x20 */
    Float4A position;             /* +0x30: moved by FUN_00b0a4f0 (0xb0a7e5) */
};

/* derived names: the object: a vector at +0x10, relative to the owner's
 * node, that each function sets before it runs FUN_00b0a9f0 */
struct Object00b0a9f0 { /* derived name */
    u8 unknown0[0x10];
    Mark00b0a9f0 offset;     /* +0x10 */
    Value004af700 unknown20; /* +0x20: four values set member by member (FUN_00b0b5e0) */
};

/* derived name. The first entry of both tables, and the last call of the
 * others: it takes the object and the reference alone (no read of rdx before
 * 0xb0aa2f writes it, and FUN_00b0ac30 and FUN_00b0aef0 set no rdx before
 * their calls) */
void FUN_00b0a9f0(Object00b0a9f0 *self, Reference00b0a9f0 *reference);

#endif
