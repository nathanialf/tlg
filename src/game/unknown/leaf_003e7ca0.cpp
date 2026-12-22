/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9238.h"

/* the pool closed when there is one, the reference emptied either way (the
 * null test jumps to the exchange, 0x3e7cc5). The destructor is the class's
 * key function: this file emits the vtable and the deleting destructor
 * FUN_003e7ec0. */
Object016a9238::~Object016a9238()
{
    if (Pool016a9238 *held = pool.get())
        held->close();
    pool.clear();
}

/* derived name: the constructor (FUN_003e7b30, called by the creator
 * FUN_003e79d0): the bases and the array, then the fields set in the body
 * (stored after the reference's null, 0x3e7b9d), the reference emptied by
 * exchange (its first attempt against the null just stored, 0x3e7bda) and
 * the last two words cleared after it */
Object016a9238::Object016a9238(const Name &name) : Object01343880(name)
{
    valid = 0;
    unknown54 = 1;
    position = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    rotation = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    navmeshType = 0;
    for (int i = 0; i < 7; ++i)
        unknown84[i] = 0;
    radii = 0.0f;
    launcher = 0;
    attribute = 0;
    pool.clear();
    drawChara = 0;
    unknownbc = 0;
}
