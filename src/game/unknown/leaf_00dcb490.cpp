/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks_profiler.h"

/* derived names: a C closure as this unit reads it: its function at +0x10
 * and the 16-bit word at +0x22 (HksCClosure's unknown22; bit 1 the profiler's
 * named mark, leaf_00dca9c0.cpp) */
struct CClosure00dcb490 { /* derived name */
    u8 unknown0[0x10];
    u64 function; /* +0x10 */
    u8 unknown18[0xa];
    u16 flags; /* +0x22 */
};

/* derived names: a record of tag 0xe (tlg_hks_profiler.h), a C closure
 * made (FUN_00dd6ba0, lua_pushcclosure's form, with a profiler): the
 * closure's address, its function and bit 2 of its flags as a 16-bit value
 * (big-endian); a buffer that came out full is handed to FUN_00dca5c0 */
void FUN_00dcb490(Writer00dcaee0 *writer, CClosure00dcb490 *closure) /* derived name */
{
    FUN_013bcc20(writer, 0xe);
    writer->buffer->write(u64(closure));
    writer->buffer->write(closure->function);
    writer->buffer->write(u16((closure->flags >> 2) & 1));
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}
