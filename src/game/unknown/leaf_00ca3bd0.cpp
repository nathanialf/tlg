/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016cc398.h"
#include "tlg_game_table00ca41c0.h"

/* "ModifierGroup"'s constructor (0xca3bd0): the links, the vptr, the list
 * of its modifiers, the lock and the int cleared, then the group put in the list
 * of the groups with a reference to itself */
// NONMATCHING: 663 bytes as the base, 40 of 158 instructions in place in a mini with leaf_00ca41c0.cpp (round
// 2194F): the wait's timeout address (`lea rbx, [rbp - 0x40]`) is formed in the raises' join block, copied
// into both of its ways, in the base (0xca3c90, 0xca3ca4), behind them here, and the second raise goes
// through [r14 + 8] here, the kept address in the base (0xca3ccc). The address is lock()'s local, made at the
// entry of the function that holds lock()'s body at the unit: the lead is that ObjectList00ce2900::add by
// reference holds the lock and the insertion itself and does not call add(T *)
Object016cc398::Object016cc398(const Name &name) : Object016b9108(name), unknown74(0)
{
    D_5938c40->objects->addGroup(AtomicRef0045c470<Object016cc398>(this));
}
