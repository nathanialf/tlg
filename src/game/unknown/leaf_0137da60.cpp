/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: the 0x48 bytes at +0x1b8 of Record0137da60: eight 8-byte
 * values and a count after them (8-byte aligned: the word at +0x1fc is
 * padding, never copied). Its copy takes the count first, then the values
 * whole (two unaligned 32-byte moves) */
struct Block0137da60 { /* derived name */

    Block0137da60(const Block0137da60 &o) : count(o.count)
    {
        memcpy(values, o.values, sizeof(values));
    }

    u64 values[8]; /* +0x0 */
    u32 count;     /* +0x40 */
};

/* derived names: a 0x230-byte record whose written copy constructor copies
 * it member by member (FUN_0095d150 at 0x95da18 and FUN_00bb5dc0 at
 * 0xbb6c70 build a stack copy with it): 110 words, a block of 0x48 bytes
 * at +0x1b8, four words, a vector at +0x210 and three words. The words are
 * typed by the copy alone (a 4-byte move each); the readers are not
 * written. */
struct Record0137da60 { /* derived name */
    Record0137da60(const Record0137da60 &o);

    u32 unknown0;             /* +0x0 */
    u32 unknown4;             /* +0x4 */
    u32 unknown8;             /* +0x8 */
    u32 unknownc;             /* +0xc */
    u32 unknown10;            /* +0x10 */
    u32 unknown14;            /* +0x14 */
    u32 unknown18;            /* +0x18 */
    u32 unknown1c;            /* +0x1c */
    u32 unknown20;            /* +0x20 */
    u32 unknown24;            /* +0x24 */
    u32 unknown28;            /* +0x28 */
    u32 unknown2c;            /* +0x2c */
    u32 unknown30;            /* +0x30 */
    u32 unknown34;            /* +0x34 */
    u32 unknown38;            /* +0x38 */
    u32 unknown3c;            /* +0x3c */
    u32 unknown40;            /* +0x40 */
    u32 unknown44;            /* +0x44 */
    u32 unknown48;            /* +0x48 */
    u32 unknown4c;            /* +0x4c */
    u32 unknown50;            /* +0x50 */
    u32 unknown54;            /* +0x54 */
    u32 unknown58;            /* +0x58 */
    u32 unknown5c;            /* +0x5c */
    u32 unknown60;            /* +0x60 */
    u32 unknown64;            /* +0x64 */
    u32 unknown68;            /* +0x68 */
    u32 unknown6c;            /* +0x6c */
    u32 unknown70;            /* +0x70 */
    u32 unknown74;            /* +0x74 */
    u32 unknown78;            /* +0x78 */
    u32 unknown7c;            /* +0x7c */
    u32 unknown80;            /* +0x80 */
    u32 unknown84;            /* +0x84 */
    u32 unknown88;            /* +0x88 */
    u32 unknown8c;            /* +0x8c */
    u32 unknown90;            /* +0x90 */
    u32 unknown94;            /* +0x94 */
    u32 unknown98;            /* +0x98 */
    u32 unknown9c;            /* +0x9c */
    u32 unknowna0;            /* +0xa0 */
    u32 unknowna4;            /* +0xa4 */
    u32 unknowna8;            /* +0xa8 */
    u32 unknownac;            /* +0xac */
    u32 unknownb0;            /* +0xb0 */
    u32 unknownb4;            /* +0xb4 */
    u32 unknownb8;            /* +0xb8 */
    u32 unknownbc;            /* +0xbc */
    u32 unknownc0;            /* +0xc0 */
    u32 unknownc4;            /* +0xc4 */
    u32 unknownc8;            /* +0xc8 */
    u32 unknowncc;            /* +0xcc */
    u32 unknownd0;            /* +0xd0 */
    u32 unknownd4;            /* +0xd4 */
    u32 unknownd8;            /* +0xd8 */
    u32 unknowndc;            /* +0xdc */
    u32 unknowne0;            /* +0xe0 */
    u32 unknowne4;            /* +0xe4 */
    u32 unknowne8;            /* +0xe8 */
    u32 unknownec;            /* +0xec */
    u32 unknownf0;            /* +0xf0 */
    u32 unknownf4;            /* +0xf4 */
    u32 unknownf8;            /* +0xf8 */
    u32 unknownfc;            /* +0xfc */
    u32 unknown100;           /* +0x100 */
    u32 unknown104;           /* +0x104 */
    u32 unknown108;           /* +0x108 */
    u32 unknown10c;           /* +0x10c */
    u32 unknown110;           /* +0x110 */
    u32 unknown114;           /* +0x114 */
    u32 unknown118;           /* +0x118 */
    u32 unknown11c;           /* +0x11c */
    u32 unknown120;           /* +0x120 */
    u32 unknown124;           /* +0x124 */
    u32 unknown128;           /* +0x128 */
    u32 unknown12c;           /* +0x12c */
    u32 unknown130;           /* +0x130 */
    u32 unknown134;           /* +0x134 */
    u32 unknown138;           /* +0x138 */
    u32 unknown13c;           /* +0x13c */
    u32 unknown140;           /* +0x140 */
    u32 unknown144;           /* +0x144 */
    u32 unknown148;           /* +0x148 */
    u32 unknown14c;           /* +0x14c */
    u32 unknown150;           /* +0x150 */
    u32 unknown154;           /* +0x154 */
    u32 unknown158;           /* +0x158 */
    u32 unknown15c;           /* +0x15c */
    u32 unknown160;           /* +0x160 */
    u32 unknown164;           /* +0x164 */
    u32 unknown168;           /* +0x168 */
    u32 unknown16c;           /* +0x16c */
    u32 unknown170;           /* +0x170 */
    u32 unknown174;           /* +0x174 */
    u32 unknown178;           /* +0x178 */
    u32 unknown17c;           /* +0x17c */
    u32 unknown180;           /* +0x180 */
    u32 unknown184;           /* +0x184 */
    u32 unknown188;           /* +0x188 */
    u32 unknown18c;           /* +0x18c */
    u32 unknown190;           /* +0x190 */
    u32 unknown194;           /* +0x194 */
    u32 unknown198;           /* +0x198 */
    u32 unknown19c;           /* +0x19c */
    u32 unknown1a0;           /* +0x1a0 */
    u32 unknown1a4;           /* +0x1a4 */
    u32 unknown1a8;           /* +0x1a8 */
    u32 unknown1ac;           /* +0x1ac */
    u32 unknown1b0;           /* +0x1b0 */
    u32 unknown1b4;           /* +0x1b4 */
    Block0137da60 unknown1b8; /* +0x1b8 */
    u32 unknown200;           /* +0x200 */
    u32 unknown204;           /* +0x204 */
    u32 unknown208;           /* +0x208 */
    u32 unknown20c;           /* +0x20c */
    Vec4 unknown210;          /* +0x210 */
    u32 unknown220;           /* +0x220 */
    u32 unknown224;           /* +0x224 */
    u32 unknown228;           /* +0x228 */
};

