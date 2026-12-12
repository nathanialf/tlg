/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"

/* derived name: the interest system's tick with its owner and the step;
 * not traced */
void FUN_00aa8750(Object016b9108 *system, Object016b2930 *owner, float step);

/* derived names: slot 10 of the vtable at 0x16b2930, typed with the
 * component's view of the object its callers hand it (FUN_00471930): whether
 * "suspend" is set and was not the last time into +0x98, the value kept at
 * +0x94; while suspended (1), slot 17 when that changed or a posture update
 * is asked; otherwise the arrays at +0x4e0 and +0x450 and the int at +0x490
 * emptied, then, unless bit 0 of "debugSuspend" is set ("reqCtrlCmds"
 * emptied instead, and nothing more), slot 17 and the interest system's tick
 * with the step; the posture request cleared */
// NONMATCHING: 11/117, 511 bytes against 495: the build threads the not-suspended edge past
// the two stores (stores of 0 duplicated, `je` straight to the emptying) and so tests the
// compare again for slot 17 (`cmp ecx, eax`); the base keeps the && as a value (`xor ecx, ecx`
// or `setne cl`, joined), stores it, then tests `suspend == 1` and the joined value (0xa8e0b8 to
// 0xa8e0d0). Reading the field again for the == 1 test gives the same bytes; the source of the
// join's survival is the open lead
void FUN_00a8e090(Component00503fb0 *component, float step)
{
    Object016b2930 *self = reinterpret_cast<Object016b2930 *>(component);
    const int suspended = self->suspend;
    const int changed = suspended && self->unknown94 != suspended;
    self->unknown98 = changed;
    self->unknown94 = suspended;
    if (suspended == 1) {
        if (changed || self->reqUpdatePosture)
            self->FUN_0042da30();
    } else {
        self->debugSegments.removeAll();
        self->commands.removeAll();
        self->unknown490 = 0;
        if (self->flags44c & 1) {
            self->reqCtrlCmds.removeAll();
            return;
        }
        self->FUN_0042da30();
        FUN_00aa8750(self->interestSystem.get(), self, step);
    }
    self->reqUpdatePosture = 0;
}
