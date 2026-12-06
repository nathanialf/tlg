/* src/include/tlg_game_record009597e0.h: a record of settings turned into
 * the words of its target (FUN_009697f0) (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_RECORD009597E0_H
#define TLG_GAME_RECORD009597E0_H

#include "tlg_types.h"

/* derived names: the object a record below writes its words to: a word at
 * +0x164 with a flag set beside it at +0x168, a mode at +0x2b4 (4 or 7) and
 * an int at +0x20 cleared after them */
struct Target009697f0 { /* derived name */
    u8 unknown0[0x20];
    int unknown20; /* +0x20 */
    u8 unknown24[0x140];
    u32 word164;    /* +0x164 */
    int written168; /* +0x168: set once the word is written */
    u8 unknown16c[0x148];
    int mode2b4; /* +0x2b4 */
};

/* derived names: a record of settings (FUN_00958ef0, FUN_009597e0 and
 * FUN_009598b0 hand it to FUN_009697f0, which turns them into the target's
 * word): ints, most of them read as flags */
struct Record009597e0 { /* derived name */
    u8 unknown0[0x10];
    Target009697f0 *target; /* +0x10 */
    int unknown18;          /* +0x18: 1 to 3, one bit of 0x100, 0x200, 0x400 each, bit 2 cleared */
    int unknown1c;          /* +0x1c: 1 to 4 (0x10, 0x50, 0x24, 0x64) */
    int unknown20;          /* +0x20 */
    int unknown24;          /* +0x24 */
    int unknown28;          /* +0x28 */
    int unknown2c;          /* +0x2c: bit 0 */
    int unknown30;          /* +0x30: bit 25 */
    int unknown34;          /* +0x34: bit 26 */
    u8 unknown38[0x4];
    int unknown3c; /* +0x3c: bit 11 */
    int unknown40; /* +0x40: bit 12 */
    int unknown44; /* +0x44: bit 3, and mode 7 for 4 */
    int unknown48; /* +0x48: bit 17 */
    int unknown4c; /* +0x4c */
    int unknown50; /* +0x50: bit 22 when clear */
    int unknown54; /* +0x54: bit 23 */
    u8 unknown58[0x8];
    unsigned unknown60; /* +0x60: bits 0 to 2 a level (bits 19 to 21), bit 3 the highest */
    int unknown64;      /* +0x64: bit 16, the others of 13 to 15 left */
    u8 unknown68[0x4];
    int unknown6c;      /* +0x6c: bit 24 when clear */
    int unknown70;      /* +0x70: bit 27 */
    unsigned unknown74; /* +0x74 */
    int unknown78;      /* +0x78: bit 30 with bit 14 */
};

void FUN_009697f0(Record009597e0 *record); /* derived name */

#endif
