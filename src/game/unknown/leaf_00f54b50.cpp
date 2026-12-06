/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01382e60.h"

/* derived names: the copy of Object01382e60, written member by member: the
 * int at +0x0 stored, then the references at +0x8 and +0x10 assigned
 * (FUN_00f51cb0 assigns slot 5's result with it) */
void Object01382e60::operator=(const Object01382e60 &other)
{
    status = other.status;
    unknown8 = other.unknown8;
    unknown10 = other.unknown10;
}
