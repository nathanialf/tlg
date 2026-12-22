/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b89c8.h"

/* derived name: the complete destructor: the body is empty; the members
 * are torn down, last first. FUN_00c83850, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016b89c8::~Object016b89c8() {}

lua_State *Object016b89c8::state() const
{
    return thread ? thread->state : 0;
}
