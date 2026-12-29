/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad2f0.h"
#include "tlg_game_rotation.h"

/* derived name: the constructor (tlg_game_object016ad2f0.h): its base
 * Object00774560 is built from the name passed on (FUN_00774370), the Name,
 * the pointers and the references start empty (a 20-byte clear at +0xfc, 16
 * bytes at +0x130); then the body: the base's float at +0x7c set to 0.2, the
 * Name set to "jt_ProxySamplingA" (the string at 0x1595794, its length 17
 * passed, not added), and each reference emptied by compare-and-swap with
 * the fields after it set, the one at +0x108 first. */
Object016ad2f0::Object016ad2f0(const Name &name) : Object00774560(name)
{
    unknown7c = 0.2f;
    namefc = Name("jt_ProxySamplingA", false);
    held100.clear();
    unknown120 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    held130.clear();
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_00774560 runs as a tail call. FUN_0077ada0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ad2f0::~Object016ad2f0() {}

/* derived names: slot 7: the body put where the point of the path it is held
 * to stands. The point is the one on the held object with its value; the
 * place is it moved along its side by the held distance. The rotation is the
 * path's facing there, then the turn left over, then the one at +0xb0, which
 * the pose turns first; the body takes it with the pose's own taken out, and
 * the offset that puts the named joint on the place, scaled by the fraction
 * at +0x84. The hit at +0x70 is made of the point. */
void Object016ad2f0::slot7(Start00774760 *pose)
{
    const CustomProxyExt *body = unknown68;
    const int index = indexOfPoint(body->edges4630.path, held100.unknown0, held100.held.get());
    if (index == -1)
        return;
    const Float4A &by = pose->rotation60;
    const PathPoint00b0bbf0 &point = body->edges4630.path.at(index);
    const float distance = held100.unknown10;
    const Vector0077bac0 aside(distance * point.side.x, distance * point.side.y,
                               distance * point.side.z);
    const Float4A place(point.position.x + aside.x, point.position.y + aside.y,
                        point.position.z + aside.z, point.position.w);
    const s16 joint = pose->skeleton.jointIndex(namefc);
    Float4A direction;
    FUN_007a5d90(&direction.x, &body->edges4630.path.at(0), index, 1, 0, body->edges4630.edgeReach,
                 distance);
    Float4A facing;
    FUN_00755ac0(&facing, point, direction);
    const Entry00c14000 *transforms = pose->transforms;
    const Float4Data &at = transforms[joint].transform.position;
    const Float4A jointPoint(at.x, at.y, at.z, at.w);
    rotateBy(unknownb0, by);
    const Float4A left = FUN_0136b280();
    const Float4A rotation = product(product(facing, left), unknownb0);
    const Float4A &own = pose->rotationd0.xyzw;
    const Float4A result = product(Float4A(-own.x, -own.y, -own.z, own.w), rotation);
    const Float4A turned = turnedPoint(jointPoint, rotation);
    const Vector0077bac0 offset =
        Vector0077bac0(place) - Vector0077bac0(turned) - Vector0077bac0(pose->pointe0);
    const float fraction = unknown84;
    unknown68->rotDelta.xyzw = result;
    unknown68->posDelta =
        Float4A(offset.x * fraction, offset.y * fraction, offset.z * fraction, place.w);
    unknown70->hit.reset();
    unknown70->hit.found = 1;
    unknown70->hit.point = place;
    unknown70->hit.unknown40 = unknown68->unknown4f60;
    unknown70->hit.object = point.support.object.get();
    unknown70->hit.setKind();
}

/* derived name: slot 14: the body at +0x68 turned by the pose's rotation (the
 * body read once for the product and its store) and moved by the pose's
 * position (the body read again); Object016ad3b8's FUN_0077c5a0 is the same */
void Object016ad2f0::slot14(Pose0077bac0 *pose)
{
    follow(pose);
}
