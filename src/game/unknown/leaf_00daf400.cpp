/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived name: slot 26 of the vtable at 0x16bb0c0 (its pointer at 0x16bb1a0),
 * the vtable stored by FUN_00da4250 FUN_00ddbb60 | home BytecodeReader.cpp:
 * pops the loop on top of the function being compiled, as a tail call of the
 * loops' pop, the instantiation the link folded with the declared types' pop
 * at 0x13bde50 (D15's round 57 addendum: the call is placed where the base's
 * field points, the callee's code compared there) */
void FUN_00daf400(CodeGen016bb0c0 *self) /* derived name */
{
    self->functions.top->loops.pop();
}
