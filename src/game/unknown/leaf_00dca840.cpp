/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"
#include "tlg_types.h"

struct CClosure00dca9c0; /* leaf_00dca9c0.cpp */

void FUN_00dca9c0(Writer00dcaee0 *writer, lua_State *s,
                  CClosure00dca9c0 *function); /* derived name */

/* derived names: a call of a C function recorded: the state's record when
 * it changed, a record of tag 0 with the function's address (big-endian), a
 * buffer that came out full handed to FUN_00dca5c0, then the function's
 * name (FUN_00dca9c0) */
// NONMATCHING: 373 bytes for 377, 38/97 single-unit (round 1328E, 1 compile): blocks, calls, stores and
// the swaps' operations are the base's; left FUN_00dcaee0's class (the base makes each swap's four copies,
// then the shifts, masks and ors as groups; this build term by term) and 0xff000000 in r12d, the writer in
// rbx (the base the reverse).
void FUN_00dca840(Writer00dcaee0 *writer, lua_State *s,
                  CClosure00dca9c0 *function) /* derived name */
{
    writeState(writer, s);
    FUN_013bcc20(writer, 0);
    writer->buffer->write(reinterpret_cast<u64>(function));
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
    FUN_00dca9c0(writer, s, function);
}
