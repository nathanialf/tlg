/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad228.h"
#include "tlg_game_point007560c0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* FUN_0077a2d0, slot 14 of Object016ad228: the turn and the way the collection made in this step,
 * the way's length over the step's time kept at +0x3e0; where the body's int at +0x1330 is set the
 * body's own turn and way are taken instead. The frame, the pose's own without a collection, is
 * turned and moved by them and handed to the collection; then the body is turned to look as it does
 * and moved so that the joint's point at +0x100 stands at it, as slot 7 does. */
void Object016ad228::slot14(Pose0077bac0 *pose)
{
    if (slot22()) {
        Quaternion by;                        /* derived name */
        Vector0077bac0 way(0.0f, 0.0f, 0.0f); /* derived name */
        if (unknown120.unknown8) {
            unknown120.FUN_00216780();
            by = normalized(Quaternion(Float4A(unknown120.unknown280.unaligned())));
            const Float4A &moved = unknown120.unknown290;    /* derived name */
            way = Vector0077bac0(moved.x, moved.y, moved.z); /* 0x77a3c5 to 0x77a3d7 */
        } else {
            by = Quaternion(0.0f, 0.0f, 0.0f, 1.0f); /* 0x77a38d to 0x77a3b2 */
        }
        /* the collection read again (0x77a3e0) */
        const Vector0077bac0 velocity =
            unknown120.unknown8 ? Vector0077bac0(way.x / pose->unknown4, way.y / pose->unknown4,
                                                 way.z / pose->unknown4)
                                : Vector0077bac0(0.0f, 0.0f, 0.0f);
        trackingPointVelocityNorm =
            sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z);
        Float4A turn(0.0f, 0.0f, 0.0f, 1.0f);
        if (unknown68->record1330.state) {
            rotateBy(turn, unknown68->record1330.unknownc0);
            const Float4A &moved = unknown68->record1330.unknowna0; /* derived name */
            way = Vector0077bac0(moved.x, moved.y, moved.z);        /* 0x77a4b9 to 0x77a4c9 */
        } else {
            rotateBy(turn, by.xyzw);
        }
        const Float4A &own = pose->rotationd0.xyzw;
        /* its address made at 0x77a51d, the frame's at 0x77a525 */
        const Float4A &ownPoint = pose->pointe0;
        const Float4A rotation(
            (unknown120.unknown8 ? unknown120.frame10.rotation : own).unaligned());
        /* derived name */
        const Float4A stands(unknown120.unknown8 ? unknown120.frame10.position : ownPoint);
        const Quaternion looks = normalized(Quaternion(product(rotation, turn)));
        /* derived name: kept for the place below (0x77a650 to 0x77a660) */
        const Vector0077bac0 moved = Vector0077bac0(stands) + way;
        unknown120.FUN_00215b90(looks.xyzw, Float4A(moved.x, moved.y, moved.z, stands.w));
        { /* the body's turn: its slots are used again behind it (0x77a739, 0x77a762) */
            const Float4A blend =
                FUN_0136b280(); /* derived name; its slot is ahead of the look's (0x77a673) */
            const Float4A look = product(product(looks.xyzw, blend), unknownb0); /* derived name */
            const Float4A turnBack =
                product(Float4A(-own.x, -own.y, -own.z, own.w), look); /* derived name */
            unknown68->rotDelta.xyzw = turnBack; /* the body read behind the product (0x77a726) */
        }
        const Float4A whole = product(own, unknown68->rotDelta.xyzw);
        const Float4A turned = turnedPoint(unknown100, whole);
        Float4 place; /* derived name: what is left of the offset (0x77a771 to 0x77a7c3) */
        between(&place, unknownd0, Float4(0.0f, 0.0f, 0.0f, 0.0f), unknown84);
        place.x += moved.x; /* off the frame (0x77a7a7, 0x77a7c7, 0x77a7cf) */
        place.y += moved.y;
        place.z += moved.z;
        unknown68->posDelta =
            Float4A(place.x - turned.x - pose->pointe0.x, place.y - turned.y - pose->pointe0.y,
                    place.z - turned.z - pose->pointe0.z, stands.w);
    }
}
