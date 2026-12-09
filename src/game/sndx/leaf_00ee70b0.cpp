/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_placement.h"
#include "tlg_types.h"

/* derived name: a sound placed by the point in parameters `id` to `id` + 2
 * (FUN_00ee6440 passes 28 and 31): FUN_00ef9110's code in another unit
 * (leaf_00ef9110.cpp): its direction added, its level scaled by the
 * distance in the x-z plane (at most 1), its elevation added and kept
 * within half a turn either way; nothing for the point (0, 0, 1) */
void FUN_00ee70b0(Placement00ef9110 *placement, const Parameters00edb7d0 *parameters,
                  u32 id) /* derived name */
{
    const f32 x = parameterOf(parameters, id);
    const f32 y = parameterOf(parameters, id + 1);
    const f32 z = parameterOf(parameters, id + 2);
    if (x != 0.0f || y != 0.0f || z != 1.0f) {
        const f32 distance = sndxMin(sndxSqrt(x * x + z * z), 1.0f);
        f32 direction = 0.0f;
        if (x != 0.0f || z != 0.0f)
            direction = turnsOf(sndxAtan2(x, z));
        f32 elevation = 0.0f;
        if (y != 0.0f || distance != 0.0f)
            elevation = turnsOf(sndxAtan2(y, distance));
        placement->direction += direction;
        placement->level *= distance;
        placement->elevation = clampValue(placement->elevation + elevation, -0.5f, 0.5f);
    }
}
