/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_front0042da30.h"
#include "tlg_game_heading.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object016adac0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* NONMATCHING: 2,058 of 2,058 bytes, 373 of 383 instructions in the base order, the frame 0xf8 as
 * the base has it. The base adds the cosine z first (0x79e651), and the sign and the cosine of the
 * way to the turn stand in other registers there (0x79e704 to 0x79e75f). */
/* FUN_0079e430, slot 7 of Object016adac0: the body at +0x68 starts from no turn and no offset; it
 * is turned from where the pose looks toward the opposite of the direction at +0x400 seen from the
 * node at +0x3c0, laid flat, where that direction is not steep, by a small part of the way while
 * the pose's object at +0x58 has a level; then moved a quarter of the way that brings the joint the
 * Name at +0xfc names to the point of the collection's node, whose frame the collection takes.
 * Then the body's result at +0x2170, when there is one, is the hit of the object at +0x70. */
void Object016adac0::slot7(Start00774760 *pose)
{
    if (slot22()) {
        const Object016b85e0 *node = unknown100.node38.get();
        const Held00773d80 *held = pose->unknown58;
        const Float4A rotation(node->unknown140.xyzw.unaligned());
        const Float4A target(node->unknown120.unaligned());
        unknown68->rotation.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        unknown68->position = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        { /* the body's turn: its slots are used again behind it (0x79ea25, 0x79ea49, 0x79ea4d) */
            const Float4A frame(unknown3c0.get()->unknown140.xyzw.unaligned());
            const Float4A away = turnedPoint(unknown400, frame);
            const float rise = away.y;
            float level = 0.0f;
            if (held)
                level = held->level != 0.0f;
            const Float4A &own = pose->rotationd0.xyzw;
            float part = 0.0f;
            Float4A front = rotationFront(own);
            if (fabsf(rise) < 0.8f) {
                const Float4A flat(away.x, 0.0f, away.z, 1.0f);
                const float scale =
                    1.0f / sqrtf(flat.x * flat.x + flat.y * flat.y + flat.z * flat.z);
                const Float4A facing(-(flat.x * scale), -(flat.y * scale), -(flat.z * scale),
                                     flat.w);
                const float along = dotProductXYZ(facing, front);
                front = facing;
                part = 0.05f -
                       (along > 0.0f ? along : 0.0f) * 0.05f; /* behind the stores (0x79e655) */
            }
            const Float4A ahead = turnedPoint(front, Float4A(-own.x, -own.y, -own.z, own.w));
            const Float4A turn(
                Object0020d4b0(Float4A(0.0f, 0.0f, 1.0f, 0.0f), ahead).rotation.xyzw);
            unknown68->rotation.xyzw =
                slerp(Float4A(0.0f, 0.0f, 0.0f, 1.0f), turn, level != 0.0f ? part : 1.0f);
        }
        const Entry00c14000 *transforms = pose->transforms;
        const u32 joint = pose->skeleton.jointIndex(namefc);
        const Float4A whole = product(pose->rotationd0.xyzw, unknown68->rotation.xyzw);
        const Float4A body = pose->pointe0 + Vector0077bac0(unknown68->position);
        const Float4A stands(transforms[joint].transform.position.unaligned()); /* derived name */
        const Float4A offset = turnedPoint(stands, whole);
        const Float4A place = body + Vector0077bac0(offset);
        unknown68->move(0.25f * (Vector0077bac0(target) - Vector0077bac0(place)));
        if (unknown100.unknown8)
            unknown100.FUN_00215b90(rotation, target);
        if (unknown68->result2170.found)
            unknown70->hit = unknown68->result2170;
    }
}
