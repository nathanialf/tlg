/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

extern const char D_15c3abf[]; /* "$%d:%s" */

size_t FUN_00ed2060(char *buffer, size_t size, const char *format, va_list args); /* derived name */
void FUN_00ef9ab0(int, u32 mask, int, int, int, const char *format, ...);         /* derived name */

/* derived names: what a traced line is printed for, its source's id first */
struct Source00eeb160 { /* derived name */
    u32 id;             /* +0x0 */
};

struct Object00eeb160 {           /* derived name */
    const Source00eeb160 *source; /* +0x0 */
};

static const u32 kTraceObject = 0x80000; /* derived name */

/* derived name: a formatted line of an object's trace, after its source's id */
void FUN_00eeb160(const Object00eeb160 *object, const char *format, ...) /* derived name */
{
    char text[1024];
    const u32 id = object->source->id;
    va_list args;
    va_start(args, format);
    FUN_00ed2060(text, sizeof(text), format, args);
    va_end(args);
    FUN_00ef9ab0(0, kTraceObject, 0, 0, 0, D_15c3abf, id, text);
}
