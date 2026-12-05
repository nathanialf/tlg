/* src/include/tlg_game_format01327490.h: the format the conversions of the
 * table of function pointers at 0x16c54b0 take (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FORMAT01327490_H
#define TLG_GAME_FORMAT01327490_H

#include "tlg_types.h"

/* derived names: a packed format's four components: for each the width in
 * bits (its bytes at +0x6 to +0x9) or, for the small floats (FUN_01327890,
 * FUN_01328a10), the index of the small float's layout in their table. Its
 * other fields are not traced. */
struct Format01327490 { /* derived name */
    u32 kind;           /* +0x0: 0x20 and 0x21 reorder the bytes (FUN_01328ff0) */
    u8 unknown4;
    u8 elementBits; /* +0x5: 8 or 16 repeat the packed value over 32 bits */

    union {
        u8 bits[4];    /* +0x6 */
        u8 formats[4]; /* +0x6: the small floats' */
    };

    u8 unknowna[0x16];
    u8 offsets[4]; /* +0x20: each component's first bit in the packed words */
    u8 unknown24[4];
    double scale28[4]; /* +0x28: a factor for each value (FUN_01328880, FUN_01328ca0) */
    double scale48[4]; /* +0x48: a factor for each value (FUN_01328490, FUN_01328dc0) */
};

/* derived names: the readers (FUN_01326d20, FUN_01328ff0 to pack, FUN_013282e0,
 * FUN_01329160 to unpack) call the conversion the bits 8 to 11 of the format
 * word select, `table[i](destination, source, format)`: a pack converts four
 * floats to four packed values, an unpack four packed values to four floats.
 * Each table holds one type, so its converters share it. */
typedef void (*Pack01327490)(u32 *packed, const float *values,
                             const Format01327490 *format); /* derived name */
typedef void (*Unpack01327490)(float *values, const u32 *packed,
                               const Format01327490 *format); /* derived name */

void FUN_01326e60(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01326fc0(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327170(u32 *packed, const float *values, const Format01327490 *format);
void FUN_013272c0(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327490(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327500(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327680(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327890(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327950(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327b60(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327d20(u32 *packed, const float *values, const Format01327490 *format);
void FUN_01327f30(u32 *packed, const float *values, const Format01327490 *format);
void FUN_013280e0(u32 *packed, const float *values, const Format01327490 *format);

void FUN_01328450(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328490(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328620(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328650(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328770(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328780(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328880(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328a10(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328ca0(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328dc0(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328ed0(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328ef0(float *values, const u32 *packed, const Format01327490 *format);
void FUN_01328f60(float *values, const u32 *packed, const Format01327490 *format);

/* the tables of 14 (slot 8 empty in both), generated from the base by
 * tools/gen_data_inc.py (docs/DECISIONS.md D18) */
extern const Pack01327490 D_16c54b0[];   /* the packs */
extern const Unpack01327490 D_16c5520[]; /* the unpacks */

#endif
