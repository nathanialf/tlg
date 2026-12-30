/* src/game/sndx/: the sndx runtime (docs/TARGETS.md). FUN_00ec18b0 is sndx_buss_fx.c's (its name
 * stands at 0x15c1b1c), between FUN_00ec1250 and FUN_00ec3630. */
#include "tlg_game_memory.h"
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_decibels.h"
#include "tlg_sndx_busnode00eccf50.h"
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_racks00ebf6b0.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_text.h"
#include "tlg_types.h"

/* derived name: the runtime's racks set by a patch (leaf_00eccf50.cpp) */
int sndxApplyPatch(Racks00ebf6b0 *racks, const Patch00efba20 *patch); /* derived name */

extern const char D_15251ec[];   /* "" */
extern const char D_15c1bb2[27]; /* "Invalid patch format (%p)\n" */
extern const char D_15c1bcd[38]; /* "Needed setup Buss/FX before patching\n" */

/* derived name: applies a patch to a half of the record: the patch is checked against the half's
 * room, the scope's slot taken off, the output's settings or the runtime's nodes set by the scope,
 * the patch's racks given their settings, the slot's variables set, and a half chosen again; -8 for
 * a patch the half has no room for, -14 without racks, -7 for a scope other than 0 and 1 */
// NONMATCHING: a draft with every part of the base written, most of it sndxApplyPatch's, in line
// here. Registers differ, and most of what else does lies in the nodes' reset loop (0xec1e7e to
// 0xec1f50), the nodes' connections (0xec2245 to 0xec2b80) and the nodes' users (the base has one
// call ahead of the loop, 0xec3123).
int FUN_00ec18b0(u32 half, const Patch00efba20 *patch, u32 handle) /* derived name */
{
    const u32 scope = patch->scope;
    RecordHalf05a8df90 *place;
    Racks00ebf6b0 *racks;
    char *used;
    int result;
    u32 i;

    place = &D_5a8df90->halves[half];
    if (scope > 1 || place->unknown1c < patch->nodeCount ||
        place->slots[scope].unknown48 < patch->rackCount || place->hooked < patch->variableCount)
        return FUN_00ec1170(-8, 0, 907, D_15c1bb2, patch);
    FUN_00ec09f0(half, scope);
    used = static_cast<char *>(alloca(static_cast<size_t>(place->unknown18) + 1));
    clearMemory(used, place->unknown18 + 1);
    for (i = 0; i < patch->nodeCount; ++i) {
        const u32 node = patch->nodes[i].index;
        if (place->unknown18 < node || !place->nodeNames[node])
            return FUN_00ec1170(-8, 0, 924, D_15c1bb2, patch);
        used[node] = 1;
    }
    D_5a8e170->lock28.lock();
    racks = place->racks;
    if (!racks) {
        result = FUN_00ec1170(-14, 0, 937, D_15c1bcd);
    } else {
        result = sndxApplyPatch(racks, patch);
        if (result < 0)
            goto unlock;
        for (i = 0; i < patch->variableCount; ++i) {
            result = FUN_00f0d120(&place->slots[patch->scope].xfaders[i], handle, 1,
                                  patch->firstVariable + i, 0);
            if (result < 0) {
                if (i) {
                    Xfader00f0d330 *xfaders = place->slots[patch->scope].xfaders;
                    u32 k;
                    for (k = 0; k < i - 1; ++k)
                        FUN_00f0d330(&xfaders[k]);
                }
                goto unlock;
            }
        }
        place->slots[patch->scope].xfaderCount = patch->variableCount;
        place->slots[patch->scope].variableCount = 0;
        place->slots[patch->scope].changed = 1;
        copyName(place->slots[patch->scope].name0, patch->name ? patch->name : D_15251ec,
                 sizeof(place->slots[patch->scope].name0));
        for (i = 0; i < patch->nodeCount; ++i)
            copyName(place->nodeNames[patch->nodes[i].index],
                     patch->nodes[i].name ? patch->nodes[i].name : D_15251ec, 0x20);
        place->nodeCount = patch->nodeCount;
        for (i = 0; i < patch->rackCount; ++i) {
            const RackEntry00ec0170 *entry = &patch->racks[i];
            copyName(place->slots[patch->scope].rackNames[i], entry->name ? entry->name : D_15251ec,
                     0x20);
            if (entry->settings && *entry->settings)
                FUN_00ec3630(place, patch->scope, i, entry->settings);
        }
        place->slots[patch->scope].rackNameCount = patch->rackCount;
        if (patch->settings && *patch->settings)
            FUN_00ec3630(place, patch->scope, patch->rackCount, patch->settings);
        sndxChooseHalf();
        result = 0;
    }
unlock:
    D_5a8e170->lock28.unlock();
    return result;
}
