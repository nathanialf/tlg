/* src/include/tlg_sndx_racks00ebf6b0.h: the racks of the sound runtime's buss
 * FX and the table of their entries (game region, the sndx runtime at
 * 0xec18b0 to 0xf15220; docs/TARGETS.md), as FUN_00ebf6b0, FUN_00ec0170,
 * FUN_00ec09f0, FUN_00ecccc0 and FUN_00ed1740 read them. Every name here is
 * derived. */
#ifndef TLG_SNDX_RACKS00EBF6B0_H
#define TLG_SNDX_RACKS00EBF6B0_H

#include <stddef.h>

#include "tlg_game_memory.h"
#include "tlg_sndx_ngs2.h"
#include "tlg_types.h"

/* derived names: what sceNgs2RackDestroy reports of the rack's memory, 0x40
 * bytes: the buffer it was given and its size */
struct Ngs2BufferInfo00ebf6b0 { /* derived name */
    void *buffer;               /* +0x0 */
    unsigned long size;         /* +0x8 */
    u8 unknown10[0x30];
};

extern "C" int sceNgs2RackDestroy(Ngs2Handle00ecc780 *rack, Ngs2BufferInfo00ebf6b0 *info);

/* derived names: a pair a rack keeps, cleared by one qword store (0xec1fe0 in FUN_00ec18b0) */
struct RackValue00ec18b0 { /* derived name */
    u32 unknown0;
    u32 unknown4;
};

/* derived names: a rack of the sound runtime, 0x250 bytes, its handle first */
struct Rack00ebf6b0 {           /* derived name */
    Ngs2Handle00ecc780 *handle; /* +0x0 */
    u8 unknown8[0x8];
    u32 valueCount; /* +0x10: how many +0x58 has (FUN_00ec18b0) */
    u32 unknown14;  /* +0x14 */
    u8 unknown18[0x40];
    RackValue00ec18b0 *values; /* +0x58 */
    u8 unknown60[0x1f0];
};

/* derived names: an entry of the racks' table, 0x28 bytes: the rack it
 * belongs to (FUN_00ec0170, FUN_00ed1740) and its node (FUN_00ecccc0) */
struct RackEntry00ec0170 { /* derived name */
    const char *name;      /* +0x0: in a patch (0xec34ad) */
    u32 rack;              /* +0x8 */
    u32 node;              /* +0xc */
    const char *settings;  /* +0x10: the rack's, in a patch (FUN_00ec18b0) */
    u8 unknown18[0x10];
};

/* derived names: the racks of the buss FX and their count, and the table of
 * entries of two kinds (the two slots): each kind's first entry at +0x1c and
 * count at +0x24 (FUN_00ed1740 indexes both by the kind, 0 or 1; FUN_00ecccc0
 * reads the first kind's count). FUN_00ec0170 reads the first entry of scope
 * 2 too, which is the first kind's count. */
struct Racks00ebf6b0 {   /* derived name */
    Rack00ebf6b0 *racks; /* +0x0 */
    unsigned count;      /* +0x8 */
    u8 unknownc[0x4];
    RackEntry00ec0170 *entries; /* +0x10 */
    u32 entryCount;             /* +0x18 */
    u32 firstEntries[2];        /* +0x1c: by kind */
    u32 entryCounts[2];         /* +0x24: by kind */

    /* derived name: every rack destroyed and its memory zeroed */
    void destroy()
    {
        for (unsigned i = 0; i < count; ++i) {
            Ngs2BufferInfo00ebf6b0 info;
            if (sceNgs2RackDestroy(racks[i].handle, &info) >= 0)
                clearMemory(info.buffer, info.size);
        }
    }
};

static_assert(offsetof(Racks00ebf6b0, firstEntries) == 0x1c, "FUN_00ed1740's first entries");
static_assert(offsetof(Racks00ebf6b0, entryCounts) == 0x24, "FUN_00ed1740's counts");
static_assert(sizeof(RackEntry00ec0170) == 0x28, "FUN_00ed1740's lea and scale");
static_assert(sizeof(Rack00ebf6b0) == 0x250, "FUN_00ed1740's imul 0x250");

/* derived name: the entries of one kind started (leaf_00eccf50.cpp) */
void FUN_00ed1740(Racks00ebf6b0 *racks, u32 kind); /* derived name */

#endif
