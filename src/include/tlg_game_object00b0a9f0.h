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
    u8 unknown30[0x2550 - 0x30];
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

/* the record of limits at +0x8 is FUN_00b0b5e0's reading (its float at
 * +0x48, tlg_game_mover0059d4e0.h) */
struct Reference00b0a9f0 { /* derived name */
    Owner00b0a9f0 *owner;
    const Limits0059d4e0 *limits; /* +0x8 */
};

/* derived names: the object: a vector at +0x10, relative to the owner's
 * node, that each function sets before it runs FUN_00b0a9f0 */
struct Object00b0a9f0 { /* derived name */
    u8 unknown0[0x10];
    Mark00b0a9f0 offset;     /* +0x10 */
    Value004af700 unknown20; /* +0x20: four values set member by member (FUN_00b0b5e0) */
};

/* derived name. The first entry of both tables, and the last call of the
 * others. Its third parameter is not read (no read of rdx before 0xb0aa2f
 * writes it), and its callers differ on it: FUN_00b0adf0 and its two twins
 * load the point's int for it (`mov edx, [rax + 0x4130]; test edx, edx`:
 * with no third argument the build compares the memory, 104 bytes against
 * 105), FUN_00b0acf0 has the mark's int in edx, FUN_00b0ac30 and
 * FUN_00b0aef0 set no rdx before their calls. Round 863E measured that a
 * definition of this function with the parameter unused, in the same unit
 * or in another unit of the module, drops the argument at every call (the
 * dead-argument pass on a function that is not local): FUN_00b0ac30's call
 * then has the base's form and the three twins lose theirs. In the
 * executable the function's address is in both tables. */
void FUN_00b0a9f0(Object00b0a9f0 *self, const Reference00b0a9f0 *reference, int set);

#endif
