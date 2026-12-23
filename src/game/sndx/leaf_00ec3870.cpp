/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_types.h"

extern "C" u64 sceKernelReadTsc();
extern "C" u64 sceKernelGetTscFrequency();

extern const char D_14b31ff[3]; /* "%f" */
extern const char D_15c2269[6]; /* "%s=%s" */

/* derived names: a crossfader moved on by `seconds` (leaf_00f0d0f0.cpp's
 * family; 1 while it moves), its values applied through `apply`, the
 * runtime's snprintf (leaf_00ed2c10.cpp) and a rack given a setting */
int FUN_00f0d490(Xfader00f0d330 *xfader, struct Scope00f0ab60 *scope, float seconds);
void FUN_00f0d7f0(Xfader00f0d330 *xfader, struct Scope00f0ab60 *scope,
                  int (*apply)(const Parameter00ec3c00 *, const Scope00ec3c00 *, f32),
                  const Scope00ec3c00 *context);
void FUN_00ed2c10(char *buffer, size_t size, const char *format, ...);
void FUN_00ecf7f0(Rack00ebf6b0 *rack, const char *setting);

/* derived name: the runtime's hook of the buss FX (sndxChooseHalf sets it,
 * leaf_00ebf620.cpp): the live half's crossfaders moved by the time since the
 * last call; for a slot with one that moved or a variable that changed, its
 * variables made again from the crossfaders, each handed to its rack as
 * "member=value" */
// NONMATCHING: 928 bytes for 905; 184 of 195 instructions align with registers masked (round
// 2278S, five compiles). Left: (1) the base's last loop first tests the count the clearing loop read
// (0xec3aa9), behind that loop's byte stores; here it is read again (-fno-strict-aliasing: the bool
// may alias the count). (2) FUN_00ec3c00's address is formed at the crossfaders' loop (0xec3a73),
// here ahead of the slots' loop
void FUN_00ec3870() /* derived name */
{
    Record05a8df90 *record = D_5a8df90;
    if (!record)
        return;
    RecordHalf05a8df90 *half = &record->halves[0];
    for (u32 i = 0; i < 2; ++i) {
        if (record->halves[i].racks) {
            half = &record->halves[i];
            break;
        }
    }
    if (!half)
        return;
    const u64 now = sceKernelReadTsc();
    const float seconds = static_cast<float>(now - half->chosen) / sceKernelGetTscFrequency();
    half->chosen = now;
    for (u32 i = 0; i < 2; ++i) {
        BussFxSlot00ebff80 &slot = half->slots[i];
        int moving = 0;
        if (u32 count = slot.xfaderCount) {
            Xfader00f0d330 *xfader = slot.xfaders;
            do {
                if (FUN_00f0d490(xfader, 0, seconds) == 1)
                    moving = 1;
                ++xfader;
            } while (--count);
        }
        if (moving != 1 && !slot.changed)
            continue;
        const u32 variableCount = slot.variableCount;
        Variable00ec3c00 *variables = slot.variables;
        for (size_t j = 0; j < variableCount; ++j)
            variables[j].set = false;
        const Scope00ec3c00 scope = {half, i};
        if (u32 count = slot.xfaderCount) {
            Xfader00f0d330 *xfader = slot.xfaders;
            do {
                FUN_00f0d7f0(xfader, 0, FUN_00ec3c00, &scope);
                ++xfader;
            } while (--count);
        }
        for (u32 j = 0; j < slot.variableCount; ++j) {
            const Variable00ec3c00 &variable = slot.variables[j];
            char setting[0x40];
            char value[0x40];
            FUN_00ed2c10(value, sizeof(value), D_14b31ff, variable.value);
            Racks00ebf6b0 *racks = half->racks;
            if (!racks)
                continue;
            const u32 entry = variable.group + racks->firstEntries[variable.type];
            if (entry >= racks->entryCount || !racks->entries)
                continue;
            const u32 rack = racks->entries[entry].rack;
            FUN_00ed2c10(setting, sizeof(setting), D_15c2269, variable.member, value);
            FUN_00ecf7f0(&racks->racks[rack], setting);
        }
        slot.changed = 0;
    }
}
