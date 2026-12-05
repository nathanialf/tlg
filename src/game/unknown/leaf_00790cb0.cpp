/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad610.h"

/* derived name: the constructor: its base Object00774560 is built from the
 * name passed on (FUN_00774370), the Name and the two links cleared, the
 * member at +0x1b0 built with two zeros (0x2148f0); then the body: the
 * base's float at +0x7c, the Name set to "jt_ProxySamplingA", interned as a
 * copy (`xor ecx, ecx`), each link reset (Object016ad930's,
 * leaf_0079adb0.cpp), then the vectors and the registered values (the int
 * and the float at +0x1a0 last, one 8-byte store) */
Object016ad610::Object016ad610(const Name &name) : Object00774560(name), unknown1b0(0, 0)
{
    unknown7c = 0.2f;
    bindBoneName = Name("jt_ProxySamplingA", false);
    link100.reset();
    link140.reset();
    unknown130.set(0.0f, 0.0f, 0.0f, 1.0f);
    revisePosDelatOsByPhysics = Float4(0.0f, 0.0f, 0.0f, 1.0f);
    unknown180.set(0.0f, 0.0f, 0.0f, 1.0f);
    forceEnableContactSolve = 0;
    localColliderTargetFilter = 0x400010;
    colliderFitBias = 0.85f;
}

/* derived name: the complete destructor: the body is empty; the members are
 * released, last first, then the base's destructor FUN_00774560 runs as a
 * tail call. FUN_00790e30, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016ad610::~Object016ad610() {}
