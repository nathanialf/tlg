/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb520.h"

/* derived names: the constructor (FUN_006743e0, called by the creator
 * FUN_006706e0): the two bases' constructors inlined, the members set and
 * the folder named */
Object016ac180::Object016ac180(const Name &name)
    : Object016cb520(name), unknown29c(0), name2a0(), name2a4(), name2a8(), name2ac(),
      range2b0(0.5f, 2.0f, 4.0f, 0.0f), unknown2c0(0), unknown2c8(0)
{
    folder = Name("camera", false);
}

/* derived name: the complete destructor: no body, the members released,
 * last first, then the bases' (`jmp 0x8227e0`). The destructor is the
 * class's key function, so this file emits the vtable. */
Object016ac180::~Object016ac180() {}
