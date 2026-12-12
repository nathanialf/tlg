/* src/include/tlg_game_record006dd5f0.h: the largest of the records
 * FUN_006d62b0 copies (game region; docs/TARGETS.md; the others are in
 * tlg_game_record006df470.h). Every name here is derived: the executable is
 * stripped and no string names them. The layout is read from its assignment
 * (FUN_006dd5f0): an int, six arrays (one of 16-byte aligned elements, five
 * of 4-byte ones), vectors and a block of words moved whole. */
#ifndef TLG_GAME_RECORD006DD5F0_H
#define TLG_GAME_RECORD006DD5F0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_math.h"

/* the first array's elements: 16 bytes aligned to 16 (the allocation's
 * alignment), copied whole by the array's one memcpy; not traced */
struct alignas(16) Element006dd5f0 { /* derived name */
    u32 unknown[4];
};

struct Words006dd5f0 { /* derived name */
    u32 unknown[36];   /* 0x90 bytes, moved by overlapping 32-byte moves */
};

struct Record006dd5f0 { /* derived name */
    void operator=(const Record006dd5f0 &other);

    int unknown0;                             /* +0x0 */
    Array05943280<Element006dd5f0> elements8; /* +0x8 */
    Array05943280<u32> words20;               /* +0x20 */
    Array05943280<u32> words38;               /* +0x38 */
    Array05943280<u32> words50;               /* +0x50 */
    Array05943280<u32> words68;               /* +0x68 */
    Array05943280<u32> words80;               /* +0x80 */
    u64 unknown98;                            /* +0x98 */
    Float4A unknownA0;                        /* +0xa0 */
    u64 unknownB0;                            /* +0xb0 */
    Float4A unknownC0;                        /* +0xc0 */
    Float4A unknownD0;                        /* +0xd0 */
    Float4A unknownE0;                        /* +0xe0 */
    Float4A unknownF0;                        /* +0xf0 */
    Float4A unknown100;                       /* +0x100 */
    Float4A unknown110;                       /* +0x110 */
    Float4A unknown120;                       /* +0x120 */
    Float4A unknown130;                       /* +0x130 */
    Float4A unknown140;                       /* +0x140 */
    Float4A unknown150;                       /* +0x150 */
    Words006dd5f0 unknown160;                 /* +0x160 */
};

#endif
