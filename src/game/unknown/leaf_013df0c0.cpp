/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013cfb60.h"

/* derived names: the setter beside the getter FUN_013dd790: the counted
 * reference at +0x1d38 of the object takes the value of another one, by
 * compare-and-swap. A member taking the reference by value: the fading
 * units hand it to their update of a reference as a pointer to member, with
 * a copy of the reference made for the call (FUN_00f53a70, func_00f507f0.cpp). */
void Object013cfb60::FUN_013df0c0(AtomicRef0045c470<Object016b9108> value) /* derived name */
{
    unknown1d38 = value;
}
