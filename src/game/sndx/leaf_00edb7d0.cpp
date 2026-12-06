/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: how one of the 107 parameters is stored (the table at
 * 0x1520fb0, 16 bytes each): its kind (0 a byte, 1 to 3 a float kept in
 * its range, 4 a float wrapped into [-1, 1)), the group it marks, its offset
 * in the parameters, a default and its range */
struct ParameterInfo00edb7d0 { /* derived name */
    u8 kind;
    u8 group;
    u16 offset;
    f32 initial; /* +0x4 */
    f32 min;     /* +0x8 */
    f32 max;     /* +0xc */
};

extern const ParameterInfo00edb7d0 D_1520fb0[];

/* derived names: the parameters' marks: one bit per parameter in two sets
 * (+0x0 and +0x10) and one per group in two words (+0x20, +0x24); the
 * values follow at the offsets the table gives */
struct Parameters00edb7d0 { /* derived name */
    u32 dirty[4];
    u32 changed[4];    /* +0x10 */
    u32 dirtyGroups;   /* +0x20 */
    u32 changedGroups; /* +0x24 */
};

/* derived name: the value kept in [min, max] */
static inline f32 clampValue(f32 value, f32 min, f32 max) /* derived name */
{
    return value < min ? min : (value > max ? max : value);
}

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
    case 4: {
        const f32 turns = (value + 1.0f) * 0.5f;
        const f32 fraction = turns - static_cast<int>(turns);
        const f32 wrapped = turns >= 0.0f ? fraction : fraction + 1.0f;
        *reinterpret_cast<f32 *>(field) = wrapped * 2.0f - 1.0f;
        break;
    }
    }
    const u8 group = info->group;
    self->changed[word] |= bit;
    self->dirty[word] |= bit;
    self->dirtyGroups |= 1u << group;
    self->changedGroups |= 1u << group;
}
