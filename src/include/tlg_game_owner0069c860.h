/* src/include/tlg_game_owner0069c860.h: the object at +0x98 of the world
 * (D_57c9390) with nine lists of counted references, which FUN_0069c2c0
 * and FUN_0069c860 empty (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OWNER0069C860_H
#define TLG_GAME_OWNER0069C860_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the counted objects of the lists, each with a field the
 * owner resets when it lets them go; their classes are not traced */
struct Element0069c2c0a : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x19];
    u8 flags25; /* +0x25: bit 5 cleared (`and byte [rcx+0x25], 0xdf`) */
    u8 unknown26[0x28c];
    bool unknown2b2; /* +0x2b2: set */
};

struct Element0069c2c0b : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x40];
    u32 flags4c; /* +0x4c: bits 2 and 6 cleared, or bit 1 */
};

struct Element0069c2c0c : Counted00c14bc0 { /* derived name */
    u8 unknownc[0xd0];
    int unknownDC; /* +0xdc: cleared */
};

struct Element0069c2c0d : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x34];
    u32 flags40; /* +0x40: bit 1 cleared, or bit 0 */
};

struct Element0069c2c0e : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x30];
    int unknown3C; /* +0x3c: cleared */
};

struct Element0069c860 : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x434];
    int state440; /* +0x440: cleared */
};

struct Owner0069c860 { /* derived name */
    u8 unknown0[0x40];
    Array05943280<Ref00503fb0<Element0069c2c0a>> list40;  /* +0x40 */
    Array05943280<Ref00503fb0<Element0069c2c0b>> list58;  /* +0x58 */
    Array05943280<Ref00503fb0<Element0069c2c0c>> list70;  /* +0x70 */
    Array05943280<Ref00503fb0<Element0069c2c0d>> list88;  /* +0x88 */
    Array05943280<Ref00503fb0<Element0069c2c0e>> listA0;  /* +0xa0 */
    Array05943280<Ref00503fb0<Counted00c14bc0>> listB8;   /* +0xb8: only released */
    Array05943280<Ref00503fb0<Element0069c2c0d>> listD0;  /* +0xd0 */
    Array05943280<Ref00503fb0<Element0069c860>> listE8;   /* +0xe8 */
    Array05943280<Ref00503fb0<Element0069c2c0b>> list100; /* +0x100 */
};

/* the first six lists' objects reset and the lists emptied */
void FUN_0069c2c0(Owner0069c860 *owner); /* derived name */

/* the last three lists' objects reset and the lists emptied */
void FUN_0069c860(Owner0069c860 *owner); /* derived name */

#endif
