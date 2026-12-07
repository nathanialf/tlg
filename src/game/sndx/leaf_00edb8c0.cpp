/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived names: another set of parameters merged into these (FUN_00edca40
 * passes a sound's): when the other's group 1 changed, parameter 17 is set
 * to its own value plus the other's parameter 20 times the other's 19
 * (20 not below 0) or 18; then each parameter the other has set and whose
 * group is not among `groups` is taken: copied where these have not set it,
 * else as its kind says (a byte or a float replaced, a float added or
 * multiplied and kept in its range, a float added and wrapped); the marks
 * of what was taken are added to these, the group marks too (group 1's
 * change mark left out). */
// NONMATCHING: 680 of 681 bytes' instructions, one class (round 1470S, 3 compiles): the base keeps
// the clamp's store in its own block (kinds 2 and 3: `vmovss [rcx+r14], xmm4; jmp` to the latch),
// this build shares one store with the wrap (kind 4) and jumps to it (665 bytes). Every other
// instruction is the base's (the bit counter 64-bit unsigned, the group mask tested as `1ul <<`).
void FUN_00edb8c0(Parameters00edb7d0 *self, const Parameters00edb7d0 *other,
                  u32 groups) /* derived name */
{
    if (other->changedGroups & 2) {
        f32 value = self->isSet(17) ? self->unknown6c : 0.0f;
        const f32 bend = other->isSet(20) ? other->unknown78 : 0.0f;
        if (bend != 0.0f)
            value += bend * other->value(bend < 0.0f ? 18 : 19);
        FUN_00edb7d0(self, 17, value);
    }
    for (u32 word = 0; word < 4; ++word) {
        u32 set = other->dirty[word];
        if (!set)
            continue;
        u32 changed = other->changed[word];
        u32 walk = set;
        u32 mine = self->dirty[word];
        const ParameterInfo00edb7d0 *info = &D_1520fb0[word * 32];
        for (u64 bit = 0; walk && bit < 32; ++bit, ++info, walk >>= 1, mine >>= 1) {
            if (!(walk & 1))
                continue;
            if (groups & (1ul << info->group)) {
                set &= ~(1u << bit);
                changed &= ~(1u << bit);
                continue;
            }
            u8 *to = reinterpret_cast<u8 *>(self) + info->offset;
            const u8 *from = reinterpret_cast<const u8 *>(other) + info->offset;
            f32 *toValue = reinterpret_cast<f32 *>(to);
            const f32 *fromValue = reinterpret_cast<const f32 *>(from);
            if (!(mine & 1)) {
                switch (info->kind) {
                case 0:
                    *to = *from;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    *toValue = *fromValue;
                    break;
                }
                continue;
            }
            switch (info->kind) {
            case 0:
                *to = *from;
                break;
            case 1:
                *toValue = *fromValue;
                break;
            case 2:
                *toValue = clampValue(*toValue + *fromValue, info->min, info->max);
                break;
            case 3:
                *toValue = clampValue(*toValue * *fromValue, info->min, info->max);
                break;
            case 4:
                *toValue = wrapValue(*toValue + *fromValue);
                break;
            }
        }
        self->changed[word] |= changed;
        self->dirty[word] |= set;
    }
    self->dirtyGroups |= other->dirtyGroups;
    self->changedGroups |= other->changedGroups & ~2u;
}
