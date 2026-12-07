/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7ea8.h"

/* FUN_002b4bf0: the members made, the mode 3, the reference at +0x450
 * emptied, the fields set, the reference at +0x498 emptied, then the two
 * arrays of 8-byte elements emptied; in the base's store order */
Object016a7f18::Object016a7f18(const Name &name) : Object016a7ea8(name)
{
    mode280 = 3;
    held450.clear();
    unknown458 = 0.0f;
    unknown45c = 0.0f;
    unknown460 = 0.0f;
    unknown464 = 0.0f;
    unknown468 = 0.5f;
    unknown46c = 0.0f;
    unknown470 = 25.0f;
    unknown474 = 3.0f;
    unknown478 = 3.0f;
    unknown47c = 0.35f;
    for (unsigned i = 0; i < 0x10; ++i)
        unknown4c0[i] = 0.0f;
    unknown500 = 0.25f;
    unknown504 = 0.0f;
    unknown508 = 0.0f;
    unknown50c = 25.0f;
    unknown530 = 0;
    unknown534 = 0;
    unknown518 = 0;
    held498.clear();
    unknown510 = 0;
    unknown514 = 0;
    vector520 = Float4A(0.5f, 4.0f, 0.5f, 1.0f);
    block538.clear();
    block550.clear();
    unknown568 = 0x4000000;
    unknown56c = 4.0f;
}

/* derived name: the complete destructor: nothing of its own; the members
 * are released, last first, then the base's destructor runs as a tail call.
 * FUN_002b5480, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable (the class in
 * tlg_game_object016a7ea8.h). */
Object016a7f18::~Object016a7f18() {}
