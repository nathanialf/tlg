/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_arena.h"
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_bussfxsetup00ec3d00.h"
#include "tlg_types.h"

/* derived names: two functions of sndx_buss_fx.c (the path FUN_00ec1170
 * reports, config/homes.base.txt): the file's error report and the size of
 * a resource's buss and effect setup, written into a buffer when one is
 * given */

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c1b1c[]; /* the source file's path (sndx_buss_fx.c) */
extern const char D_15c1c0f[]; /* "Specified Buss/FX needs more buffer (%d<%d)\n" */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the file's error report (FUN_00eeadf0's shape) */
int FUN_00ec1170(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c1b1c, line, format, args);
        va_end(args);
    }
    return code;
}

int FUN_00efab60(u32 id, Object00efb0a0 **object);                  /* derived name */
int FUN_00efb0a0(Object00efb0a0 *object);                           /* derived name */
int FUN_00efb5d0(Object00efb0a0 *object, void *data, size_t *size); /* derived name */

/* derived names: the buss and effect setup of the resource of `handle`:
 * its data read into the stack (its size asked first), the setup counted
 * and its size stored through `size` when given, then built into `buffer`
 * when one is given and `capacity` holds it (line 487 reports it does
 * not); the resource's object let go */
int FUN_00ec0830(u32 handle, void *buffer, size_t capacity, size_t *size) /* derived name */
{
    Object00efb0a0 *object;
    SndxArena arena;
    size_t length;
    int result;
    if (size)
        *size = 0;
    result = FUN_00efab60(handle, &object);
    if (result < 0)
        return result;
    FUN_00efb0a0(object);
    result = FUN_00efb5d0(object, 0, &length);
    if (result >= 0) {
        BussFxSetup00ec3d00 *data = static_cast<BussFxSetup00ec3d00 *>(alloca(length));
        FUN_00efb5d0(object, data, 0);
        memset(&arena, 0, sizeof arena);
        result = FUN_00ec3d00(&arena, data, handle);
        if (result >= 0) {
            const size_t total = arena.size + arena.alignment;
            if (size)
                *size = total;
            if (buffer) {
                if (total > capacity) {
                    result = FUN_00ec1170(-4, 0, 487, D_15c1c0f, capacity, total);
                } else {
                    arena.memory = reinterpret_cast<u64>(buffer);
                    arena.cursor = reinterpret_cast<u64>(buffer);
                    arena.size = 0;
                    arena.alignment = 0;
                    result = FUN_00ec3d00(&arena, data, handle);
                }
            }
        }
    }
    sndxObjectReadUnlock(object);
    sndxObjectRelease(object);
    return result;
}
