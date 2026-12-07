/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_instance.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_types.h"

static const u32 kLevelOverride = 0x10000; /* derived name */

/* derived name: an instance's gain set again (parameter 3), under its lock
 * when `locked`: none while it is muted (+0xfa when the record's +0x70 is 1,
 * or 0 with the block's +0x46c clear; +0xfb; another instance heard alone),
 * else its two factors, the block's volume and each of its categories' level
 * (the override in the level's low 16 bits, or the category's volume, fade
 * and level), then its last factor */
// NONMATCHING: 539 bytes = base, one compile, every block the base's. Left: the base converts the
// block's volume and the category's volume from a register (`mov ecx, [rax+0x54]`, `mov ebx,
// [rax+4*rdi+0x58]`; the peephole does not fold a load into cvtsi2ss, so in its IR each load sat in
// an earlier block than its conversion), here folded; the categories' flags load after the volume
// and the loop's `shr` sets the flags for its branch (here a separate `test`)
void FUN_00ed8520(SndxInstance05a8e008 *instance, bool locked) /* derived name */
{
    if (locked)
        sndxSpinLock(&instance->lock10c);
    float gain = 0.0f;
    bool muted = false;
    if (instance->unknownFA) {
        const u32 mode = D_5a8e170->unknown70;
        if (mode == 1 || (mode == 0 && D_5a8e008->unknown46c == 0))
            muted = true;
    }
    if (!muted && !instance->unknownFB) {
        Block05a8e008 *block = D_5a8e008;
        if (block->unknown158 == 0xffffffffu || block->unknown158 == instance->handle) {
            gain = instance->unknown42c * instance->unknown430 * (block->volume / 16384.0f);
            u32 i = 0;
            for (u32 flags = instance->categoryFlags; flags; flags >>= 1, ++i) {
                if (!(flags & 1))
                    continue;
                s32 level;
                if (block->categoryLevels[i] & kLevelOverride) {
                    level = block->categoryLevels[i] & 0xffff;
                } else {
                    gain = gain * (block->categoryVolumes[i] / 16384.0f) *
                           block->categoryFades[i].current;
                    level = block->categoryLevels[i];
                }
                gain = gain * (level / 16384.0f);
            }
            gain = gain * instance->unknown444;
        }
    }
    FUN_00edb7d0(&instance->parameters, 3, gain);
    if (locked)
        sndxSpinUnlock(&instance->lock10c);
}
