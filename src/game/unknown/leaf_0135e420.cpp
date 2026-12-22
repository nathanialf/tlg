/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb1a0.h"

/* derived name: slot 14 of the vtable at 0x16cb1a0: whether the name at +0x28
 * is in the list: the index of the first match, or -1, compared with -1 */
int Object016cb1a0::slot14(const Array05943280<Name> *ids) const
{
    int index = -1;
    for (u32 i = 0; i < ids->size(); i++) {
        if (ids->begin()[i] == name28) {
            index = i;
            break;
        }
    }
    return index != -1;
}
