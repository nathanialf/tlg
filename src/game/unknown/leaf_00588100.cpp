/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_entry00588100.h"

/* FUN_00588100: this unit's copy of the array's append over the entries (the
 * block grown by half the count plus one, at most 0x40000 elements a step) */
template void Array05943280<Entry00588100>::push(const Entry00588100 &value);

/* FUN_0135b4b0: the append of another array of the entries (room made for
 * both counts, then each entry appended through FUN_00588100), out of line
 * until its caller FUN_005897a0 is written */
// NONMATCHING: the callee. append() calling add() is the template's form: the append over counted
// references (0x13a6db0, a row) calls add 0x138e360 and the one over Names (0x134cea0) add 0x1344a20,
// both rows returning the index (`mov eax, r15d`). FUN_00588100 is then add() over the entries, its return
// read by neither caller (0x135b4b0, 0x586470) and dropped at the link, which leaves push()'s
// bytes. Here add() has this append as its only caller in the module: the unit's bitcode keeps the
// call, the link's inliner takes it (a local function's last call). With FUN_00586470
// (leaf_00586470.cpp, a draft: five calls of add()) in the module, add() stays out of line and this
// append is equal (mini of the two units and func_00503fb0.cpp, round 1789E); its row waits for
// FUN_00588100's row named for add(), which the mini cannot show equal (push and add alike 50/65
// there: the module-only tail).
template void Array05943280<Entry00588100>::append(const Array05943280<Entry00588100> &);
