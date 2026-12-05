/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad868.h"

/* derived name: the constructor: its base Object00774560 is built from the
 * name passed on (FUN_00774370), the Name at +0xfc starts empty, the base's
 * float at +0x7c is set to 0.2 and the Name to "jt_Root", interned as a copy
 * (`xor ecx, ecx`), as Object016ad6d8's (leaf_00794380.cpp); then the
 * registered values from +0x130 */
Object016ad868::Object016ad868(const Name &name) : Object00774560(name)
{
    unknown7c = 0.2f;
    namefc = Name("jt_Root", false);
    acceptTrunkUpAngle = 60.0f;
    unknown134 = 0.95f;
    unknown140.set(0.0f, 1.0f, 0.0f, 0.0f);
    flags150 = 15;
}

/* derived name: the complete destructor (the class in tlg_game_object016ad868.h) */
Object016ad868::~Object016ad868() {}
