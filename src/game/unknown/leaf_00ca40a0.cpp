/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b8db8.h"
#include "tlg_game_table00ca41c0.h"

/* "ModifierTarget"'s constructor (0xca3e70): the links, the vptr and the
 * record cleared, then the target put in the list of the targets with a
 * reference to itself */
Object016b8db8::Object016b8db8(const Name &name) : Object016b9108(name), unknown38(0)
{
    D_5938c40->objects->targets.add(AtomicRef0045c470<Object016b8db8>(this));
}

/* derived name: the complete destructor: the body is empty and the base's
 * destructor is inlined (its vptr store, then the two names). FUN_00ca4120,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so this file emits the vtable. */
Object016b8db8::~Object016b8db8() {}
