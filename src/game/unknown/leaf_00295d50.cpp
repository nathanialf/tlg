/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links002e1b30.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

extern Type00503fb0 *D_5829dd0; /* derived name: the locator's type (func_00ab26d0.cpp) */

/* the script C function "Ai2RegisterPlayerGazeLocators" (FUN_002212a0
 * registers it, lea at 0x2238e3): with the world's object at +0x8b8, reads
 * a Name and an object and adds the object's name, when it is a locator, to
 * the list of the name; returns 0 */
// NONMATCHING: 43/184 in the module, 754 bytes against 484: the link inlines the lists' insert
// (FUN_01349280) here, its one caller in the module; the base calls it from here and from
// FUN_00aaba60 ("Ai2AddInterest", a pushfq wall, not written), the second caller the link needs
// to keep the call. Equal before it but for the frame (sub rsp 0x68 against 0x58).
int FUN_00295d50(lua_State *state) /* derived name */
{
    if (Object016a79b0 *owner = D_57c9390->world38->object8b8) {
        Name name;
        ArgumentReader00c8c290 reader(state);
        FUN_00c91140(&reader, &name);
        if (name.index) {
            Object016b9108 *object;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8c290(&second, &object);
            Object016b9108 *locator = object->isKindOf(D_5829dd0) ? object : 0;
            owner->listOf(name)->add(locator->name);
        }
    }
    return 0;
}
