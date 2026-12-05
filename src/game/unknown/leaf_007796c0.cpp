/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad228.h"

/* derived name: the constructor: its base Object00774560 is built from the
 * name passed on (FUN_00774370), the Name at +0xfc and the reference at
 * +0x110 start empty, the member at +0x120 is built with two zeros
 * (0x2148f0), the base's float at +0x7c is set to 0.2 and the Name to
 * "jt_ProxySamplingA", interned as a copy (`xor ecx, ecx`), as
 * Object016ad6d8's (leaf_00794380.cpp); then the four floats at +0x100 */
Object016ad228::Object016ad228(const Name &name) : Object00774560(name), unknown120(0, 0)
{
    unknown7c = 0.2f;
    namefc = Name("jt_ProxySamplingA", false);
    unknown100.set(0.0f, 0.0f, 0.0f, 1.0f);
}

/* derived name: the complete destructor: the body is empty; the members are
 * released, last first, then the base's destructor FUN_00774560 runs as a
 * tail call. FUN_007797c0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016ad228::~Object016ad228() {}
