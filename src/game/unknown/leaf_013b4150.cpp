/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"

/* derived names: FUN_013493e0's operation over an array of 8-byte values
 * (`cmp qword [rax+rdi*8], rdx`; a jump table of seven at
 * 0x1559b98): -3 empties it, -2 removes the first element equal to the
 * value, -1 the element at the index, 0 assigns the value to the element
 * at the index, 1 inserts the value at the index, 2 appends it, 3 appends
 * it unless an element equals it. An index outside the array changes
 * nothing. FUN_013a6f60 (a number read by its text) and FUN_013ca090 (one
 * read by FUN_00c8c990) call it; FUN_01349b20 is its twin */
void FUN_013b4150(Array05943280<s64> *values, const s64 &value, int operation,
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
        if (!values->contains(value))
            values->push(value);
        break;
    }
}
