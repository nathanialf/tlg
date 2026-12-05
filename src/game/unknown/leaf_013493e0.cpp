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
// NONMATCHING: 67/241 single-file, 882 bytes against 876 (round 755E: add and clear(size) over Names are calls,
// tlg_game_array.h's end; the count read once at the top). The base keeps the count's load in the entry block
// before the range check (`mov eax, [r15+8]; cmp edx, 6; mov r12d, eax; ja`), addUnique's slot index in r12 from
// that copy; the build's load is sunk into the jump table's block (MachineSink: no use on the default edge).
// insert and addUnique are inlined in both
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
        names->addUnique(name);
        break;
    }
}
