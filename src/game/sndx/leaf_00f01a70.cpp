/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_stream00f00860.h"
#include "tlg_types.h"

/* derived names: a request of a stream (three words): equal to the last one held it counts once
 * more in that entry's first byte; otherwise, while the ring is not full, it is stored in the next
 * slot with a count of one. The ring's size is the int at +0x164 of the runtime's settings (the
 * pointer at 0x5a8e0e0) (callers 0xef6d53, 0xf0154c, 0xf017ab). */
void FUN_00f01a70(Object00f00860 *object, u64 size, u64 unknown10, u64 unknown18) /* derived name */
{
    const u8 count = object->requestCount;
    Request00f01cb0 *last = object->lastRequest();
    if (last && last->size == size && last->unknown10 == unknown10 &&
        last->unknown18 == unknown18) {
        ++last->repeats;
        return;
    }
    const u32 ringSize = D_5a8e0e0->ringSize;
    if (ringSize > count) {
        const u8 next = object->requestWrite;
        Request00f01cb0 *request = &object->requests[next];
        request->repeats = 1;
        request->size = size;
        request->unknown10 = unknown10;
        request->unknown18 = unknown18;
        object->requestWrite = (next + 1) % ringSize;
        object->requestCount = count + 1;
    }
}
