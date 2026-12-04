/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_581cb60; /* derived name: the type of the volumes' objects */
extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */

/* derived names: the script C function "JudgeVolume" (FUN_001db8b0's
 * registration names it, lea at 0x1ddc16; its C name is unknown): the
 * volume slot 13 writes for the scene node the second argument's name
 * names, of the object of the type at 0x581cb60 (or one derived from it)
 * the first argument's name names; 0 for either missing; one result. */
// NONMATCHING: register assignment from the start (674 against 680 bytes): the stack guard's pointer in r13 in the base, r15 in the build, the rest shifted.
int FUN_008448f0(lua_State *state) /* derived name */
{
    Name objectName = nameArgument(state, 1);
    if (Object016aed28 *object = findNamed<Object016aed28>(objectName, D_581cb60)) {
        Name nodeName = nameArgument(state, 2);
        if (Object016b85e0 *node = findNamed<Object016b85e0>(nodeName, D_5939080)) {
            float volume = 0;
            object->slot13(node, &volume);
            pushNumber(state, volume);
            return 1;
        }
        pushNumber(state, 0);
        return 1;
    }
    pushNumber(state, 0);
    return 1;
}
