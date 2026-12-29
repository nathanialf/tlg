/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_lanedistance.h"
#include "tlg_game_object016ad930.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_record0136ad80.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_rotationfacing.h"
#include "tlg_game_unitdirection.h"

/* FUN_0079b9f0: slot 8 of the vtable at 0x16ad930 (the word at 0x16ad980): the body put at its start,
 * then, where the point of the first link's support is one of the path's, held to the path: the place
 * the link's distance off that point's side (or where the walk from there by the step's turn ends), the
 * body turned to face the way a holder stands off to there after the blend and the turn at +0xb0, the
 * pose's own taken off, and put so that the joint of the Name at +0xfc stands at the place, the start's
 * offset at +0xd0 let go by the transition's fraction. The hit at +0x70 is the path's point, and the
 * link is set to it */
// NONMATCHING: 2,615 bytes of the base's 2,710, 103 of its 519 instructions in place, the first
// difference at 0x79b9fd (the frame); not equal: the record's point, which the base copies whole into
// the target (0x79bdac) and ours as two quadwords, and the release of the record's array, in line in
// the base (0x79bdcf to 0x79be2e) and a call in ours
void Object016ad930::slot8(Start00774760 *pose)
{
    unknown68->rotation.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    unknown68->position = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    if (!slot22())
        return;
    Body0077bac0 *body = unknown68;
    const Float4A &turn = pose->rotation60; /* derived name */
    const Part0079af40 &part = body->part5120;
    int index = part.way.indexOfEdge(link100.unknown0, link100.held8);
    if (index == -1)
        return;
    const PathPoint00b0bbf0 &edge = part.way.edges[index];
    const s16 joint = pose->skeleton.jointIndex(namefc);
    Float4A sampling;
    _mm_store_ps(
        &sampling.x,
        static_cast<const Float4Data &>(pose->transforms[joint].transform.position).vector());
    const float distance = link100.distance;
    /* derived name: the place beside the link, its lanes read again for the walk (0x79bd2d to 0x79bd85) */
    const Float4A beside(edge.position + Vector0077bac0(distance * edge.side.x,
                                                        distance * edge.side.y,
                                                        distance * edge.side.z));
    Float4A target = beside;
    unknown160 = 0;
    if (edge.flags & part.id) {
        const Float4A &before = pose->rotationd0.xyzw;
        if (body->unknown1c18 == 22) {
            const Float4A first =
                turnedPoint(edge.position, Float4A(-before.x, -before.y, -before.z, before.w));
            const Float4A second =
                turnedPoint(edge.end, Float4A(-before.x, -before.y, -before.z, before.w));
            const int along = second.z >= first.z;
            Record0136ad80 record;
            record.edge = index;
            record.unknown4 = along;
            record.target = beside;
            record.id = part.id;
            record.unknownc = fabsf(pose->unknown70.z);
            FUN_007a5270(&part.way, &record);
            target = record.point;
            index = record.found;
            unknown160 = record.unknown2c;
            unknown164 = record.unknown50;
        }
        const PathPoint00b0bbf0 &on = part.way.edges[index];
        const Float4A &from = unknown164 ? on.position : on.end;
        const float gone =
            distanceBetweenPoints(from.x, from.y, from.z, target.x, target.y, target.z);
        const Float4A facing = rotationFacing(
            FUN_007a5f70(part.way.edges, index, unknown164, 0, part.unknown5c, gone));
        switch (unknown68->unknown1c18) {
        case 23:
        case 24:
            unknownb0 = product(unknownb0, turn);
            break;
        case 22:
            unknownb0 =
                rotationY(dot(frontOf(facing), frontOf(pose->rotationd0)) >= 0.0f ? 0.0f : 180.0f)
                    .xyzw;
            break;
        }
        const Float4A left = FUN_0136b280();
        const Float4A whole = product(product(facing, left), unknownb0);
        const Float4A result = product(Float4A(-before.x, -before.y, -before.z, before.w), whole);
        const Float4A offset = turnedPoint(sampling, whole);
        const float fraction = unknown84; /* derived name */
        const Vector0077bac0 faded(unknownd0.x - unknownd0.x * fraction,
                                   unknownd0.y - unknownd0.y * fraction,
                                   unknownd0.z - unknownd0.z * fraction);
        const Float4A place(faded.x + target.x - offset.x - pose->pointe0.x,
                            faded.y + target.y - offset.y - pose->pointe0.y,
                            faded.z + target.z - offset.z - pose->pointe0.z, target.w);
        unknown68->rotation.xyzw = result;
        unknown68->position = place;
    }
    const PathPoint00b0bbf0 &stood = part.way.edges[index];
    unknown70->hit.reset();
    unknown70->hit.found = 1;
    unknown70->hit.point = target;
    unknown70->hit.unknown40 = stood.direction;
    unknown70->hit.object = stood.support.object.get();
    unknown70->hit.setKind();
    FUN_0079b7b0(&stood, target);
    link130.unknown20 = sampling;
}
