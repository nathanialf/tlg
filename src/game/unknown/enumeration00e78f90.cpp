/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_property00e78f90.h"

/* derived name: the index of the flag a value names, or -1 (inlined at
 * every call by the link: FUN_00726360, `cmp edi, [rdx+rcx*4+0x14]`) */
int Enumeration00e78f90::indexOf(const int &value) const
{
    for (unsigned i = 0; i < count; ++i)
        if (value == values[i].index)
            return i;
    return -1;
}
