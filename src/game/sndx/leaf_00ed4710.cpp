/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00edffb0.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c274a[]; /* the source file's path (sndx_helpers.c) */

void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args); /* derived name */

/* derived name: the error report of sndx_helpers.c (its path at 0x15c274a),
 * the shape of leaf_00edf760.cpp's FUN_00edf760; its second parameter is not
 * read. One call in the executable (0xf04de1, FUN_00f03a60's unknown
 * setting, "Unknown string parameter name (%s=%s)\n" at line 1797, code -7),
 * whose constants the base's body holds in place of the parameters (the
 * caller leaves rdi to rcx unset: the link's IPSCCP over its one call). */
// NONMATCHING: single unit the code, the line and the format are read from the parameters
// (rdi, rdx, rcx); the base's constants (-7, 0x705, 0x15c2781) need FUN_00f03a60, not written,
// in the module
void FUN_00ed4710(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c274a, line, format, args);
        va_end(args);
    }
}
