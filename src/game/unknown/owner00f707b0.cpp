/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_owner00f707b0.h"

/* derived name: the object entered under `name`, or null: the count and the
 * block read once, the elements through at() (0xfc56e0: `movsxd rdi, esi;
 * shl rdi, 4; cmp [rcx+rdi+8], edx; je; inc esi; cmp esi, eax; jb`). Out of
 * line in the class's unit (no copy of it is left in the executable): the
 * bodies of slot 5 that look an object up (FUN_00fc5680 and its copies) call
 * it with the component at the unit stage and the link inlines it, its
 * loads then addressed from the component (`mov rcx, [r12+0xd8]`) and the
 * array's address formed again for the push (`lea rbx, [r12+0xd8]` at
 * 0xfc576a). */
Object00c1b7f0 *Owner00f707b0::object(unsigned name) const
{
    for (unsigned i = 0; i < registry.size(); ++i)
        if (registry.at(i).name.index == name)
            return registry.at(i).object;
    return 0;
}

/* derived name: a rate made and started. Out of line in the class's unit, as object() above (no copy
 * of it is left in the executable): each of the 52 bodies that make a rate clears the whole 0x1c
 * bytes of the values (0x103604e, 0x10ea0b0) though `rate` is stored again behind them, a store the
 * unit stage takes off the clear where it sees both beside the operator new. */
Rate00f707b0::Rate00f707b0(const Name &name) : values(), name(name), unknown20(0)
{
    start();
}
