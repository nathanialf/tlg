/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_direction.h"
#include "tlg_game_directionto.h"
#include "tlg_game_front0042da30.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_nodeplace.h"
#include "tlg_game_object016acb20.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_rotation.h"
#include "tlg_game_up0078e160.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* NONMATCHING: 2,718 of 2,731 bytes, 513 of 516 instructions, each equal and in the base's order. Three of the
 * base's are not made here: the body is read again behind the turned offset's store (0x766bdb), with the jump over
 * the next block that follows it (0x766bdf), and the stack guard's address is read again at 0x766962. */
/* FUN_007661e0, slot 7 of Object016acb20: the body at +0x68 starts from no turn and no offset; it
 * is turned half of the way from where the pose looks toward the side of the line between the
 * points at +0x3e0 and +0x3f0 of the node at +0x3c0, laid flat, where the node's direction at
 * +0x410 is not steep, on the side the pose already looks to; then moved along the ground half of
 * the way that brings the joint the Name at +0xfc names to the point of the collection's node,
 * whose frame the collection takes. Then the body's result at +0x2170, when there is one, is the
 * hit of the object at +0x70, and where the body's flag 0x20 is set the hit's up, smoothed at
 * +0x430, turns the body's offset. */
void Object016acb20::slot7(Start00774760 *pose)
{
    if (slot22()) {
        const Object016b85e0 *node = unknown100.node38.get();
        const Float4A rotation = rotationOf(node);
        const Float4A target(node->unknown120.unaligned());
        unknown68->rotDelta.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown68->posDelta = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        const Float4A &own = pose->rotationd0.xyzw;
        { /* the body's turn: its slots are used again behind it (0x7667f2, 0x76685d) */
            Quaternion held;
            held.xyzw = rotationOf(unknown3c0.get());
            const Vector0077bac0 start(turnedPoint(unknown3e0, held.xyzw));
            const Vector0077bac0 end(turnedPoint(unknown3f0, held.xyzw));
            const Float4A steep = turnedPoint(unknown410, held.xyzw);
            const float rise = steep.y; /* derived name */
            Float4A front = rotationFront(own);
            if (fabsf(rise) < 0.8f) {
                const Float4A along = directionTo(Float4A(start.x, 0.0f, start.z, 1.0f),
                                                  Float4A(end.x, 0.0f, end.z, 1.0f));
                Float4A side(along.z, 0.0f, -along.x, 0.0f);
                if (side.x * front.x + side.y * front.y + side.z * front.z < 0.0f)
                    side = select(Float4A(-side.x, -side.y, -side.z, -side.w), VECTOR_ZERO.floats(),
                                  VECTOR_MASK_W);
                front = side;
            }
            const Float4A ahead = turnedPoint(front, Float4A(-own.x, -own.y, -own.z, own.w));
            const Float4A turn(
                Object0020d4b0(Float4A(0.0f, 0.0f, 1.0f, 0.0f), ahead).rotation.xyzw);
            unknown68->rotDelta.xyzw = slerp(Float4A(0.0f, 0.0f, 0.0f, 1.0f), turn, 0.5f);
        }
        { /* the body's step: its slots are used again behind it (0x766acd, 0x766ad6) */
            const Entry00c14000 *transforms = pose->transforms;
            const u32 joint = pose->skeleton.jointIndex(namefc);
            const Float4A whole = product(own, unknown68->rotDelta.xyzw);
            const Float4A body = pose->pointe0 + Vector0077bac0(unknown68->posDelta);
            const Float4A stands(
                transforms[joint].transform.position.unaligned()); /* derived name */
            const Float4A offset = turnedPoint(stands, whole);
            const Float4A place = body + Vector0077bac0(offset);
            Vector0077bac0 step = Vector0077bac0(target) - Vector0077bac0(place);
            step.y = 0.0f;
            unknown68->move(0.5f * step);
            const Float4A point = offset + Vector0077bac0(pose->pointe0);
            unknown440 = point.unaligned();
        }
        if (unknown68->sensors.recordC0.hit90.found) {
            unknown70->hit = unknown68->sensors.recordC0.hit90;
            if (unknown68->unknownae0 & 0x20) {
                const Float4A up = unknown70->hit.unknown40;
                const float weight = averageWeight;
                const Float4A average = unknown430;
                unknown430 = lerpPoint(up, average, weight);
                makeUnitOrZero(unknown430);
                const Float4A upright(Object0020d4b0(rotationUp(own), unknown430).rotation.xyzw);
                const Float4A turned = turnedPoint(unknown68->posDelta, upright);
                unknown68->posDelta = turned; /* the body read again behind the turn (0x766bca) */
            }
        }
        if (unknown100.unknown8)
            unknown100.FUN_00215b90(rotation, target);
        if (unknown68->sensors.recordC0.hit90.found)
            unknown70->hit = unknown68->sensors.recordC0.hit90;
    }
}
