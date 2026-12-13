/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array058339c0.h"

/* derived names: FUN_00b46580 appends a reference to the array at 0x58339c0
 * (tlg_game_array.h's push), which the function reaches directly. Its one
 * caller is slot 7 of Object016cffe8 (FUN_0139b7f0, at 0x139b904 and, for a
 * null object, at 0x139b96e), under the array's lock. The array's append
 * over this element type has this one caller, and the link inlines it here,
 * where the append over a class other units append too stays a call
 * (FUN_0138e360). */
void FUN_00b46580(const Ref00503fb0<Object016cffe8> &value) /* derived name */
{
    D_58339c0.push(value);
}
