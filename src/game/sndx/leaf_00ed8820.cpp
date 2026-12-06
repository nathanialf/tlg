/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_instance.h"

/* derived names: FUN_00ed8e50 (0x12a6 bytes) finds the instance of a handle through
 * FUN_00ed88e0 (its fourth and fifth arguments are FUN_00ed88e0's second and
 * third) and acts on it. */
int FUN_00ed8e50(u32 handle, u32 unknown1, void *unknown2, bool unknown3, const char *caller);

/* derived name: passes the handle of every instance that passes the filter
 * to FUN_00ed8e50 with the same arguments */
void FUN_00ed8820(Filter00ed8280 *filter, u32 unknown1, void *unknown2,
                  const char *caller) /* derived name */
{
    const u32 capacity = D_5a8e008->instanceCount;
    SndxInstance05a8e008 **instances =
        static_cast<SndxInstance05a8e008 **>(alloca(capacity * sizeof(SndxInstance05a8e008 *)));
    const u32 count = FUN_00ed8280(instances, capacity, filter, 0);
    for (u32 i = 0; i < count; ++i)
        FUN_00ed8e50(instances[i]->handle, unknown1, unknown2, false, caller);
}
