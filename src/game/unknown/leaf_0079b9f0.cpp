/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_edgesense.h"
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
// NONMATCHING: 2,726 bytes of the base's 2,710, 291 of its 519 instructions in place, the frame the
// base's; not equal: the search's operands, which the base reads in the order object, edges, value
// (0x79ba6e to 0x79ba83) and ours the other way about; the address of the turn at +0xb0, which the base
// keeps in a register over the switch and the products (0x79c00b to 0x79c1cf) and ours in the frame, the
// address of the inner product, which the base makes twice (0x79c1ab, 0x79c1c8) and ours once, and two
// slots of the frame changed for each other (0x79bbfe, 0x79bc1d)
void Object016ad930::slot8(Start00774760 *pose)
{
    unknown68->rotDelta.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    unknown68->posDelta = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    if (!slot22())
        return;
    CustomProxyExt *body = unknown68;
    const Float4A &turn = pose->rotation60; /* derived name */
    const Part0079af40 &part = body->part5120;
    const u64 value = link100.unknown0;
    const PathPoint00b0bbf0 *edges = part.way.edges;
    const Object016b9108 *held = link100.held8.get();
    int index = -1;
    for (unsigned i = 0; i < part.way.edgeCount; ++i) {
        if (edges[(int)i].support.is(value, held)) {
            index = i;
            break;
        }
    }
    if (index == -1)
        return;
    const PathPoint00b0bbf0 &edge = part.way.edges[index];
    const s16 joint = pose->skeleton.jointIndex(namefc);
    Float4A sampling;
    _mm_store_ps(
        &sampling.x,
        static_cast<const Float4Data &>((pose->transforms + joint)->transform.position).vector());
    const float distance = link100.distance;
    const int id = part.id;
    /* derived name: the place beside the link, its lanes read again for the walk (0x79bd2d to 0x79bd85) */
    const Float4A beside(edge.position + Vector0077bac0(distance * edge.side.x,
                                                        distance * edge.side.y,
                                                        distance * edge.side.z));
    Float4A target = beside;
    unknown160 = 0;
    if (edge.flags & id) {
        const Float4A &before = pose->rotationd0.xyzw;
        if (body->State == 22) {
            const int along = leadsAhead(edge, before);
            Record0136ad80 record;
            record.edge = index;
            record.unknown4 = along;
            record.target = beside;
            record.id = id;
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
            distanceBetweenPoints(target.x, target.y, target.z, from.x, from.y, from.z);
        /* derived name: the way a holder stands off to there */
        const Float4 off = FUN_007a5f70(part.way.edges, index, unknown164, 0, part.unknown5c, gone);
        const Float4A facing = rotationFacing(off);
        switch (unknown68->State) {
        case 23:
        case 24:
            rotateBy(unknownb0, turn);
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
        unknown68->rotDelta.xyzw = result;
        unknown68->posDelta = place;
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
