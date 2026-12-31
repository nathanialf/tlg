/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_libc.h"
#include "tlg_sndx_instance.h"

/* derived name: the instance of a handle let go (not traced) */
int FUN_00eda100(u32 handle); /* derived name */

/* derived names: every instance in state 3 (called by FUN_00f02670): one
 * with no node left that is not yet marked (bit 8 of +0xf0) is kept in
 * state 5 when its count at +0x550 is positive (one taken from it) or -1,
 * else marked; one whose int at +0x30 is negative is marked in bit 9; then
 * an instance with no node and no user that is not held (bit 0 of +0xd0
 * without bit 6 of +0x2c4) is let go, any other has its nodes and its own
 * block reset. The flags are changed under the instance's lock. */
// NONMATCHING: 144/196, 826 bytes against 828 (round 1551D, two compiles): the state's read (volatile,
// tlg_sndx_instance.h), the locks, the marks and the let-go test are the base's. Left: the nodes' walk:
// the base keeps it unrotated (the let-go test's `cmp qword [rax+0x10], 0` stands alone and the walk
// is entered at its own load and test of +0x10, `jmp` into the bottom), here the walk is rotated and its
// guard shares the let-go test's load; then the block's clearing, whose 16-byte store the base copies
// into both arms of the alignment test
void FUN_00ed6740() /* derived name */
{
    const u32 capacity = D_5a8e008->instanceCount;
    SndxInstance05a8e008 **instances =
        static_cast<SndxInstance05a8e008 **>(alloca(capacity * sizeof(SndxInstance05a8e008 *)));
    const u32 count = FUN_00ed8280(instances, capacity, 0, 0);
    for (u32 i = 0; i < count; ++i) {
        SndxInstance05a8e008 *instance = instances[i];
        if (instance->state != 3)
            continue;
        u16 flags = instance->unknownF0;
        if (!(flags & 0x100) && !instance->players.prev->player) {
            const bool kept = instance->unknown550 > 0 || instance->unknown550 == -1;
            sndxInstanceLock(instance);
            if (kept) {
                instance->state = 5;
                if (instance->unknown550 > 0)
                    --instance->unknown550;
                sndxInstanceUnlock(instance);
                continue;
            }
            flags = (instance->unknownF0 & ~4) | 0x100;
            instance->unknownF0 = flags;
            sndxInstanceUnlock(instance);
        }
        if (!(flags & 0x200) && instance->unknown30 < 0) {
            sndxInstanceLock(instance);
            instance->unknownF0 |= 0x200;
            sndxInstanceUnlock(instance);
        }
        const bool held = !(instance->playing.unknown28 & 0x40) && (instance->flags & 1);
        if (!held && !instance->players.prev->player && !(instance->users & 0x7fffffff)) {
            FUN_00eda100(instance->handle);
            continue;
        }
        for (Player00edd500 *node = instance->players.prev->player; node;
             node = node->link.prev->player)
            FUN_00edcf70(node);
        instance->unknown532 = 0;
        clearMemory(instance->playing.changed, sizeof(instance->playing.changed));
        instance->playing.dirtyGroups = 0;
        instance->playing.unknown29 = instance->playing.unknown28;
    }
}
