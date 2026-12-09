/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: the record at +0x20e0 of the object below */
struct Record0063f180 { /* derived name */
    u8 unknown0[0x3c];
    int unknown3c; /* +0x3c */
};

/* derived names: the object FUN_00676ec0 asks; the fields are not traced
 * beyond the tests here */
struct Object0063f180 { /* derived name */
    u8 unknown0[0x68];
    Name name68; /* +0x68 */
    u8 unknown6c[0x2074];
    Record0063f180 *record20e0; /* +0x20e0 */
    u8 unknown20e8[0x118];
    u8 flags2200; /* +0x2200 */
    u8 unknown2201[0x21f];
    u32 flags2420;        /* +0x2420 */
    u32 unknown2424 : 23; /* +0x2424 */
    u32 flag2424 : 1;     /* +0x2424, bit 23 */
    u32 unknown2424h : 8;
    u8 unknown2428[0x8];
    u32 flags2430; /* +0x2430 */
    u32 flags2434; /* +0x2434 */
    u8 unknown2438[0xd98];
    float unknown31d0; /* +0x31d0 */
};

/* derived name: "Path", made on first use as a copy (the static at
 * 0x5810b00) */
static inline const Name &pathName()
{
    static Name D_5810b00("Path", false);
    return D_5810b00;
}

/* derived name: the cases that rule the answer out: the "Path" one and
 * the bits 0x22000 at +0x2430 and bit 13 at +0x2420 */
static inline bool isBarred(const Object0063f180 *self) /* derived name */
{
    if ((self->flags2420 & 0x10) && self->name68 == pathName())
        return true;
    if (self->flags2430 & 0x22000)
        return true;
    if (self->flags2420 & 0x2000)
        return true;
    return false;
}

/* derived names: whether the object may act: not while bit 4 of its flags
 * at +0x2420 is set and its name is "Path", nor with any of the bits
 * 0x22000 at +0x2430 or bit 13 at +0x2420; yes when its angle at +0x31d0
 * passes pi, its record's int at +0x3c is 0, bit 0 at +0x2200 is set or
 * any of the bits 0x400 at +0x2430, 0x4c000 at +0x2434 and 0x10000 at
 * +0x2420; else bit 23 of the word at +0x2424. Called by 0x676ec0. */
/* the barring tests are a function of their own: inlined, its result's join
 * keeps the three last tests' loads from being shared with its own until
 * after the ors are ordered (docs/COOKBOOK.md 1651E-1) */
int FUN_0063f180(Object0063f180 *self) /* derived name */
{
    if (isBarred(self))
        return 0;
    if (self->unknown31d0 > 3.14159265f)
        return 1;
    if (self->record20e0->unknown3c == 0)
        return 1;
    if (self->flags2200 & 1)
        return 1;
    if ((self->flags2434 & 0x4c000) || (self->flags2430 & 0x400) || (self->flags2420 & 0x10000))
        return 1;
    return self->flag2424;
}
