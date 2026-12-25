/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb3c90.h"

/* derived name: the complete destructor: slot 3 run unless it has finished
 * (the call made direct by the vptr just stored), the base's reference at
 * +0x168 taken by compare-and-swap and dropped, then the members released,
 * last first, then the base's destructor 0x13b9d70 runs as a tail call.
 * FUN_00eb44b0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object00eb3c90::~Object00eb3c90()
{
    if (!finished2bc)
        FUN_00d5fb70();
    reference168.clear();
}

/* the constructor (_ZN14Object00eb3c90C1Ev): the base's (FUN_00d5f7d0, a
 * call), then the members in their order (0xeb3cb4 to 0xeb3d65); the
 * references emptied and their block let go, then a new heap named
 * "sndxmanager" set into the base's reference at +0x168 by
 * compare-and-swap (0xeb3ea2 to 0xeb3ef2) */
Object00eb3c90::Object00eb3c90()
    : unknown298(), entries2a8(0), unknown2b0(), unknown2b8(-1), finished2bc(false), unknown2e0(0),
      doppler2e8(1.0f), unknown2ec(1.0f), unknown2f0(1.0f), unknown2f4(0.0f), unknown2f8(99999.0f),
      unknown300(-1), unknown304{-1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f}
{
    references2c8.clear();
    reference168.set(new Object016b8c00("sndxmanager"));
}
