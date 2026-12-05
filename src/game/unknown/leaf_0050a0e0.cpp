/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aad98.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the object the constructor makes for +0x128
 * (`mov rsi, [0x57cfa78]` before FUN_00cbc5a0) */
extern Type00503fb0 *D_57cfa78;

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base's destructor FUN_0042ca10 runs as
 * a tail call. FUN_0050a200, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
Object016aad98::~Object016aad98() {}

/* derived name: the constructor (FUN_00509f80, called by the creator
 * FUN_00509e20): the base's constructor, the fields from the list, the
 * kind of character set (8, as FUN_002359b0 tests it), then the tail
 * light's object made by its type under the empty name and held by
 * exchange */
Object016aad98::Object016aad98(const Name &name)
    : Object016a9990(name), pulseMode(1), isPulseAimComplete(0), unknown120(0),
      shotWaitElapesedTime(0.0f), param_shotReserveLightTime(1.8f), enableDebugDisp(0)
{
    charaType = 8;
    target128.set(static_cast<Target002359b0 *>(D_5945a38->object(Name(), D_57cfa78)));
}
