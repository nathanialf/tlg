/* src/game/sndx/: the sndx runtime (docs/TARGETS.md). FUN_00ec18b0 is sndx_buss_fx.c's (its name
 * stands at 0x15c1b1c), between FUN_00ec1250 and FUN_00ec3630. */
#include "tlg_game_memory.h"
#include "tlg_libc.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_busnode00eccf50.h"
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_racks00ebf6b0.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_runtime.h"
#include "tlg_sndx_text.h"
#include "tlg_types.h"

const char *FUN_00ed2db0(const char *string, char *token, size_t size, const char *delimiters,
                         const char *whitespace);

static const u32 kNodes = 128; /* derived name */

extern const char D_14ccdc0[2];  /* "=" */
extern const char D_15251ec[];   /* "" */
extern const char D_15c2248[5];  /* "; \t\n" */
extern const char D_15c1bb2[27]; /* "Invalid patch format (%p)\n" */
extern const char D_15c1bcd[38]; /* "Needed setup Buss/FX before patching\n" */
extern const char D_15c224d[12]; /* "outputLevel" */
extern const char D_15c2259[16]; /* "isLimiterEnable" */

/* derived names: the parameter blocks 0x30000004 (the output's two levels) and 0x30000003 (its
 * limiter) of the runtime's last rack */
struct Ngs2OutputParam00ec18b0 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    f32 levels[2]; /* +0x8 */
};

struct Ngs2LimiterParam00ec18b0 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    int enable;   /* +0x8 */
    f32 unknownc; /* +0xc: 1.0 */
};

/* derived name: applies a patch to a half of the record: the patch is checked against the half's
 * room, the scope's slot taken off, the output's settings or the runtime's nodes set by the scope,
 * the patch's racks given their settings, the slot's variables set, and a half chosen again; -8 for
 * a patch the half has no room for, -14 without racks, -7 for a scope other than 0 and 1 */
// NONMATCHING: a draft. Linked: 677 instructions of 1,627 (2,668 of 7,547 B), 471 aligned.
// Written: 0xec18b0 to 0xec2009, 0xec328c to the end.
// Not written: 0xec2009 to 0xec328c.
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
    } else if (patch->scope > 1) {
        result = -7;
    } else {
        if (patch->scope == 1) {
            if (patch->settings && *patch->settings) {
                Ngs2Handle00ecc780 *output;
                char setting[0x40];
                char name[0x20];
                char value[0x20];
                const char *rest;
                sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack68, 0, &output);
                for (rest = FUN_00ed2db0(patch->settings, setting, sizeof(setting), D_15c2248, 0);
                     *rest || setting[0];
                     rest = FUN_00ed2db0(rest, setting, sizeof(setting), D_15c2248, 0)) {
                    FUN_00ed2db0(FUN_00ed2db0(setting, name, sizeof(name), D_14ccdc0, 0), value,
                                 sizeof(value), D_15251ec, 0);
                    if (sameString(name, D_15c224d)) {
                        const f32 level = sndxParseFloat(value);
                        Ngs2OutputParam00ec18b0 parameter;
                        parameter.header.size = sizeof(parameter);
                        parameter.header.next = 0;
                        parameter.header.id = 0x30000004;
                        parameter.levels[0] = level;
                        parameter.levels[1] = level;
                        sceNgs2VoiceControl(output, &parameter.header);
                    }
                    if (sameString(name, D_15c2259)) {
                        Ngs2LimiterParam00ec18b0 parameter;
                        const char *p = value;
                        int sign = 1;
                        int number = 0;
                        while (*p == ' ' || *p == '\t')
                            ++p;
                        if (*p == '+') {
                            ++p;
                        } else if (*p == '-') {
                            ++p;
                            sign = -1;
                        }
                        if (*p == '$') {
                            for (++p; *p; ++p) {
                                number <<= 4;
                                if (*p >= '0' && *p <= '9')
                                    number += *p - '0';
                                else if (*p >= 'a' && *p <= 'f')
                                    number += *p - 'a' + 10;
                                else if (*p >= 'A' && *p <= 'F')
                                    number += *p - 'A' + 10;
                                else
                                    break;
                            }
                        } else {
                            for (; *p >= '0' && *p <= '9'; ++p)
                                number = number * 10 + *p - '0';
                        }
                        parameter.header.size = sizeof(parameter);
                        parameter.header.next = 0;
                        parameter.header.id = 0x30000003;
                        parameter.enable = sign * number;
                        parameter.unknownc = 1.0f;
                        sceNgs2VoiceControl(output, &parameter.header);
                    }
                }
            }
        } else {
            for (i = 0; i < kNodes; ++i)
                D_5a8dfa0->nodes[i].reset();
        }
        if (!racks->entryCounts[1]) {
            Ngs2Handle00ecc780 *target;
            Ngs2Handle00ecc780 *source;
            Ngs2Handle00ecc780 *rack68 = D_5a8dfa0->rack68;
            sceNgs2RackGetVoiceHandle(D_5a8dfa0->rack70, 0, &target);
            sceNgs2RackGetVoiceHandle(rack68, 0, &source);
            sndxVoicePatch(target, 0, source);
        }
        for (i = 0; i < patch->rackCount; ++i) {
            Rack00ebf6b0 *rack = &racks->racks[patch->racks[i].rack];
            u32 k;
            rack->unknown14 = 0;
            for (k = 0; k < rack->valueCount; ++k) {
                rack->values[k].unknown0 = 0;
                rack->values[k].unknown4 = 0;
            }
            FUN_00ecf7f0(rack, patch->racks[i].settings);
        }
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
