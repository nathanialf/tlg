/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad228.h"
#include "tlg_game_point007560c0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* FUN_00779e30, slot 7 of Object016ad228: the body at +0x68 starts from no turn and no offset; it
 * is turned so that the pose looks as the collection's frame, or the pose's own without one, does
 * after the blend of the rotation at +0xc0 and the rotation at +0xb0; then moved so that the joint
 * the Name at +0xfc names stands at the frame's point, off it by what is left of the offset at
 * +0xd0. The joint's own point is kept at +0x100. Where the collection's second record has a hit,
 * the collection is filled from it and takes the frame, and the object at +0x70 the first record. */
void Object016ad228::slot7(Start00774760 *pose)
{
    if (slot22()) {
        const Float4A &own = pose->rotationd0.xyzw;
        /* its address made at 0x779e7e, the frame's at 0x779e85 */
        const Float4A &ownPoint = pose->pointe0;
        const Float4A rotation(
            (unknown120.unknown8 ? unknown120.frame10.rotation : own).unaligned());
        const Float4Data &stands = /* derived name */
            unknown120.unknown8 ? unknown120.frame10.position : ownPoint;
        Float4A target;
        _mm_store_ps(&target.x, stands.vector()); /* taken whole (0x779eb4, 0x779ec0) */
        const Float4A looksFrom = rotation;       /* derived name */
        const Float4A goal = target;              /* derived name */
        unknown68->rotDelta.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown68->posDelta = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        { /* the body's turn: its slots are used again behind it (0x77a08d, 0x77a0a7, 0x77a0ae) */
            const Float4A blend = FUN_0136b280(); /* derived name (0x779f14) */
            const Float4A looks = product(product(looksFrom, blend), unknownb0);
            const Float4A turn = product(Float4A(-own.x, -own.y, -own.z, own.w), looks);
            unknown68->rotDelta.xyzw = turn; /* the body read behind the product (0x779fb5) */
        }
        { /* the body's place: the record below stands on its first slot (0x77a08d, 0x77a1b1) */
            const s16 joint = pose->skeleton.jointIndex(namefc); /* widened at its use (0x77a0a3) */
            const Entry00c14000 *transforms = pose->transforms;
            const Float4A whole = product(own, unknown68->rotDelta.xyzw);
            const Float4A point(transforms[joint].transform.position.unaligned());
            const Float4A turned = turnedPoint(point, whole);
            /* derived name: what is left of the offset (0x77a0cf to 0x77a124), then the point it moves */
            Float4 place;
            between(&place, unknownd0, Float4(0.0f, 0.0f, 0.0f, 0.0f), unknown84);
            place.x += goal.x; /* the point off the frame (0x77a108, 0x77a128, 0x77a130) */
            place.y += goal.y;
            place.z += goal.z;
            unknown68->posDelta =
                Float4A(place.x - turned.x - pose->pointe0.x, place.y - turned.y - pose->pointe0.y,
                        place.z - turned.z - pose->pointe0.z, goal.w);
            unknown100 = point;
        }
        trackMember(pose);
        if (unknown120.records130[1].found) {
            const Result013685a0 hit = unknown120.records130[1];
            unknown120.FUN_002155f0(hit);
            unknown120.FUN_00215b90(rotation, target);
            unknown70->hit = unknown120.records130[0];
            unknown70->unknownf0 = unknown68->unknown14d0.unknown290;
        }
    }
}
