/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"
#include "tlg_game_object0096a0a0.h"

/* derived names: slot 6 of the vtable at 0x16b1468 and, through the thunk
 * 0x96a280 (this - 0x28), the one slot of the base at +0x28: the int at
 * +0x20 joined (or) with each child's answer for the mask (the counted
 * references at +0x58, their count read once); each child is held by a
 * reference of its own during its call. */
int Object016b1468::FUN_00004340(int mask) const
{
    unsigned count = unknown58.size();
    int result = flags;
    for (unsigned i = 0; i < count; ++i) {
        Ref00503fb0<Object016b9108> child(unknown58.at(i));
        if (child.get())
            result |= static_cast<Class137ba70 *>(child.get())->FUN_00004340(mask);
    }
    return result;
}

/* derived names: slot 5 of the vtable at 0x16b1468 and, through the thunk
 * 0x96a380 (this - 0x30), slot 1 of the base at +0x30: bits 4 and 5 of the
 * int at +0x20 cleared, then slot 5 of each child, each held by a reference
 * of its own during its call. */
void Object016b1468::FUN_0137ba50()
{
    flags &= ~0x30;
    unsigned count = unknown58.size();
    for (unsigned i = 0; i < count; ++i) {
        Ref00503fb0<Object016b9108> child(unknown58.at(i));
        if (child.get())
            static_cast<Class137ba70 *>(child.get())->FUN_0137ba50();
    }
}

/* derived name: slot 9 of the vtable at 0x16b1468 (FUN_0096a0a0): a new
 * object over this one, holding a reference to it and a copy of its
 * references */
Object0096a0a0 *Object016b1468::slot9()
{
    return new Object0096a0a0(this);
}
