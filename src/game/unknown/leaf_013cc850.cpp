/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_functionslot00ea8520.h"

/* The slots of the vtable at 0x16d3520: 0 is hkSlot's destructor (0x47cb0),
 * 1 this class's deleting one, FUN_013cc8a0 (hkSlot's in line, then 0x20
 * bytes given back to the thread's heap), 2 and 3 the two below. */
int FunctionSlot00ea8520::FUN_00047d60(const void *otherFunction, int size) const
{
    return size == sizeof(Function) && *static_cast<const Function *>(otherFunction) == function;
}

void FunctionSlot00ea8520::call(Object00eadb10 *self, const Argument00eadb10 *argument)
{
    function(self, argument);
}
