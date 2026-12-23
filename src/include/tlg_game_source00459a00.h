/* src/include/tlg_game_source00459a00.h: the two records the soldier's
 * component holds at +0x430 and +0x438 (tlg_game_simplesoldierai2ext.h; game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SOURCE00459A00_H
#define TLG_GAME_SOURCE00459A00_H

#include "tlg_game_name.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the record at +0x430 (leaf_00acdb40.cpp's Source00acdb40
 * read from its start): a kind first, a reach at +0x10, a value at +0x24
 * the target's +0x8c takes; 0x2c bytes (the constant ones stand at that
 * distance: 0x14f0820, 0x14f084c, 0x14f0878) */
struct Source00459a00 { /* derived name */
    int kind;           /* +0x0 */
    int unknown4;       /* +0x4 */
    u8 unknown8[0x8];
    float reach; /* +0x10 */
    u8 unknown14[0x10];
    float unknown24; /* +0x24 */
    u8 unknown28[0x4];
};

/* derived names: the record at +0x438 (leaf_00acdb40.cpp's Target00acdb40):
 * the position twice (+0x30, +0x50), the direction (+0x40) and its
 * opposite (+0x60), the nine values (FUN_0044e520 sets 0, 0, 0.1, 360, 0,
 * 0.1, 360, 180 and 1), the three names, and whether the mesh found the
 * position (+0xa4) between three ints FUN_0044e520 clears */
struct Target00459a00 { /* derived name */
    u8 unknown0[0x30];
    Float4A position30;  /* +0x30 */
    Float4A direction40; /* +0x40 */
    Float4A position50;  /* +0x50 */
    Float4A opposite60;  /* +0x60 */
    float unknown70;     /* +0x70 */
    float unknown74;     /* +0x74 */
    float unknown78;     /* +0x78 */
    float unknown7c;     /* +0x7c */
    float unknown80;     /* +0x80 */
    float unknown84;     /* +0x84 */
    float unknown88;     /* +0x88 */
    float unknown8c;     /* +0x8c */
    int unknown90;       /* +0x90 */
    Name name94;         /* +0x94 */
    Name name98;         /* +0x98 */
    Name name9c;         /* +0x9c */
    int unknowna0;       /* +0xa0 */
    int founda4;         /* +0xa4 */
    int unknowna8;       /* +0xa8 */
    int unknownac;       /* +0xac */
};

#endif
