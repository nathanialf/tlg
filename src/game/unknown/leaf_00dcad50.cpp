/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"
#include "tlg_types.h"

/* derived names: a call of a script function recorded (FUN_00dca840's
 * twin for a C function): the state's record when it changed, a record of
 * tag 2 with the function's code (its proto's address, big-endian), and a
 * buffer that came out full handed to FUN_00dca5c0 */
void FUN_00dcad50(Writer00dcaee0 *writer, lua_State *s, HksClosure *closure) /* derived name */
{
    writeState(writer, s);
    FUN_013bcc20(writer, 2);
    writer->buffer->write(reinterpret_cast<u64>(closure->proto));
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}
