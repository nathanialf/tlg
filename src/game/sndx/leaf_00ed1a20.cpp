/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the second entry of a table of two callbacks at 0x57ac9c0 in
 * .data (its first FUN_00ed19c0; lea at 0xec577b and on in FUN_00ec4540):
 * passes the pointer at +0x0 of its argument, null skipped, to the function
 * the pointer at 0x57ad998 holds and returns 0. The pointer is the game's
 * object (stored at 0xeb467b, called from nine sites from 0xeb5990), declared
 * here and defined by the game module's stand-in: the base calls through it
 * PC-relative (`call [rip]`). The types are not traced. */
struct Object00ed1a20 { /* derived name */
    void *unknown0;
    u64 size; /* +0x8: the bytes FUN_00ed19c0 asks for */
};

extern void *(*D_57ad990)(u64 size);
extern void (*D_57ad998)(void *pointer);

extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it (leaf_00eeac70.cpp) */
extern volatile s32 D_5a8e0b0; /* derived name */
extern const char D_15c445a[]; /* the source file's path (sndx_system.c) */
extern const char D_15c42ee[]; /* "Couldn't allocate memory (%d)\n" */

int FUN_00ef9960(int, int, int code, const char *file, int line, const char *format,
                 va_list args); /* derived name */

/* derived name: the error report of the file (the shape of
 * leaf_00eeac70.cpp's FUN_00eeadf0); its second parameter is not read (the
 * callers leave rsi unset) */
// NONMATCHING: list-ilp order, the base computes the va_list's address first
// (`lea rcx, [rbp - 0x30]`), the build the overflow area (FUN_00eeadf0's residual)
int FUN_00f03510(int code, int, int line, const char *format, ...) /* derived name */
{
    if ((D_179efa0 & 1) || D_5a8e0b0 != 0) {
        va_list args;
        va_start(args, format);
        FUN_00ef9960(0, 1, code, D_15c445a, line, format, args);
        va_end(args);
    }
    return code;
}

static const int kOutOfMemory = 0x804a020c; /* derived name */

/* derived name: a block from the allocation hook; none is reported (line 76
 * of sndx_system.c) */
static inline void *sndxSystemAllocate(u64 size) /* derived name */
{
    void *block = D_57ad990(size);
    if (!block) {
        FUN_00f03510(-4, 0, 76, D_15c42ee, size);
        return 0;
    }
    return block;
}

/* derived name: the first entry of the table: the block of the size at +0x8
 * stored at +0x0; none is answered with the out-of-memory code */
int FUN_00ed19c0(Object00ed1a20 *self) /* derived name */
{
    self->unknown0 = sndxSystemAllocate(self->size);
    return self->unknown0 ? 0 : kOutOfMemory;
}

int FUN_00ed1a20(Object00ed1a20 *self) /* derived name */
{
    if (self->unknown0)
        D_57ad998(self->unknown0);
    return 0;
}
