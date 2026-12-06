/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_instance.h"

/* derived name: lists every instance with the filter 1 into a list on the
 * stack (as many places as the block has instances) and passes each to
 * FUN_00ed8520 with true */
void FUN_00ed52a0() /* derived name */
{
    Filter00ed8280 filter;
    filter.flags = 1;
    const u32 capacity = D_5a8e008->instanceCount;
    SndxInstance05a8e008 **instances =
        static_cast<SndxInstance05a8e008 **>(alloca(capacity * sizeof(SndxInstance05a8e008 *)));
    const u32 count = FUN_00ed8280(instances, capacity, &filter, 1);
    for (u32 i = 0; i < count; ++i)
        FUN_00ed8520(instances[i], true);
}
