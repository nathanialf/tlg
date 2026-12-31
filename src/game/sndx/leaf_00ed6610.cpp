/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_instance.h"

/* derived name: hands `value` down the nodes of every instance in state 3:
 * the instance's byte at +0xf8 and int at +0x4cc are cleared before its
 * nodes are visited (FUN_00ede520, the flag set when the int at +0x2bc or
 * the byte at +0x532 is) and kept at +0xf7 and +0x4c8 after */
/* the state is read through its volatile field (tlg_sndx_instance.h): a load
 * of its own before the compare (`mov eax, [rbx+0x2c]; cmp eax, 3` at
 * 0xed6684), as FUN_00ed6740 reads it at 0xed67b8 */
void FUN_00ed6610(float value) /* derived name */
{
    const u32 capacity = D_5a8e008->instanceCount;
    SndxInstance05a8e008 **instances =
        static_cast<SndxInstance05a8e008 **>(alloca(capacity * sizeof(SndxInstance05a8e008 *)));
    const u32 count = FUN_00ed8280(instances, capacity, 0, 0);
    for (u32 i = 0; i < count; ++i) {
        SndxInstance05a8e008 *instance = instances[i];
        if (instance->state == 3) {
            instance->unknownF8 = 0;
            instance->unknown4cc = 0;
            Player00edd500 *node = instance->players.prev->player;
            while (node != 0) {
                Player00edd500 *next = node->link.prev->player;
                const bool counted = instance->playing.dirtyGroups != 0;
                FUN_00ede520(node, instance->unknown532 | counted, value);
                node = next;
            }
            instance->unknownF7 = instance->unknownF8;
            instance->unknown4c8 = instance->unknown4cc;
        }
    }
}
