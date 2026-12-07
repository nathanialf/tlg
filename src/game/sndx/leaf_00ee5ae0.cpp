/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_14b35d1[]; /* "%s" */

size_t FUN_00ed2060(char *buffer, size_t size, const char *format, va_list args); /* derived name */

static const u32 kTracePrint = 4; /* derived name */

/* derived name: the trace of the file of FUN_00ee22d0 (its one caller): the
 * copy of FUN_00f054e0 (leaf_00f054e0.cpp) in that file. The base's body
 * formats the constant "%X(%d)\n" (0x15c3838) and leaves rdi out of its
 * register save area: the caller's one format, propagated by the link's
 * IPSCCP. */
// NONMATCHING: single unit the format is the parameter; the base's constant needs FUN_00ee22d0,
// not written, in the module
void FUN_00ee5ae0(const char *format, ...) /* derived name */
{
    const u32 print = D_179efa0 & kTracePrint;
    if (print || D_5a8e0b0 != 0) {
        char text[256];
        va_list args;
        va_start(args, format);
        text[255] = 0;
        text[0] = 0;
        FUN_00ed2060(text, sizeof(text), format, args);
        va_end(args);
        if (print)
            printf(D_14b35d1, text);
    }
}
