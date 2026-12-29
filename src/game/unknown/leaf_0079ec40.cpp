/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016adac0.h"

/* derived name: the constructor: its base Object00774560 is built from the
 * name passed on (FUN_00774370), the Name at +0xfc starts empty, the member
 * at +0x100 is built with two zeros (0x2148f0), the references from +0x3c0
 * empty, the base's float at +0x7c is set to 0.2 and the Name to
 * "jt_AttachA", interned as a copy (`xor ecx, ecx`), as Object016ad6d8's
 * (leaf_00794380.cpp) */
Object016adac0::Object016adac0(const Name &name) : Object00774560(name), unknown100(0, 0)
{
    unknown7c = 0.2f;
    namefc = Name("jt_AttachA", false);
}

/* derived name: the complete destructor: the body is empty; the members are
 * released, last first, then the base's destructor FUN_00774560 runs as a
 * tail call. The destructor is the class's key function, so this file emits
 * the vtable. */
Object016adac0::~Object016adac0() {}

/* derived name: slot 9, as Object016acb20's (FUN_00766c90) with its int at
 * +0x3d8 */
void Object016adac0::slot9(const Start00774760 *)
{
    if (slot22()) {
        FUN_00214e10(&unknown100);
        if (RigidBodyExt *body = unknown3c8.get()) {
            body->setTargetFilter(body->getTargetFilter() | 1);
            unknown3d8 = 0;
            unknown3c0.clear();
            unknown3c8.clear();
        }
    }
}
