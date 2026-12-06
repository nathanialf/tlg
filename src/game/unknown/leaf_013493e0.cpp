/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: changes an array of Names by an operation from -3 to 3 (a
 * jump table of seven at 0x155753c): -3 empties it (FUN_01344d90), -2
 * removes the first element equal to the name, -1 the element at the index,
 * 0 assigns the name to the element at the index, 1 inserts the name at the
 * index (appended at the count, FUN_01344a20), 2 appends it, 3 appends it
 * unless an element equals it. An index outside the array changes nothing.
 * FUN_01348360 and FUN_013a6f60 call it. */
// NONMATCHING: 153/239 single-unit at 876 bytes (round 1058S: the append-if-absent written contains() + push()
// keeps the entry's count for the slot, cookbook 22740, and the count's load stays in the entry block). Left:
// insert's byte count, which the base works out before the count is raised (`shl r12d, 2` before `mov [r15+8],
// eax`); tlg_game_array.h's insert written that way (its only user is this function) gave 237/239 in a probe,
// the header restored: the last two are the block's load (`mov rax, [r15]`) before the table's lea in insert's copy.
void FUN_013493e0(Array05943280<Name> *names, const Name &name, int operation,
                  int index) /* derived name */
{
    const int count = names->size();
    switch (operation) {
    case -3:
        names->clear(0);
        break;
    case -2: {
        const int found = names->indexOf(name);
        if (found >= 0)
            names->removeAt(found);
        break;
    }
    case -1:
        if (index >= 0 && index < count)
            names->removeAt(index);
        break;
    case 0:
        if (index >= 0 && index < count)
            names->at(index) = name;
        break;
    case 1:
        names->insert(index, name);
        break;
    case 2:
        names->add(name);
        break;
    case 3:
        if (!names->contains(name))
            names->push(name);
        break;
    }
}
