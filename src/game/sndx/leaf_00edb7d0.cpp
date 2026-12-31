/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived name: the parameters' table, one entry an id (0 to 106): its kind, its
 * group, its field's offset in the parameters, its initial value and its range
 * (read by FUN_00edb8c0 and, folded, by FUN_00ecc9a0 and FUN_00ee6440 as well) */
const ParameterInfo00edb7d0 D_1520fb0[107] = {
#include "gen/D_1520fb0.inc"
};

/* derived name: sets one parameter (ids above 106 ignored) as its table
 * entry says and marks it and its group */
void FUN_00edb7d0(Parameters00edb7d0 *self, u32 id, f32 value) /* derived name */
{
    if (id >= 107)
        return;
    const u32 word = id >> 5;
    const u32 bit = 1u << (id & 31);
    const ParameterInfo00edb7d0 *info = &D_1520fb0[id];
    u8 *field = reinterpret_cast<u8 *>(self) + info->offset;
    switch (info->kind) {
    case 0:
        *field = static_cast<int>(clampValue(value, info->min, info->max));
        break;
    case 1:
    case 2:
    case 3:
        *reinterpret_cast<f32 *>(field) = clampValue(value, info->min, info->max);
        break;
    case 4:
        *reinterpret_cast<f32 *>(field) = wrapValue(value);
        break;
    }
    const u8 group = info->group;
    self->changed[word] |= bit;
    self->dirty[word] |= bit;
    self->dirtyGroups |= 1u << group;
    self->changedGroups |= 1u << group;
}
