/* src/include/tlg_game_record00415bb0.h: a record of 0xb0 bytes aligned to
 * 16 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD00415BB0_H
#define TLG_GAME_RECORD00415BB0_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the 0xb0-byte records an entry of Object016a9838 makes with new[] (tlg_game_object016a9838.h), also held in place and by new[] in Object016a8e30 (tlg_game_object016a8e30.h):
 * only the counted reference at +0x98 has a destructor; they are aligned to
 * 16 (the array's count 16 bytes before it: `lea rax, [r14-0x10]` for
 * operator delete[]), so the first fields are points */
struct Record00415bb0 /* derived name */
{
    Float4A from; /* +0x0: the segment's two ends (0x41d790 to 0x41d7b9) */
    Float4A to;   /* +0x10 */
    /* +0x20: four floats of a float's alignment: their lanes are read one by one (0x41d7be to
     * 0x41d7cd, 0x41dc12 to 0x41dc1f), and FUN_00416db0 reads those of the segment it holds in
     * place with an unaligned load (0x41c778). That the two ends are 16-byte aligned is inferred
     * from the record's own alignment */
    Float4 unknown20;
    float fraction; /* +0x30: how far along the line something is met (0x41d74d) */
    float unknown34[3];
    Float4A unknown40[5]; /* +0x40 */
    u8 unknown90[0x8];
    Ref00503fb0<Object016b9108> held98; /* +0x98 */
    /* +0xa0: the place of the segment's name in the list of names, 8 bytes compared whole
     * (0x41d88d, 0x41dcfb) and cut to an int as an index (0x41d6bb, 0x41daf9) */
    u64 index;
    u8 unknowna8[0x8];
};

#endif
