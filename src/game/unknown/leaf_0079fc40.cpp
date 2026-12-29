/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_front0042da30.h"
#include "tlg_game_nodeplace.h"
#include "tlg_game_object016adb88.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotation.h"

/* derived name: the constructor (tlg_game_object016adb88.h): its base
 * Object00774560 is built from the name passed on (FUN_00774370), the Name
 * and the two references start empty (one 20-byte clear at +0xfc); then the
 * body: the base's float at +0x7c set to 0.2, and the Name set to
 * "jt_ProxySamplingA" (the string at 0x1595794, its length 17 passed, not
 * added: `mov edx, 0x11; xor ecx, ecx`). */
Object016adb88::Object016adb88(const Name &name) : Object00774560(name)
{
    unknown7c = 0.2f;
    namefc = Name("jt_ProxySamplingA", false);
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_00774560 runs as a tail call. FUN_0079fdb0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016adb88::~Object016adb88() {}

/* FUN_0079fdd0: slot 6 of the vtable at 0x16adb88: after the body's reset,
 * flags and the object at +0x70 set, slot 22 asked: the node and the object
 * the body holds at +0x5758 and +0x5760 are held here too; the rotation at
 * +0xb0 is the half turn about Y, and the one at +0xc0 is the argument's
 * rotation relative to the node's, taken relative to that half turn. The
 * base's body (FUN_00774760) reads func_00775420.cpp's VECTOR_W (0x5817a20):
 * it reaches this one at the link, as FUN_0077bec0's */
void Object016adb88::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown4 = 1;
    unknown24.unknown8 = 1;
    unknown24.unknownc = 1;
    unknown24.requested = 1;
    unknown24.unknown24 = 1;
    unknown70->unknownc8 = 0;
    if (!slot22())
        return;
    held100 = unknown68->held5758;
    held108 = unknown68->held5760;
    const int value = unknown68->unknownb08; /* derived name */
    unknown68->bodyc00.get()->setTargetFilter(value);
    unknown68->bodyc00.get()->setNonContactGroup(unknown68->unknownb0c);
    const Float4A &own = start->rotationd0.xyzw;
    const Float4A nodeRotation = rotationOf(held100.get());
    unknownb0 = rotationY(180.0f).xyzw;
    Quaternion result, relative;
    const Quaternion inverse(-nodeRotation.x, -nodeRotation.y, -nodeRotation.z, nodeRotation.w);
    FUN_013439c0(&relative.xyzw, &inverse.xyzw, &own);
    const Float4A &before = unknownb0;
    const Quaternion beforeBack(-before.x, -before.y, -before.z, before.w);
    FUN_013439c0(&result.xyzw, &relative.xyzw, &beforeBack.xyzw);
    unknownc0 = result.xyzw;
}

/* derived name: the body put on the node held: its rotation the node's, then
 * the turn left over, then the one at +0xb0, with the pose's own taken out;
 * its position the way from the named joint's place on the ground plane,
 * turned by the pose, to the node's, scaled by the fraction at +0x84. The
 * answer is the point where the body now is, the pose's moved by that way
 * (the body read again, 0x7a04e0). Its values are gone where the hit is
 * made: the guard's address is loaded again right after the turn (0x7a046c)
 * and setKind's arms leave straight for the return (0x7a06c6), which a block
 * that ends their lifetimes there would stand between; and the point's w is
 * read into the body's register after the last sum (0x7a051b), as it is when
 * the hit's address is read behind those ends and not beside the body's. */
inline Float4A Object016adb88::putOnNode(Start00774760 *pose)
{
    const Float4A &own = pose->rotationd0.xyzw;
    const Object016b85e0 *node = held100.get();
    const Float4A nodeRotation = rotationOf(node);
    const Vector4Loop place = positionOf(node);
    const Float4A left = FUN_0136b280();
    const Float4A rotation = product(product(nodeRotation, left), unknownb0);
    const Float4A result = product(Float4A(-own.x, -own.y, -own.z, own.w), rotation);
    const float fraction = unknown84;
    unknown68->rotDelta.xyzw = result;
    const s16 joint = pose->skeleton.jointIndex(namefc);
    const Entry00c14000 *transforms = pose->transforms;
    const Float4A &at = transforms[joint].transform.position;
    const Float4A jointPoint(at.x, 0.0f, at.z, 1.0f);
    const Float4A turned = turnedPoint(jointPoint, own);
    const Vector0077bac0 jointPlace = Vector0077bac0(pose->pointe0) + Vector0077bac0(turned);
    const Vector0077bac0 offset(place[0] - jointPlace.x, place[1] - jointPlace.y,
                                place[2] - jointPlace.z);
    unknown68->posDelta =
        Float4A(offset.x * fraction, offset.y * fraction, offset.z * fraction, place[3]);
    return pose->pointe0 + Vector0077bac0(unknown68->posDelta);
}

/* derived names: slot 7: when slot 22 allows it, the body put on the node
 * held, and the hit at +0x70 made of the object held: the point where the
 * body is, facing the node's front. */
void Object016adb88::slot7(Start00774760 *pose)
{
    if (!slot22())
        return;
    const Float4A point = putOnNode(pose);
    unknown70->hit.reset();
    unknown70->hit.found = 1;
    unknown70->hit.point = point;
    unknown70->hit.unknown40 = rotationFront(held100.get()->unknown140.xyzw);
    unknown70->hit.object = held108.get();
    unknown70->hit.setKind();
}

/* derived name: slot 14: when slot 22 allows it, the body put back home,
 * then turned and moved by the pose unless it is held
 * (Object00774560::followFromHome) */
void Object016adb88::slot14(Pose0077bac0 *pose)
{
    if (slot22())
        followFromHome(pose);
}
