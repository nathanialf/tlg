/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aed28.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5827d10; /* derived name: the type of the sound's objects */
extern Type00503fb0 *D_5939080; /* derived name: the scene node's type */

/* derived names: the script C function "Sound_JudgeVolume" (FUN_00a44ab0's
 * registration names it, lea at 0xa44b93; its C name is unknown): the
 * volume slot 45 judges for the point at +0x120 of the scene node the
 * second argument's name names, of the object of the type at 0x5827d10
 * (that type itself) the first argument's name names; 0 for either
 * missing (each a push of its own, 0xa45619 and 0xa45627); one result. */
int FUN_00a45430(lua_State *state) /* derived name */
{
    Name objectName = nameArgument(state, 1);
    if (Object016aed28 *object = findNamedOf<Object016aed28>(objectName, D_5827d10)) {
        Name nodeName = nameArgument(state, 2);
        if (Object016b85e0 *node = findNamed<Object016b85e0>(nodeName, D_5939080))
            pushNumber(state, object->slot45(node->unknown120));
        else
            pushNumber(state, 0);
        return 1;
    }
    pushNumber(state, 0);
    return 1;
}
