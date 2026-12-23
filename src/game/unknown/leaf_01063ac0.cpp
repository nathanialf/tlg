/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_element01063ac0.h"

/* FUN_01063ac0 appends a copy of a triangle to the array (tlg_game_array.h's
 * push). Never in line (D106): the text refers to it twice, by the two calls
 * of FUN_010532f0 (0x10539e7, 0x1053bf2) and by no jump; its growth's limit,
 * 0xaaaa elements, stands in no caller, so no copy of the body does; and
 * without the mark it goes in line at both calls, its cost 205 of 225. The
 * dearer copies tried for the vector (by lanes, or its four floats read
 * first) are called, but their bodies are not the base's. */
NOINLINE void FUN_01063ac0(Array05943280<Element01063ac0> *array,
                           const Element01063ac0 &triangle) /* derived name */
{
    array->push(triangle);
}
