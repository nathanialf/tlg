/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00edffb0.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c4289[]; /* the source file's path */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the error report of a file of the runtime (its path at 0x15c4289),
 * the shape of leaf_00ee21e0.cpp's FUN_00ee0540; its second parameter is not read */
int FUN_00f01190(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c4289, line, format, args);
        va_end(args);
    }
    return code;
}
