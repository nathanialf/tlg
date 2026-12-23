/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record00c71690.h"

/* FUN_013aa640: the name's place. Past the end of the list the name is found
 * or appended, and the next place follows the last one. Inside it a name not
 * found takes the next place; one that is found keeps its own, the next place
 * moved past it when it is the one, or up to it when it stands further on */
int FUN_013aa640(List00c71690<Name> *list, const Name &name) /* derived name */
{
    Array01343a80<Name> &names = list->array;
    const int next = list->next;
    if (u32(next) >= names.size()) {
        const int index = list->indexOrAppend(name);
        if (u32(index + 1) == names.size())
            list->next = names.size();
        return index;
    }
    const int found = names.indexOf(name);
    if (found < 0) {
        list->next = next + 1;
        names.at(next) = name;
        return next;
    }
    if (next == found) {
        list->next = next + 1;
        return next;
    }
    if (next < found)
        list->next = found;
    return found;
}
