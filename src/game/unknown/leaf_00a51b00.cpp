/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b64f8.h"

/* derived names: FUN_00a51b00 appends a reference to an array of references
 * to Object016b64f8 (tlg_game_array.h's push; the growth is the header's);
 * the body is FUN_001b59d0's byte for byte. Called from 5 sites in 3
 * functions, each on one of the arrays of tlg_game_member057c9390_78.h:
 * FUN_00a48710 (0xa48d21, the elements of +0x258 put in +0x240),
 * FUN_00a50ca0 (0xa50dc1, 0xa50e31: the object it is given, in +0x270) and
 * FUN_00b4b730 (Object016b64f8's slot 7, itself in +0x258). */
void FUN_00a51b00(Array05943280<Ref00503fb0<Object016b64f8>> *array,
                  const Ref00503fb0<Object016b64f8> &value) /* derived name */
{
    array->push(value);
}
