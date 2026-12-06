/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

/* derived names: the object an instance points to at +0x38 (FUN_00ed8280
 * passes it here at 0xed838f, then reads its +0x20), read under a count of
 * readers at +0x18 */
struct Object00efb0a0 { /* derived name */
    u8 unknown0[0x18];
    s32 readers; /* +0x18: sndxReadLock's */
};

/* derived name: one reader more of the object, -7 when there is none */
int FUN_00efb0a0(Object00efb0a0 *object) /* derived name */
{
    if (!object)
        return -7;
    sndxReadLock(&object->readers);
    return 0;
}
