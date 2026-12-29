/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_axisangle.h"
#include "tlg_game_edgesense.h"
#include "tlg_game_lanedistance.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016ad7a0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_record0136ad80.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_rotationfacing.h"
#include "tlg_game_unitdirection.h"
#include "tlg_simd.h"

/* derived name: from the way's edge to a point, what is met on the way written to `hit`, the edge's index
 * returned or a negative number (0x798c8d, 0x798c92); not traced */
int FUN_007529a0(const Edges007a5270 *way, int index, const Float4A &rotation, const Float4A &end,
                 int unknown4, int unknown5, Float4A *hit, Object016b9108 *mesh);

/* derived name; INFERRED: the path's direction near a point of an edge, as a value: the call for the state 17 writes a
 * slot that no other object of the function shares (-0x130, 0x7987f7), read once behind it (0x79880b) */
static inline Float4A directionNear(const Part00799560 &part, int index, float distance)
{
    Float4A direction;
    FUN_007a5d90(&direction.x, part.way.edges, index, 1, 0, part.unknown5c, distance);
    return direction;
}

/* FUN_00797d40: slot 7 of the vtable at 0x16ad7a0 (the word at 0x16ad7e8): the body put at its
 * start, then, where the point of the first link's support is one of the path's, turned to face the way
 * there and put so that the joint of the Name at +0xfc stands beside the link */
