/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived name: the log masks by channel (0 the runtime's, 1 the file
 * layer's: leaf_00f1a200.cpp's D_179efa4) */
extern u32 D_179efa0[];
extern const char D_15c3d25[14]; /* "%s(%d): $%x: " */
extern const char D_15c3d33[18]; /* the same, marked "!!! " (mask bit 1) */
extern const char D_15c3d45[18]; /* the same, marked "*** " (mask bit 0) */
extern const char D_14b35d1[3];  /* "%s" */

size_t FUN_00ed2060(char *buffer, size_t size, const char *format, va_list args); /* derived name */
void FUN_00ed2cc0(char *buffer, size_t, const char *format, ...);                 /* derived name */

/* derived name: the runtime's logger: a line of at most 255 characters, the
 * source file's name (without its directory) and line with the code first
 * when a file is given, then the formatted arguments; printed when the
 * channel's log mask holds one of `mask`'s bits */
// NONMATCHING: one instruction: the base copies the mask into eax before the bit 0 test (`mov eax,
// r12d`, then `test al, 2` in the select's block) where the build tests r12b twice; the rest equal in
// a mini with leaf_00ed2cc0.cpp (its unread second argument dropped there). Not a byte level (folds back)
void FUN_00ef9960(u32 channel, u32 mask, int code, const char *file, int line, const char *format,
                  va_list args) /* derived name */
{
    const u32 *logMask = &D_179efa0[channel]; /* derived name */
    char text[256];
    text[255] = 0;
    text[0] = 0;
    if (file) {
        const char *prefix;
        if (mask & 1)
            prefix = D_15c3d45;
        else if (mask & 2)
            prefix = D_15c3d33;
        else
            prefix = D_15c3d25;
        const char *name = file;
        for (const char *p = file; *p; ++p) {
            if (*p == '/' || *p == '\\')
                name = p + 1;
        }
        FUN_00ed2cc0(text, sizeof(text), prefix, name, line, code);
    }
    size_t length = 0;
    if (*text) {
        do
            ++length;
        while (text[length]);
    }
    if (length < sizeof(text))
        FUN_00ed2060(text + length, sizeof(text) - length, format, args);
    else
        FUN_00ed2060(0, 0, format, args);
    if (*logMask & mask)
        printf(D_14b35d1, text);
}
