/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links002e1b30.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

extern Type00503fb0 *D_5829dd0; /* derived name: the locator's type (func_00ab26d0.cpp) */

/* the script C function "Ai2RegisterPlayerGazeLocators" (FUN_002212a0
 * registers it, lea at 0x2238e3): with the world's object at +0x8b8, reads
 * a Name and an object and adds the object's name, when it is a locator, to
 * the list of the name; the kind is tested where the object is read and the
 * choice made for the append (`test bl, bl` at 0x295ecc); returns 0 */
int FUN_00295d50(lua_State *state) /* derived name */
{
    if (Object016a79b0 *owner = D_57c9390->world38->object8b8) {
        Name name;
        ArgumentReader00c8c290 reader(state);
        FUN_00c91140(&reader, &name);
        if (name.index) {
            Object016b9108 *argument;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8c290(&second, &argument);
            Object016b9108 *object = argument;
            const bool isLocator = object->isKindOf(D_5829dd0);
            listOf(owner->lists2a40, name)->add((isLocator ? object : 0)->name);
        }
    }
    return 0;
}
