/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: FUN_013493e0's operation over an array of floats (a jump
 * table of seven): -3 empties it, -2 removes the first element equal to the
 * value, -1 the element at the index, 0 assigns the value to the element at
 * the index, 1 inserts the value at the index, 2 appends it, 3 appends it
 * unless an element equals it. An index outside the array changes nothing.
 * FUN_013487c0 and FUN_013a6f60 call it. */
// NONMATCHING: FUN_01349750: 937 bytes against 965 (measured round 1360S; 1073 when this note was
// first written), the cases' order and jump table as the base. The count
// lives in two registers here (the 32-bit load in eax and its zero extension for the 64-bit search loops, `mov ebx,
// eax` in the entry), where the base loads it once into ebx and uses it both ways; from that the append's index is
// copied (`mov r12d, eax`) and the two appends (case 2, and case 3 after its search) no longer tail-merge: the base's
// case 2 jumps into case 3's growth (`ja 0x1349947`), this build keeps a second growth. removeAt's range check is a
// `sub` here, a `cmp` in the base, from the same register split. Next: the source of the second register (an
// unsigned count, or the size() read in each case) with an IR dump.
// Round 1653E: addUnique assigns a trivially copied element now (FUN_00228880's order), add() still
// constructs it in place, so the two appends differ in the IR and the unit is 1083 bytes; with the same
// assignment in add() (measured, not kept: add() is inlined all over the game and needs a module build to
// rule on) it is 974 bytes, 36/249: nearer the base's 965 than either other state.
void FUN_01349750(Array05943280<float> *values, const float &value, int operation,
                  int index) /* derived name */
{
    const int count = values->size();
    switch (operation) {
    case -3:
        values->clear(0);
        break;
    case -2: {
        const int found = values->indexOf(value);
        if (found >= 0)
            values->removeAt(found);
        break;
    }
    case -1:
        if (index >= 0 && index < count)
            values->removeAt(index);
        break;
    case 0:
        if (index >= 0 && index < count)
            values->at(index) = value;
        break;
    case 1:
        values->insert(index, value);
        break;
    case 2:
        values->add(value);
        break;
    case 3:
        values->addUnique(value);
        break;
    }
}