/* derived name: the record's copy constructor */
Record0137da60::Record0137da60(const Record0137da60 &o)
    : unknown0(o.unknown0), unknown4(o.unknown4), unknown8(o.unknown8), unknownc(o.unknownc),
      unknown10(o.unknown10), unknown14(o.unknown14), unknown18(o.unknown18),
      unknown1c(o.unknown1c), unknown20(o.unknown20), unknown24(o.unknown24),
      unknown28(o.unknown28), unknown2c(o.unknown2c), unknown30(o.unknown30),
      unknown34(o.unknown34), unknown38(o.unknown38), unknown3c(o.unknown3c),
      unknown40(o.unknown40), unknown44(o.unknown44), unknown48(o.unknown48),
      unknown4c(o.unknown4c), unknown50(o.unknown50), unknown54(o.unknown54),
      unknown58(o.unknown58), unknown5c(o.unknown5c), unknown60(o.unknown60),
      unknown64(o.unknown64), unknown68(o.unknown68), unknown6c(o.unknown6c),
      unknown70(o.unknown70), unknown74(o.unknown74), unknown78(o.unknown78),
      unknown7c(o.unknown7c), unknown80(o.unknown80), unknown84(o.unknown84),
      unknown88(o.unknown88), unknown8c(o.unknown8c), unknown90(o.unknown90),
      unknown94(o.unknown94), unknown98(o.unknown98), unknown9c(o.unknown9c),
      unknowna0(o.unknowna0), unknowna4(o.unknowna4), unknowna8(o.unknowna8),
      unknownac(o.unknownac), unknownb0(o.unknownb0), unknownb4(o.unknownb4),
      unknownb8(o.unknownb8), unknownbc(o.unknownbc), unknownc0(o.unknownc0),
      unknownc4(o.unknownc4), unknownc8(o.unknownc8), unknowncc(o.unknowncc),
      unknownd0(o.unknownd0), unknownd4(o.unknownd4), unknownd8(o.unknownd8),
      unknowndc(o.unknowndc), unknowne0(o.unknowne0), unknowne4(o.unknowne4),
      unknowne8(o.unknowne8), unknownec(o.unknownec), unknownf0(o.unknownf0),
      unknownf4(o.unknownf4), unknownf8(o.unknownf8), unknownfc(o.unknownfc),
      unknown100(o.unknown100), unknown104(o.unknown104), unknown108(o.unknown108),
      unknown10c(o.unknown10c), unknown110(o.unknown110), unknown114(o.unknown114),
      unknown118(o.unknown118), unknown11c(o.unknown11c), unknown120(o.unknown120),
      unknown124(o.unknown124), unknown128(o.unknown128), unknown12c(o.unknown12c),
      unknown130(o.unknown130), unknown134(o.unknown134), unknown138(o.unknown138),
      unknown13c(o.unknown13c), unknown140(o.unknown140), unknown144(o.unknown144),
      unknown148(o.unknown148), unknown14c(o.unknown14c), unknown150(o.unknown150),
      unknown154(o.unknown154), unknown158(o.unknown158), unknown15c(o.unknown15c),
      unknown160(o.unknown160), unknown164(o.unknown164), unknown168(o.unknown168),
      unknown16c(o.unknown16c), unknown170(o.unknown170), unknown174(o.unknown174),
      unknown178(o.unknown178), unknown17c(o.unknown17c), unknown180(o.unknown180),
      unknown184(o.unknown184), unknown188(o.unknown188), unknown18c(o.unknown18c),
      unknown190(o.unknown190), unknown194(o.unknown194), unknown198(o.unknown198),
      unknown19c(o.unknown19c), unknown1a0(o.unknown1a0), unknown1a4(o.unknown1a4),
      unknown1a8(o.unknown1a8), unknown1ac(o.unknown1ac), unknown1b0(o.unknown1b0),
      unknown1b4(o.unknown1b4), unknown1b8(o.unknown1b8), unknown200(o.unknown200),
      unknown204(o.unknown204), unknown208(o.unknown208), unknown20c(o.unknown20c),
      unknown210(o.unknown210), unknown220(o.unknown220), unknown224(o.unknown224),
      unknown228(o.unknown228)
{
}
