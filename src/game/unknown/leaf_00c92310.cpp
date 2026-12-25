/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8a10.h"

Object016b8a10::Object016b8a10(const Name &name) : Object016ba268(name), flags78(0)
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    held40.set(defaults->textures.whiteTexture.get());
    held48.set(defaults->textures.normalTexture.get());
    definition.clear();
}

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base's destructor FUN_00d30550 runs
 * as a tail call. FUN_00c925b0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the
 * vtable. */
Object016b8a10::~Object016b8a10() {}

/* derived name: the definition, a reference to it held while it is read.
 * It has no address of its own: that it is a function of this file, taken in
 * line by the link, is inferred from its caller, which tests the answer once
 * more after the reference is dropped (`test r13, r13` at 0xd2d6c3), as the
 * callers of Controller00471a40::target() do (0xa8d6c2, 0xa8d792) */
Object016b8b70 *Object016b8a10::materialDefinition() const
{
    const Ref00503fb0<Object016b8b70> held(definition);
    return held.get();
}
