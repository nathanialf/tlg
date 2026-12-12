/* src/include/tlg_sndx_cursor00ef8a70.h: where a voice reads, as its stream
 * callback FUN_00ef8a70 builds it and FUN_00ef3e20 tests its markers against
 * it (game region, the sndx runtime at 0xec18b0 to 0xf15220;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_CURSOR00EF8A70_H
#define TLG_SNDX_CURSOR00EF8A70_H

#include "tlg_types.h"

/* derived names: a marker of the voice's sample data, 12 bytes (FUN_00ef3e20:
 * `lea rax, [r12+2*r12]; mov edx, [r9+4*rax]`): the sample it is at and where
 * its name is, counted from the field itself, 0 for no name (FUN_00ef3880:
 * `movsxd rcx, [r11+4*r8+8]; lea rdi, [rcx+rax+8]`); +0x4 not traced */
struct Marker00ef3e20 { /* derived name */
    u32 position;       /* +0x0 */
    u8 unknown4[0x4];
    s32 name; /* +0x8 */
};

/* derived names: a voice's sample data, reached through its bank
 * (FUN_00ef8a70, FUN_00ef3880) */
struct Bank00ef8a70 { /* derived name */
    u8 unknown0[0x20];
    u8 *data; /* +0x20 */
};

/* derived names: the cursor, 0x28 bytes (FUN_00ef3e20 copies it whole: a
 * 32-byte move and a quadword): the markers and their count (FUN_00ef8a70
 * finds them at the bank's data and the offset, their count at the voice's
 * +0x648), the length, the loop (compared unsigned), the step read ahead,
 * and the samples read: from `start` up to `position` */
struct Cursor00ef8a70 {            /* derived name */
    const Marker00ef3e20 *markers; /* +0x0 */
    u32 markerCount;               /* +0x8 */
    u32 length;                    /* +0xc */
    u32 loopStart;                 /* +0x10 */
    u32 loopEnd;                   /* +0x14 */
    s32 step;                      /* +0x18 */
    u32 start;                     /* +0x1c */
    u32 position;                  /* +0x20 */
};

static_assert(sizeof(Cursor00ef8a70) == 0x28 &&
                  __builtin_offsetof(Cursor00ef8a70, position) == 0x20,
              "Cursor00ef8a70");

/* derived name: whether the samples the cursor read pass the marker the
 * spec names, or marker `index` without one; sets `crossed`
 * (leaf_00ef3e20.cpp) */
int FUN_00ef3e20(const Cursor00ef8a70 *cursor, const char *spec, u32 index, int *crossed);

#endif
