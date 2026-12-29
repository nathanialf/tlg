/* src/include/tlg_game_record009597e0.h: a record of settings turned into
 * the words of its target (FUN_009697f0) (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_RECORD009597E0_H
#define TLG_GAME_RECORD009597E0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba190.h"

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
    u8 unknown2b8[0x8];
    int unknown2c0; /* +0x2c0 */
    u8 unknown2c4[0x8];
    int unknown2cc; /* +0x2cc */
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

/* derived names: a check asked through its slot 0 (FUN_009597e0) */
class Check009597e0 /* derived name */
{
  public:
    virtual int slot0(); /* derived name; not traced */
};

/* derived names: the holder of a record at +0x178 (FUN_009597e0 applies it
 * once every check at +0x180 answers; FUN_009598b0 first remakes the
 * counted references at +0x68 for the count at +0x150; FUN_00968e90 hands
 * it to FUN_009598b0 from its entries' +0x40), over Object016ba190:
 * FUN_00d243e0 takes it and reads that class's +0x80 and +0xa8, and slot 24
 * of the class at 0x16b1208 hands it to FUN_00c5a160 as a component
 * (0x968a1e). Slot 13 of its vtable answers an int that slot 23 of that
 * class tests */
class Object009597e0 : public Object016ba190 /* derived name */
{
  public:
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual int slot13();  /* derived name */

    u32 unknownf8; /* +0xf8: the number of entries from its own on (0x92d5c7) */
    u8 unknownfc[0x54];
    u32 unknown150; /* +0x150: the count FUN_009598b0 remakes +0x68 for */
    u8 unknown154[0x24];
    Record009597e0 *unknown178; /* +0x178 */
    Check009597e0 **checks;     /* +0x180 */
    u32 checkCount;             /* +0x188 */
    u8 unknown18c[0x68];
    u32 flags1f4; /* +0x1f4 */
    u8 unknown1f8[0x4];
    int unknown1fc; /* +0x1fc: the int at +0x1c of its entry (0x92d597) */

    Check009597e0 *checkAt(int index) const
    {
        return checks[index];
    } /* derived name */
};

static_assert(__builtin_offsetof(Object009597e0, unknown150) == 0x150, "Object009597e0 layout");
static_assert(__builtin_offsetof(Object009597e0, flags1f4) == 0x1f4, "Object009597e0 layout");

int FUN_009597e0(Object009597e0 *self);  /* derived name */
void FUN_009598b0(Object009597e0 *self); /* derived name */
void FUN_00d243e0(Object016ba190 *self); /* derived name */

#endif
