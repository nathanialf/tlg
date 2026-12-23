/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_bussfx05a8df90.h"
#include "tlg_types.h"

extern "C" u64 sceKernelReadTsc();
extern "C" u64 sceKernelGetTscFrequency();

extern const char D_14b31ff[3]; /* "%f" */

/* derived names: a crossfader moved on by `seconds` (leaf_00f0d0f0.cpp's
 * family; 1 while it moves) and its values applied through `apply` */
int FUN_00f0d490(Xfader00f0d330 *xfader, struct Scope00f0ab60 *scope, float seconds);
void FUN_00f0d7f0(Xfader00f0d330 *xfader, struct Scope00f0ab60 *scope,
                  int (*apply)(const Parameter00ec3c00 *, const Scope00ec3c00 *, f32),
                  const Scope00ec3c00 *context);

/* derived name: the runtime's hook of the buss FX (sndxChooseHalf sets it,
 * leaf_00ebf620.cpp): the live half's crossfaders moved by the time since the
 * last call; for a slot with one that moved or a variable that changed, its
 * variables made again from the crossfaders, each handed to its rack as
 * "member=value" */
// NONMATCHING: 905 bytes for 905 with the sndx units compiled without -fno-strict-aliasing, 191 of
// 195 instructions aligned with registers masked (round 2280S). With the flag the clearing loop
// reads the count and the array at each pass. Left without it: (1) the base forms the
// crossfaders' address apart from its load (0xec3a67, 0xec3a7a); (2) `mov al, 1` ahead of the
// array's load (0xec3b05); (3) the variable's type is read ahead of the racks' null test
// (0xec3b1d), here behind it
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
        for (size_t j = 0; j < slot.variableCount; ++j)
            slot.variables[j].set = false;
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
            char value[0x40];
            FUN_00ed2c10(value, sizeof(value), D_14b31ff, variable.value);
            setRackParameter(half, variable.type, variable.group, variable.member, value);
        }
        slot.changed = 0;
    }
}
