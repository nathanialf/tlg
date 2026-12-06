/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1308.h"

/* derived names: slot 5 of the vtable at 0x16b1308: the call passed on to
 * each object it holds, the array's each held by a copy of its reference
 * while it is called, the object at +0x90 last. */
void Object016b1308::FUN_0137ba50()
{
    if (childa0.get())
        childa0.get()->FUN_0137ba50();
    if (child98.get())
        child98.get()->FUN_0137ba50();
    if (child78.get())
        child78.get()->FUN_0137ba50();
    if (child40.get())
        child40.get()->FUN_0137ba50();
    if (child80.get())
        child80.get()->FUN_0137ba50();
    if (child88.get())
        child88.get()->FUN_0137ba50();
    const unsigned count = children48.size();
    for (unsigned i = 0; i < count; ++i) {
        Ref00503fb0<Class137ba70> child(children48.at(i));
        if (child.get())
            child.get()->FUN_0137ba50();
    }
    if (child90.get())
        child90.get()->FUN_0137ba50();
}
