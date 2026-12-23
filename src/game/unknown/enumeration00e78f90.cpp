/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7020.h"

/* derived name: the index of the flag a value names, or -1 (inlined at
 * every call by the link: FUN_00726360, `cmp edi, [rdx+rcx*4+0x14]`) */
int Object016c7020::indexOf(const int &value) const
{
    for (unsigned i = 0; i < count; ++i)
        if (value == names[i].index)
            return i;
    return -1;
}
