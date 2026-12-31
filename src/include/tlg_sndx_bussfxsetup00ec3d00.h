/* src/include/tlg_sndx_bussfxsetup00ec3d00.h: a resource's buss and effect setup as FUN_00ec3d00
 * reads it (game region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_SNDX_BUSSFXSETUP00EC3D00_H
#define TLG_SNDX_BUSSFXSETUP00EC3D00_H

#include "tlg_sndx_arena.h"
#include "tlg_types.h"

/* derived names: a rack of the setup, 0x18 bytes (0xec3e5c): the stage it stands in, 0 or 1 */
struct RackSetup00ec3d00 { /* derived name */
    u32 stage;
    u8 unknown4[0x14];
};

/* derived names: the setup's data as FUN_00efb5d0 writes it: the ids of its nodes, its racks, and
 * the room its patches ask for */
struct BussFxSetup00ec3d00 { /* derived name */
    u32 nodeCount;
    u8 unknown4[0x4];
    const u32 *nodes; /* +0x8: the nodes' ids, each once (0xec3d83), under 0x80 (0xec3da4) */
    u32 rackCount;    /* +0x10 */
    u8 unknown14[0x4];
    const RackSetup00ec3d00 *racks; /* +0x18 */
    u32 xfaderCapacity;             /* +0x20: the half's (0xec44c3) */
    u32 variableCapacity;           /* +0x24: the half's (0xec44ce) */
};

/* derived name: the setup of the resource of `handle` laid out in an arena, and the record's second
 * half filled from it when the arena has memory (leaf_00ec3d00.cpp) */
int FUN_00ec3d00(SndxArena *arena, const BussFxSetup00ec3d00 *setup, u32 handle); /* derived name */

#endif
