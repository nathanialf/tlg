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

int FUN_008f3510(lua_State *state) /* derived name */
{
    int results = 0;
    if (argumentCount(state) >= 2) {
        Object016b9108 *object;
        ArgumentReader00c8c290(state).readObject(&object);
        if (object && object->isKindOfInLine(D_59385b8)) {
            ArgumentReader00c8c290(state, 1).readObject(&object);
            if (object && object->isKindOfInLine(D_581fa40)) {
                pushBoolean(state, true);
                results = 1;
            }
        }
    }
    return results;
}
