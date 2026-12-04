/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01397620.h"

/* derived names: slot 5 of the vtable at 0x16b5ce8 and, through the thunk
 * 0xb41770 (this - 0x30), slot 1 of the base at +0x30: bits 4 and 5 of the
 * int at +0x20 cleared, then slot 5 of the held objects at +0x58, +0x60
 * and +0x80 (each where it is set) and of each object of the array at
 * +0x68 (its count read once), each held by a copy of its reference during
 * its call. */
void Object016b5ce8::FUN_0137ba50()
{
    flags &= ~0x30;
    if (unknown58.get())
        unknown58.get()->FUN_0137ba50();
    if (unknown60.get())
        unknown60.get()->FUN_0137ba50();
    if (unknown80.get())
        unknown80.get()->FUN_0137ba50();
    unsigned count = unknown68.size();
    for (unsigned i = 0; i < count; ++i) {
        Ref00503fb0<Object016b9108> child(unknown68.at(i));
        if (child.get())
            static_cast<Class137ba70 *>(child.get())->FUN_0137ba50();
    }
}