// NONMATCHING: 5,535 bytes of the base's 5,436, 184 of its 1,031 instructions in place. Not equal, as far as traced:
// the base keeps the pose's pointer at -0x200 (0x7980f0) where it stays in r15 here, and most slots stand 8 bytes
// higher here (0x797e1b); the place beside the link is read again from its slot behind the search, whichever way was
// taken (-0x110 at 0x798475), and its lanes are kept as values here; the lanes of the turned joint are read again
// from their slot in both arms (-0x170 at 0x798c33 and 0x79903a) and kept as values here; the edge found is stored
// on each way out of the test of the ends (0x798526, 0x79861f, 0x79863c) and in other places here. The other lines
// that differ, to 0x79926a, are not traced
void Object016ad7a0::slot7(Start00774760 *pose)
{
    unknown68->rotDelta.xyzw = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    unknown68->posDelta = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    if (!slot22())
        return;
    CustomProxyExt *body = unknown68;
    const Part00799560 &part = body->part4f80;
    const Float4A &before = pose->rotationd0.xyzw;
    int index = part.way.indexOfSupport(link100.unknown0, link100.held8.get());
    if (index == -1)
        return;
    const PathPoint00b0bbf0 &point = part.way.edges[index];
    const s16 joint = pose->skeleton.jointIndex(namefc);
    const Float4A sampling((pose->transforms + joint)->transform.position.unaligned());
    const float distance = link100.distance;
    const int id = part.id; /* read once, ahead of the switch (0x797ed0) */
    /* derived name: the place beside the link */
    const Float4A beside(point.position + Vector0077bac0(distance * point.side.x,
                                                         distance * point.side.y,
                                                         distance * point.side.z));
    Float4A target = beside;
    unknown170 = 0;
    switch (body->State) {
    case 17:
        if (point.flags & id) {
            int edge = index; /* derived name */
            int along = leadsAhead(point, before);
            Record0136ad80 record;
            record.edge = index;
            record.unknown4 = along;
            record.target = beside;
            record.id = id;
            record.unknownc = fabsf(pose->unknown70.z);
            record.unknown20 = 1;
            record.lower = unknown164;
            record.upper = unknown168;
            if (unknown160) {
                record.unknownc = 0.0f;
                unknown160 = 0;
            }
            FUN_007a5270(&part.way, &record);
            if (record.unknown2c != 4) {
                target = record.point;
                edge = record.found;
                along = record.unknown50;
            }
            unknown170 = record.unknown2c;
            const PathPoint00b0bbf0 &on = part.way.edges[edge];
            Float4A direction = on.direction;
            const float gone = distanceBetweenPoints(target.x, target.y, target.z, on.position.x,
                                                     on.position.y, on.position.z);
            const float half = on.length * 0.5f;
            const float reach = half < part.unknown5c ? half : part.unknown5c;
            if (gone < reach || on.length - gone < reach) {
                int next = -1;
                int forward = 0;
                if (along) {
                    if (on.hasNext) {
                        next = on.next;
                        forward = on.nextForward;
                    }
                } else if (on.hasPrevious) {
                    next = on.previous;
                    forward = on.previousForward;
                }
                if (next != -1) {
                    /* derived names: the other edge's side as it lies where the two meet, and the side
                     * of the edge stood on */
                    const Float4 &side = part.way.edges[next].side;
                    const Float4 meeting =
                        gone >= reach
                            ? (forward ? side : Float4(-side.x, -side.y, -side.z, -side.w))
                            : (forward ? Float4(-side.x, -side.y, -side.z, -side.w) : side);
                    const Float4A to = unitDirection(Float4A(meeting.x, 0.0f, meeting.z, 0.0f));
                    const Float4 own =
                        along ? on.side : Float4(-on.side.x, -on.side.y, -on.side.z, -on.side.w);
                    const Float4A from = unitDirection(Float4A(own.x, 0.0f, own.z, 0.0f));
                    const Float4A turned(Object0020d4b0(from, to).rotation.xyzw);
                    Float4A axis;
                    float angle = FUN_0134bb20(turned, axis);
                    if (axis.y < 0.0f)
                        angle = -angle;
                    if (angle >= unknown164 && angle <= unknown168) {
                        direction = directionNear(part, edge, gone);
                    }
                }
            }
            const Float4A facing = rotationFacing(Float4(direction.x, 0.0f, direction.z, 0.0f));
            const Float4A left = FUN_0136b280();
            const Float4A whole = product(product(facing, left), unknownb0);
            const Float4A result =
                product(Float4A(-before.x, -before.y, -before.z, before.w), whole);
            const Float4A swung =
                turnedPoint(Float4A(-sampling.x, -sampling.y, -sampling.z, sampling.w), whole);
            const Vector0077bac0 away(unitDirection(swung));
            Vector0077bac0 offset(swung);
            if (unknown174 & 1) {
                Object016b9108 *mesh = 0; /* derived name */
                if ((part.unknown4 & 0x11) == 0x11)
                    mesh = Ref00503fb0<Object016a76f8>(unknown68->unknownadd0[1]).get();
                Float4A hit;
                if (FUN_007529a0(&part.way, index, before,
                                 Float4A(target.x + offset.x + away.x * unknown16c,
                                         target.y + offset.y + away.y * unknown16c,
                                         target.z + offset.z + away.z * unknown16c, target.w),
                                 1, 0, &hit, mesh) >= 0) {
                    const Vector0077bac0 met = Vector0077bac0(hit) - Vector0077bac0(target);
                    if (sqrtf(met.x * met.x + met.y * met.y + met.z * met.z) <= part.unknown10)
                        offset = met - unknown16c * away;
                }
            }
            const Float4A place(target.x + offset.x - pose->pointe0.x,
                                target.y + offset.y - pose->pointe0.y,
                                target.z + offset.z - pose->pointe0.z, target.w);
            unknown68->rotDelta.xyzw = result;
            unknown68->posDelta = place;
            index = edge;
        }
        break;
    case 18:
    case 19: {
        const Float4A direction = directionNear(part, index, distance);
        const Float4A facing = rotationFacing(Float4(direction.x, 0.0f, direction.z, 0.0f));
        const Float4A left = FUN_0136b280();
        const Float4A whole = product(product(facing, left), unknownb0);
        const Float4A result = product(Float4A(-before.x, -before.y, -before.z, before.w), whole);
        const Float4A swung =
            turnedPoint(Float4A(-sampling.x, -sampling.y, -sampling.z, sampling.w), whole);
        const Vector0077bac0 away(unitDirection(swung));
        Vector0077bac0 offset(swung);
        if (unknown174 & 1) {
            /* the reference is taken and let go here too (0x798556 to 0x798bb1), its value not handed on:
             * FUN_007529a0 gets a zero (0x798c0e) */
            if ((part.unknown4 & 0x11) == 0x11)
                Ref00503fb0<Object016a76f8>(unknown68->unknownadd0[1]);
            Float4A hit;
            if (FUN_007529a0(&part.way, index, before,
                             Float4A(target.x + offset.x + away.x * unknown16c,
                                     target.y + offset.y + away.y * unknown16c,
                                     target.z + offset.z + away.z * unknown16c, target.w),
                             1, 0, &hit, 0) >= 0) {
                const Vector0077bac0 met = Vector0077bac0(hit) - Vector0077bac0(target);
                if (sqrtf(met.x * met.x + met.y * met.y + met.z * met.z) <= part.unknown10)
                    offset = met - unknown16c * away;
            }
        }
        const Float4A place(target.x + offset.x - pose->pointe0.x,
                            target.y + offset.y - pose->pointe0.y,
                            target.z + offset.z - pose->pointe0.z, target.w);
        unknown68->rotDelta.xyzw = result;
        unknown68->posDelta = place;
        unknown170 = 1;
        break;
    }
    }
    const PathPoint00b0bbf0 &stood = part.way.edges[index];
    unknown70->hit.reset();
    unknown70->hit.found = 1;
    unknown70->hit.point = target;
    unknown70->hit.unknown40 = part.direction;
    unknown70->hit.object = stood.support.object.get();
    unknown70->hit.setKind();
    unknown70->unknownf0 = unknown68->unknown14d0.unknown290;
    FUN_00797b10(&stood, target);
    link130.unknown20 = sampling;
}
