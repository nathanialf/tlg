/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_lanedistance.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ace40.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_record0136ad80.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_rotationfacing.h"
#include "tlg_simd.h"

/* FUN_007762c0: slot 6 of the vtable at 0x16ace40 (the word at 0x16ace80). After the base's reset
 * and the body's, where the body's tracker holds a point of its path: the first link set to it. The
 * rotation that faces the way a holder stands off to there, the path's own direction up, is taken
 * off the start's rotation, and what is left, relative to the turn at +0xb0, is kept at +0xc0. The
 * start's point moved by what lies between the tracked place and the turned joint is kept at +0xd0.
 * The turn is none or a half, by whether the start faces the same way */
void Object016ace40::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown4 = 1;
    unknown24.unknown8 = 1;
    unknown24.unknownc = 1;
    unknown24.requested = 1;
    unknown24.unknown24 = 1;
    unknown70->unknownc8 = 0;
    unknown68->bodyc00.get()->setTargetFilter(0);
    const int second = unknown68->unknownb0c; /* derived name */
    unknown68->bodyc00.get()->setNonContactGroup(second);
    CustomProxyExt *body = unknown68;
    if (!body->trackerA.unknown0)
        return;
    const int index = body->trackerA.unknown2c;
    const PathPoint00b0bbf0 &point = body->part5080.way.edges[index];
    const s16 joint = start->skeleton.jointIndex(namefc);
    Float4A sampling;
    _mm_store_ps(
        &sampling.x,
        static_cast<const Float4Data &>((start->transforms + joint)->transform.position).vector());
    Float4A place;
    _mm_store_ps(&place.x, static_cast<const Float4Data &>(body->trackerA.unknown10).vector());
    FUN_00776990(&point, &place);
    const Float4 front = FUN_007a5f70(unknown68->part5080.way.edges, index, 1, 0,
                                      unknown68->part5080.unknown54, link100.distance);
    Float4A up;
    FUN_007a5d90(&up.x, unknown68->part5080.way.edges, index, 1, 0, unknown68->part5080.unknown54,
                 link100.distance);
    const Float4A facing = rotationFacing(front, up);
    const Quaternion &rotation = start->rotationd0;
    Float4A turned;
    FUN_01343bb0(&turned, sampling, rotation.xyzw);
    unknownb0 = rotationY(dot(frontOf(facing), frontOf(rotation)) >= 0.0f ? 0.0f : 180.0f).xyzw;
    unknownc0 = product(product(conjugate(facing), rotation.xyzw), conjugate(unknownb0));
    const Float4A &from = start->pointe0;
    unknownd0 = Float4A(turned.x - place.x + from.x, turned.y - place.y + from.y,
                        turned.z - place.z + from.z, from.w);
    unknown160 = 0;
    unknown164 = 1;
}

/* derived name: a point through the matrix, its rows scaled by the point's lanes and the fourth row
 * added. INFERRED to make the whole point: each of its six sites reads the third lane alone, which
 * is all the base makes (0x7770dc to 0x7770ec with 0x7771b5, and 0x7771a0 to 0x7771c6, in
 * FUN_00776bd0; two ends at each of FUN_00791820's two sites) */
inline Float4A carried(const Float4A &point, const Matrix01343890 &matrix) /* derived name */
{
    return Float4A(point.x * matrix.rows[0][0] + point.y * matrix.rows[1][0] +
                       point.z * matrix.rows[2][0] + matrix.rows[3][0],
                   point.x * matrix.rows[0][1] + point.y * matrix.rows[1][1] +
                       point.z * matrix.rows[2][1] + matrix.rows[3][1],
                   point.x * matrix.rows[0][2] + point.y * matrix.rows[1][2] +
                       point.z * matrix.rows[2][2] + matrix.rows[3][2],
                   1.0f);
}

/* derived name: whether a walk at the signed speed along the edge goes toward the edge's far end,
 * by which end has the greater third lane in the frame, each end carried through the frame turned
 * back; 0 where the speed is 0. The base has this run at three sites: 0x776e5c to 0x777205 in
 * FUN_00776bd0, and FUN_00791820's two, behind the matrices made at 0x791ee3 and 0x79231c, which
 * share the end from 0x792678 to 0x7926bd. The frame is turned back for each end: the size of its
 * determinant is tested twice (0x776fd0, 0x7770d0) and each arm has its own scale (0x777099,
 * 0x777157). The matrix is the caller's: FUN_00791820's two stand in arms of which one runs, and
 * have cells of their own (rbp-0xb0 and rbp-0x70) */
