/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad228.h"
#include "tlg_game_point007560c0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* NONMATCHING: 1,151 of 1,151 bytes, 215 of 217 instructions in the base's order: the two that move
 * the stack pointer differ, the base's frame is 0x138 bytes and ours 0x178. The base uses slots of
 * the body's turn (0x779f14, 0x779f32, 0x779f75) again for the whole turn, the joint's point and the
 * turned point (0x77a08d, 0x77a0ae, 0x77a0a7). */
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
        const Float4A rotation(
            (unknown120.unknown8 ? unknown120.frame10.rotation : own).unaligned());
        /* its address made at 0x779e7e, the frame's at 0x779e85 */
        const Float4A &ownPoint = pose->pointe0;
        const Float4Data &stands = /* derived name */
            unknown120.unknown8 ? unknown120.frame10.position : ownPoint;
        Float4A target;
        _mm_store_ps(&target.x, stands.vector()); /* taken whole (0x779eb4, 0x779ec0) */
        const Float4A looksFrom = rotation;       /* derived name */
        const Float4A goal = target;              /* derived name */
        unknown68->rotation.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown68->position = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        const Float4A looks = product(product(looksFrom, FUN_0136b280()), unknownb0);
        const Float4A turn = product(Float4A(-own.x, -own.y, -own.z, own.w), looks);
        unknown68->rotation.xyzw = turn; /* the body read behind the product (0x779fb5) */
        const s16 joint = pose->skeleton.jointIndex(namefc); /* widened at its use (0x77a0a3) */
        const Entry00c14000 *transforms = pose->transforms;
        const Float4A whole = product(own, unknown68->rotation.xyzw);
        const Float4A point(transforms[joint].transform.position.unaligned());
        const Float4A turned = turnedPoint(point, whole);
        Float4 rest; /* derived name: what is left of the offset (0x77a0cf to 0x77a124) */
        between(&rest, unknownd0, Float4(0.0f, 0.0f, 0.0f, 0.0f), unknown84);
        unknown68->position = Float4A(rest.x + goal.x - turned.x - pose->pointe0.x,
                                      rest.y + goal.y - turned.y - pose->pointe0.y,
                                      rest.z + goal.z - turned.z - pose->pointe0.z, goal.w);
        unknown100 = point;
        trackMember(pose);
        if (unknown120.records130[1].found) {
            const Result013685a0 hit = unknown120.records130[1];
            unknown120.FUN_002155f0(hit);
            unknown120.FUN_00215b90(rotation, target);
            unknown70->hit = unknown120.records130[0];
            unknown70->unknownf0 = unknown68->unknown1760;
        }
    }
}
