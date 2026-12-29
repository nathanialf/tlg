/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016acb20.h"

/* derived name: the constructor: its base Object00774560 is built from the
 * name passed on (FUN_00774370), the Name at +0xfc starts empty, the member
 * at +0x100 is built with two zeros (0x2148f0), the references from +0x3c0
 * empty, the Name set to "jt_AttachA", interned as a copy (`xor ecx, ecx`),
 * then the registered floats and the two vectors from +0x420 */
Object016acb20::Object016acb20(const Name &name) : Object00774560(name), unknown100(0, 0)
{
    namefc = Name("jt_AttachA", false);
    averageWeight = 0.95f;
    validDistance = 1.5f;
    unknown430 = Float4A(0.0f, 1.0f, 0.0f, 0.0f);
    unknown440 = Float4(0.0f, 0.0f, 0.0f, 1.0f);
}

/* derived name: slot 14: when slot 22 says so, the member at +0x100 is run
 * while its int is set, the body put back home (Object00774560::goHome) and
 * the body's int at +0x1b0c copied to +0x3c; the pose is not read */
void Object016acb20::slot14(Pose0077bac0 *)
{
    if (slot22()) {
        if (unknown100.unknown8)
            unknown100.FUN_00216780();
        goHome();
        unknown24.unknown18 = unknown68->onLand;
    }
}

/* derived name: the complete destructor: the body is empty; the members are
 * released, last first, then the base's destructor FUN_00774560 runs as a
 * tail call. The destructor is the class's key function, so this file emits
 * the vtable. */
Object016acb20::~Object016acb20() {}

/* derived name: slot 9: when slot 22 says so, the member at +0x100 reset
 * (FUN_00214e10); then, when the second reference holds a state, the
 * state's int at +0x60 given bit 0, the int at +0x3d0 cleared and both
 * references emptied */
void Object016acb20::slot9(const Start00774760 *)
{
    if (slot22()) {
        FUN_00214e10(&unknown100);
        if (RigidBodyExt *state = unknown3c8.get()) {
            state->setTargetFilter(state->getTargetFilter() | 1);
            unknown3d0 = 0;
            unknown3c0.clear();
            unknown3c8.clear();
        }
    }
}
