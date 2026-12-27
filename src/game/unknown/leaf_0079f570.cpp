/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016adac0.h"
#include "tlg_game_object016ce0b0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_record0136a480.h"
#include "tlg_game_transform0136b1f0.h"

/* derived name: slot 19 (the word at 0x16adb68 of the vtable at 0x16adac0), Object016acb20's
 * (leaf_00767650.cpp) for a character on a body it holds: when slot 22 says so, the step (the
 * pose's point at +0x90, moved by the body's at +0x13d0 while its int at +0x1330 is set, times the
 * body's scale: 0x79f5ab to 0x79f646) is asked of the body held at +0x3c8. The height it is asked
 * at is the center of mass of the body the held one's extra attributes name, or of the held one
 * itself without it (0x79f64e to 0x79f84f), through the matrix of its node (0x79f8fa to 0x79f931);
 * the step is asked level, its y left out (0x79f955), and added up whole in the character at
 * +0x2390.
 * NONMATCHING: 237 instructions for 237, 1153 bytes for 1154, 229 of them in the base's order (round
 * 2828F, in a mini; six of the other eight are the thread variable's address, which the linker
 * rewrites). Left: the body's zero ahead of the first reference's count (0x79f674), and three
 * registers turned round from 0x79f66b on (the count's rbx, the body's r15, the held one's r14). */
void Object016adac0::slot19(Pose0077bac0 *pose)
{
    if (!slot22())
        return;
    Vector0077bac0 moved(0.0f, 0.0f, 0.0f);
    if (unknown68->unknown1330)
        moved = Vector0077bac0(unknown68->unknown13d0.unaligned());
    /* its address is made here, ahead of the pose's point's read, and kept to the product's call
     * (0x79f5e2, 0x79f618, 0x79f86a) */
    const Float4A &standing = pose->rotationd0.xyzw;
    const Float4A reached = pose->point90 + moved; /* derived name */
    const Float4A step = unknown68->unknownd0 * reached;
    unknown24.requested = 0;
    Object016ce0b0 *attribute = FUN_0075e950(unknown3c8->node, unknown68->name269c);
    /* each reference is a copy let go at the expression's end, the last made first (0x79f763, then
     * 0x79f7ff) */
    const RigidBodyExt *body = attribute && attribute->rigidBody().get()
                                   ? attribute->rigidBody().get()
                                   : AtomicRef0045c470<RigidBodyExt>(unknown3c8).get();
    /* read ahead of the product's call (0x79f84f to 0x79f861) */
    const Vector0136b1d0 center(body->centerOfMass.x, body->centerOfMass.y, body->centerOfMass.z);
    Float4A rotation(0.0f, 0.0f, 0.0f, 1.0f);
    /* the rotation and the point in one 32-byte store of constants (0x79f8a7), the offset in a
     * 16-byte one of its own (0x79f8ac): a copy of the points' origin */
    Record0136a480 request = {0,
                              Float4A(0.0f, 0.0f, 0.0f, 1.0f),
                              Float4A(0.0f, 0.0f, 0.0f, 1.0f),
                              Float4A(FLOAT4_POINT_ORIGIN),
                              0,
                              0};
    request.unknown0 = unknown3c8.get();
    Float4A turned;
    FUN_013439c0(&turned, &rotation, &standing);
    request.unknown10 = turned;
    /* 0x79f8fe to 0x79f931, ahead of the place's read (0x79f935): main's helper, in line by the
     * link */
    Vector0136b1d0 carried;
    transformVector(&carried, body->node->localMatrix, center);
    request.unknown20 = unknown100.frame10.position;
    request.unknown20.y = carried.y;
    request.unknown30 = Float4A(step.x, 0.0f, step.z, 1.0f);
    request.unknown40 = 0;
    request.unknown44 = 2;
    unknown70->arrayb0.add(request);
    unknown24.requested = 1;
    unknown68->unknown2390 = unknown68->unknown2390 + Vector0077bac0(step);
}
