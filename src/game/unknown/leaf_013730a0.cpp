/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object01372e50.h"

/* The destructor of an array of credits (Credit008a9640,
 * tlg_game_object01372e50.h: `shl r13, 4; mov r15, [r12+r13+8]`, the name at
 * [r12+r13] released after the reference): the array's own member, a
 * function of its own in the executable, instantiated here. */
template Array05943280<Credit008a9640>::~Array05943280();
