/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the error report of sndxs_file_request.c (its path at
 * 0x15c5044), the shape of leaf_00edffb0.cpp's FUN_00ee00b0 with its own
 * log mask (bit 0 of 0x179efa4) and 1 for the logger's first argument; its
 * one caller is at 0xf19c1e */
extern u32 D_179efa4; /* derived name: the file layer's log mask */
/* volatile: no code of the executable stores to it (leaf_00edffb0.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c5044[]; /* the source file's path */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

int FUN_00f1a200(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa4 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(1, 1, code, D_15c5044, line, format, args);
        va_end(args);
    }
    return code;
}
