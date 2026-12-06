/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01476130.h"

/* derived names: the setter beside the getter FUN_0147ac60: the counted
 * reference at +0x17b8 of the object takes the value of another one, by
 * compare-and-swap. A member taking the reference by value, as the first
 * four setters are (tlg_game_object01476130.h). */
void Object01476130::FUN_0147b050(AtomicRef0045c470<Object016b9108> value) /* derived name */
{
    unknown17b8 = value;
}
