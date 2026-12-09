/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the script C function "CustomWaterTarget_DrawDebugMesh"
 * (registered at 0x9007a4 with its usage "CustomWaterTarget_DrawDebugMesh(
 * debugMesh, waterTarget)"): with at least two arguments, reads the first
 * and the second as objects through FUN_00c8c290 (as leaf_00ab7dc0.cpp's);
 * when the first is of the class the pointer at 0x59385b8 holds (the debug
 * mesh's, leaf_008f3440.cpp) and the second of the class at 0x581fa40, pushes
 * true and returns 1; 0 otherwise. Nothing is drawn in this build. */
extern Type00503fb0 *D_59385b8; /* derived name: the debug mesh's class */
extern Type00503fb0 *D_581fa40; /* derived name: the water target's class */

// NONMATCHING: the result's zeros: the base zeroes r14d at entry and after the first read and
// holds it across the second call (two phis); the build has a third zero after the second read.
// Each zero is a phi constant of one scope end (MachineCSE.cpp:365-428 merges two only when one
// PHI uses both): the base's second read fails into the SAME join as the first, so the second
// reader has no scope end of its own. Measured equal, both REFUSED or not shown by the bytes:
// (1) the readers as temporaries of a const-reference FUN_00c8c290 (a second signature for a
// function 185 units call by pointer: refused, round 1661E); (2) a default constructor and a
// set(state, 1) with both readers declared at the scope's start: the base's second reader
// stores state, +0x8, +0x14 and the index in the constructor's own order (0x8f35af to 0x8f35de),
// so the bytes do not show a separate set. Excluded by bytes, round 1661E: the second failure as
// `return 0` inside the inner scope (every edge is threaded to the return: ONE zero, in eax,
// 311 B). What remains: a pointer-signature form in which the second reader's lifetime ends
// with the first's (one join for both failures, the entry's zero apart).
int FUN_008f3510(lua_State *state) /* derived name */
{
    int results = 0;
    if (argumentCount(state) >= 2) {
        Object016b9108 *object;
        ArgumentReader00c8c290 mesh(state);
        FUN_00c8c290(&mesh, &object);
        if (object && object->isKindOfInLine(D_59385b8)) {
            ArgumentReader00c8c290 target(state, 1);
            FUN_00c8c290(&target, &object);
            if (object && object->isKindOfInLine(D_581fa40)) {
                pushBoolean(state, true);
                results = 1;
            }
        }
    }
    return results;
}
