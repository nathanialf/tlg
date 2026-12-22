/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_element013742e0.h"

/* FUN_00901010: this unit's copy of the array's append over the water
 * targets' elements (the block grown by half the count plus one, at most
 * 0x40000 elements a step; the count raised behind the null test and the
 * released mark, `cmp dword [rcx+8], 0xdeadc0de`) */
template void Array05943280<Element013742e0>::push(const Element013742e0 &value);
