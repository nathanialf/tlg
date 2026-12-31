/* src/game/sndx/: a function of sndx_buss_fx.c (the path FUN_00ec1170 reports), built without
 * -ffast-math (config/flags.base.txt); matched before its translation unit is known. */
#include "tlg_types.h"

#include "tlg_sndx_arena.h"
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_sndx_bussfxsetup00ec3d00.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_text.h"

extern const char D_15c1bf3[]; /* "Invalid Buss/FX stage (%d)\n" */
extern const char D_15c1c3c[]; /* "Invalid Buss/FX parameter (%p)\n" */
extern const char D_15c1c5c[]; /* "Overflow buss ID (%d)\n" */
extern const char D_15c1c73[]; /* "Buss/FX is already setup (%p,%d)\n" */

/* derived name: the racks of a setup made in the arena, only measured when `racks` is null */
int FUN_00ec9630(SndxArena *arena, const BussFxSetup00ec3d00 *setup,
                 Racks00ebf6b0 **racks); /* derived name */

static_assert(sizeof(Xfader00f0d330) == 0x20, "0xec3fcb's shift");

/* derived name: a resource's buss and effect setup: its data checked, the tables of the record's
 * second half laid out in the arena, and the half filled when the arena has memory (FUN_00ec0830
 * calls it once to measure and once to build) */
// NONMATCHING: a first draft; FUN_00ec9630 has no unit yet.
int FUN_00ec3d00(SndxArena *arena, const BussFxSetup00ec3d00 *setup, u32 handle) /* derived name */
{
    Record05a8df90 *record = D_5a8df90;
    if (!record)
        return -3;
    if (!setup || !setup->nodeCount || !setup->nodes || (setup->rackCount > 1 && !setup->racks))
        return FUN_00ec1170(-7, 0, 290, D_15c1c3c, setup);

    u32 highest = 0;
    for (u32 i = 0; i < setup->nodeCount; ++i) {
        for (u32 j = 0; j < i; ++j) {
            if (setup->nodes[j] == setup->nodes[i])
                return FUN_00ec1170(-7, 0, 301, D_15c1c3c, setup);
        }
        if (highest < setup->nodes[i])
            highest = setup->nodes[i];
    }
    if (highest >= 0x80)
        return FUN_00ec1170(-7, 0, 310, D_15c1c5c, highest);

    u32 rackCounts[2] = {0, 0};
    for (u32 i = 0; i < setup->rackCount; ++i) {
        const u32 stage = setup->racks[i].stage;
        if (stage >= 2)
            return FUN_00ec1170(-8, 0, 321, D_15c1bf3, stage);
        ++rackCounts[stage];
    }

    char **nodeNames = static_cast<char **>(sndxArenaTake(arena, (highest + 1) * sizeof(char *)));
    for (u32 i = 0; i < setup->nodeCount; ++i) {
        char *name = static_cast<char *>(takeBytes(arena, 0x20, 8));
        if (nodeNames) {
            copyName(name, "", 0x20);
            nodeNames[setup->nodes[i]] = name;
        }
    }

    char **rackNames[2];
    Xfader00f0d330 *xfaders[2];
    Variable00ec3c00 *variables[2];
    for (u32 slot = 0; slot < 2; ++slot) {
        rackNames[slot] =
            static_cast<char **>(takeBytes(arena, setup->rackCount * sizeof(char *), 8));
        xfaders[slot] = static_cast<Xfader00f0d330 *>(
            sndxArenaTake(arena, setup->xfaderCapacity * sizeof(Xfader00f0d330)));
        variables[slot] = static_cast<Variable00ec3c00 *>(
            sndxArenaTake(arena, setup->variableCapacity * sizeof(Variable00ec3c00)));
        for (u32 i = 0; i < rackCounts[slot]; ++i) {
            char *name = static_cast<char *>(takeBytes(arena, 0x20, 8));
            if (rackNames[slot]) {
                copyName(name, "", 0x20);
                rackNames[slot][i] = name;
            }
        }
    }

    if (!arena || !arena->memory)
        return FUN_00ec9630(arena, setup, 0);

    int result;
    D_5a8e170->lock28.lock();
    RecordHalf05a8df90 &half = record->halves[1];
    if (half.racks) {
        result = FUN_00ec1170(-6, 0, 381, D_15c1c73, half.block, half.blockSize);
    } else {
        Racks00ebf6b0 *racks;
        result = FUN_00ec9630(arena, setup, &racks);
        if (result >= 0) {
            half.id = handle;
            half.racks = racks;
            half.nodeNames = nodeNames;
            half.unknown18 = highest;
            half.nodeCapacity = setup->nodeCount;
            half.nodeCount = 0;
            for (u32 i = 0; i < 2; ++i) {
                BussFxSlot00ebff80 &slot = half.slots[i];
                slot.clearName0();
                slot.rackNames = rackNames[i];
                slot.rackNameCapacity = rackCounts[i];
                slot.rackNameCount = 0;
                slot.xfaders = xfaders[i];
                slot.xfaderCount = 0;
                slot.variables = variables[i];
                slot.variableCount = 0;
                slot.changed = 0;
            }
            half.xfaderCapacity = setup->xfaderCapacity;
            half.variableCapacity = setup->variableCapacity;
            half.block = reinterpret_cast<void *>(arena->memory);
            half.blockSize = arena->size + arena->alignment;
        }
    }
    D_5a8e170->lock28.unlock();
    return result;
}
