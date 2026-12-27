/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7020.h"

/* derived name: the bit of the flag a value names, 0 for none (inlined at
 * every call by the link: FUN_00726360, `cmp edi, [rdx+rcx*4+0x14]`, the bit
 * made where the name is found, 0x72648f and 0x7265ff, no index tested) */
u32 Object016c7020::bit(const int &value) const
{
    for (unsigned i = 0; i < count; ++i)
        if (value == names[i].index)
            return 1u << i;
    return 0;
}
