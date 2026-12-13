/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_tail003690c0.h"

/* derived names: the name of the joint a weight along the tail picks, under
 * the array's lock: the weight held between 0 and 1, times the last index,
 * rounded (half added, to an int and back), the empty name when there are
 * no joints */
// NONMATCHING: 89/106 single-unit, 411 bytes for 408 (round 1852C, the body now pickName,
// tlg_game_tail003690c0.h, shared with FUN_00369370; the lock's flags copy is the base's): the
// end only: the base returns nothing in rax (no `mov rax, rdi` after the result's store at
// 0x369226, the copy in edx, the result's address in rax) where a Name returned by value hands
// its address back: the base's is a function with no result that makes the Name at its first
// argument (a constructor's form; 0x369260 stores nothing to the slot before the call), not
// found.
Name FUN_003690c0(Tail003690c0 *tail, float value) /* derived name */
{
    return pickName(tail->joints30, value);
}
