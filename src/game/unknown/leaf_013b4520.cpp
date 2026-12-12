/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_pair013b4520.h"

/* derived names: FUN_013493e0's operation over an array of float pairs (a
 * jump table of seven at 0x1559bb4): -3 empties it, -2 removes the first
 * element equal to the value, -1 the element at the index, 0 assigns the
 * value to the element at the index, 1 inserts the value at the index, 2
 * appends it, 3 appends it unless an element equals it. An index outside
 * the array changes nothing. FUN_013a6f60 and FUN_013ca090 call it. */
// NONMATCHING: 88/298 single-unit, 980 bytes against 1136 (one compile; FUN_013b4990's template as it stands). The
// cases, the jump table and three of the four growths are the base's. Left, as in FUN_013b4990: case 3's append reads
// value.y through a register the base sets before the search and on the empty path (`lea r12, [r14+4]` at 0x13b4758
// and 0x13b480e, `mov ecx, [r12]` at 0x13b4911: a phi of the address made in the append's first block), where this
// build folds the address into the copy's load; from that case 2's append (0x13b46ce, its own growth in the base)
// is tail-merged here into case 3's growth (`ja` into it), one growth short.
void FUN_013b4520(Array05943280<Pair013b4520> *values, const Pair013b4520 &value, int operation,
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
        values->push(value);
        break;
    case 3:
        if (!values->contains(value))
            values->push(value);
        break;
    }
}
