/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013c8500.h"

/* derived names: the walk of a thread (kind 8 of a value; FUN_00dd0ce0, FUN_00dd1d60 and FUN_00dd2120 call it by address): slot 42, then, when
 * the pointer is set and the object is walked for the first time, slots
 * 81, 3 (its mark, 0xdd0ce0 in the vtable at 0x16bba90) and 120 */
void Object013c8500::visit(const Record00dd0ce0 *thread)
{
    beforeThread(thread);
    if (thread && firstVisit(thread)) {
        enterThread(thread);
        visit00dd0ce0(thread);
        afterThread(thread);
    }
}