inline int walkedForward(const Matrix01343890 &frame, const PathPoint00b0bbf0 &edge, float speed)
{
    const float start = carried(edge.position, inverted(frame)).z;
    const float end = carried(edge.end, inverted(frame)).z;
    int along = 0;
    if (speed > 0.0f)
        along = end >= start;
    else if (speed < 0.0f)
        along = end <= start;
    return along;
}

/* FUN_00776bd0: slot 8 of the vtable at 0x16ace40 (the word at 0x16ace90), as Object016ad930's
 * (FUN_0079b9f0): the body's two deltas cleared, then, where the first link's support is one of
 * the path's points, the place the link's distance off that point's side; in the state 21 the
 * place where the walk from there ends, walked the way the pose's speed takes in the frame the
 * pose stands in. The body is turned to face the way a holder stands off to there, the path's
 * own direction up, after the blend and the turn at +0xb0, the pose's own taken off, and put so
 * that the joint of the Name at +0xfc stands at the place, the offset at +0xd0 let go by the
 * transition's fraction. The hit at +0x70 is the path's point, and the second link is set to it */
// NONMATCHING: 3,656 bytes of the base's 3,688; 563 of its 711 instructions equal in the aligned
// compare, 649 by shape; the frame is 0x208 bytes in the base and 0x1f8 in ours. Not equal: the
// order and the registers of the inverse's reads and products (0x776e61 to 0x7771b5): the base
// reads the second row's second element at 0x776f36, behind the two-lane products, ours ahead of
// the first of them; the cells written at 0x776df6 to 0x776e4f and read at 0x7771ca, 0x77722e and
// 0x777234; the rest by registers and cells
void Object016ace40::slot8(Start00774760 *pose)
{
    unknown68->rotDelta.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    unknown68->posDelta = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    if (!slot22())
        return;
    CustomProxyExt *body = unknown68;
    const Quaternion &rotation = pose->rotationd0;
    const Float4A &origin = pose->pointe0; /* derived name */
    const Part007762c0 &part = body->part5080;
    int index = part.way.indexOfEdge(link100);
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
    /* derived name: the place beside the link */
    const Float4A beside(edge.position + Vector0077bac0(distance * edge.side.x,
                                                        distance * edge.side.y,
                                                        distance * edge.side.z));
    Float4A target = beside;
    unknown160 = 0;
    if (edge.flags & id) {
        if (body->State == 21) {
            const float speed = pose->unknown70.z; /* derived name */
            const Matrix01343890 &frame = matrixOf(rotation.xyzw, origin);
            const int along = walkedForward(frame, edge, speed);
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
        const Float4 front =
            FUN_007a5f70(part.way.edges, index, unknown164, 0, part.unknown54, gone);
        Float4A up;
        const int way = unknown164; /* derived name: read ahead of the edges (0x7773f0) */
        FUN_007a5d90(&up.x, part.way.edges, index, way, 0, part.unknown54, gone);
        const Float4A facing = rotationFacing(front, up);
        if (unknown68->State == 21) {
            const float turn = /* derived name */
                dot(frontOf(facing), frontOf(rotation)) >= 0.0f ? 0.0f : 180.0f;
            unknownb0 = rotationY(turn).xyzw;
        }
        const Float4A left = FUN_0136b280();
        const Float4A whole = product(product(facing, left), unknownb0);
        const Float4A result = product(conjugate(rotation.xyzw), whole);
        Float4A turned;
        FUN_01343bb0(&turned, sampling, whole);
        const float fraction = unknown84; /* derived name */
        const Vector0077bac0 faded(unknownd0.x - unknownd0.x * fraction,
                                   unknownd0.y - unknownd0.y * fraction,
                                   unknownd0.z - unknownd0.z * fraction);
        const Float4A place(faded.x + target.x - turned.x - origin.x,
                            faded.y + target.y - turned.y - origin.y,
                            faded.z + target.z - turned.z - origin.z, target.w);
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
    FUN_00776990(&stood, &target);
    link130.unknown20 = sampling;
}
