/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_axisangle.h"
#include "tlg_game_direction.h"
#include "tlg_game_directionto.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotationproduct.h"
#include "tlg_game_rows0134b9f0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived name: a path's lengths ahead and behind when its current point
 * moves by `shift` along it, each kept at one or more */
static inline void shiftedLengths(const Object016ab1d8 *path, float shift, float &front,
                                  float &back)
{
    float ahead = path->FrontRest;
    float behind = path->BackRest;
    if (shift > 0.0f) {
        if (ahead < shift) {
            behind += ahead;
            ahead = 0.0f;
        } else {
            ahead -= shift;
            behind += shift;
        }
    } else {
        shift = -shift;
        if (behind < shift) {
            ahead += behind;
            behind = 0.0f;
        } else {
            ahead -= shift;
            behind += shift;
        }
    }
    front = ahead > 1.0f ? ahead : 1.0f;
    back = behind > 1.0f ? behind : 1.0f;
}

/* derived name: the turn about Y at each of the points towards the next
 * one, the last point's the one before it */
static inline void turnsAlong(Float4A *turns, const Float4A *points, int count)
{
    Float4A turn(0.0f, 0.0f, 0.0f, 1.0f);
    for (int i = 0; i < count - 1; ++i) {
        const Float4A direction = directionTo(points[i], points[i + 1]);
        turn = rotationY(atan2f(direction.x, direction.z) * (180.0f / 3.14159265f));
        turns[i] = turn;
    }
    turns[count - 1] = turn;
}

/* derived name: a vector turned by a rotation's rows, w 1 */
static inline Float4A turned(const Float4A &v, const Rows0134b9f0 &rows)
{
    const float x = v.x * rows.rows[0].x + v.y * rows.rows[1].x + v.z * rows.rows[2].x;
    const float y = v.x * rows.rows[0].y + v.y * rows.rows[1].y + v.z * rows.rows[2].y;
    const float z = v.x * rows.rows[0].z + v.y * rows.rows[1].z + v.z * rows.rows[2].z;
    return Float4A(x, y, z, 1.0f);
}

/* derived name: a rotation made unit length, VECTOR_W when it is too short
 * to scale */
static inline Vector4 unitRotation(const Vector4 &q)
{
    const float lengthSquared = dot4(q.v, q.v);
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        Vector4 r;
        for (int i = 0; i < 4; ++i)
            lane(r.v, i) = lane(q.v, i) * scale;
        return r;
    }
    return VECTOR_W;
}

/* derived name: the rotation a weight of the way from one to another along
 * the straight line, on the first one's side, made unit length */
static inline Vector4 blendRotations(const Vector4 &from, const Vector4 &to, float weight)
{
    Vector4 target(to);
    if (dot4(to.v, from.v) < 0.0f) {
        for (int i = 0; i < 4; ++i)
            lane(target.v, i) = -lane(target.v, i);
    }
    Vector4 r;
    for (int i = 0; i < 4; ++i)
        lane(r.v, i) = lane(from.v, i) + (lane(target.v, i) - lane(from.v, i)) * weight;
    return unitRotation(r);
}

/* derived name: a point and its rotation seen from another's */
static inline Vector4 relativeTo(const Float4A &basePoint, const Float4A &baseTurn,
                                 const Float4A &point, const Float4A &turn, Float4A &offset)
{
    const Float4A inverse = conjugate(baseTurn);
    Float4A product;
    FUN_013439c0(&product, &inverse, &turn);
    const Vector4 relative(product);
    Rows0134b9f0 rows;
    FUN_0134b9f0(&rows, inverse);
    offset = turned(point - basePoint, rows);
    return relative;
}

/* derived name: a point and its rotation taken back from being seen from
 * another's */
static inline void compose(Float4A &point, Float4A &turn, const Float4A &basePoint,
                           const Float4A &baseTurn)
{
    Float4A product;
    FUN_013439c0(&product, &baseTurn, &turn);
    turn = product;
    Rows0134b9f0 rows;
    FUN_0134b9f0(&rows, baseTurn);
    const Float4A offset = turned(point, rows);
    point = Float4A(offset.x + basePoint.x, offset.y + basePoint.y, offset.z + basePoint.z, 1.0f);
}

/* derived name: an axis made unit length, Y when it has none (a literal in
 * .rodata, 0x518b7b, stored in front of the axis's read, 0x518b8f) */
static inline void makeUnitAxis(Float4A &axis)
{
    const Vector4 fallback(0.0f, 1.0f, 0.0f, 0.0f);
    const Vector4 v(axis);
    const float length = sqrtf(lane(v.v, 0) * lane(v.v, 0) + lane(v.v, 1) * lane(v.v, 1) +
                               lane(v.v, 2) * lane(v.v, 2));
    const bool tiny = length < 0.00001f;
    const Vec4 divisor = tiny ? _mm_set1_ps(1.0f) : _mm_set1_ps(length);
    setXYZ(axis.unaligned(), _mm_div_ps(v.v, divisor), fallback.v, tiny);
}

/* derived name: the turn a weight of the way from one to another, by the way
 * `kind` says: 0 the straight blend, 1 and 2 about the axis between them, to
 * one side whatever is shorter once they are more than 45 degrees apart. A
 * function of its own handing its turn back by value: the product's four
 * lanes leave as two quadwords (0x518d4a to 0x518d98, a copy made in memory
 * before it is inlined) */
static inline Float4A blendTurns(const Float4A &from, const Float4A &to, float weight,
                                 const int &kind)
{
    if (kind == 0)
        return blendRotations(Vector4(static_cast<const Float4Data &>(from)),
                              Vector4(static_cast<const Float4Data &>(to)), weight)
            .floats();
    const Float4A inverse = conjugate(from);
    Float4A product;
    FUN_013439c0(&product, &to, &inverse);
    const Vector4 difference = unitRotation(Vector4(product));
    Float4A axis;
    float angle = FUN_0134bb20(difference.floats(), axis);
    makeUnitAxis(axis);
    if (axis.y < 0.0f) {
        axis.x = -axis.x;
        axis.y = -axis.y;
        axis.z = -axis.z;
        angle = -angle;
    }
    if (fabsf(angle) > 45.0f && (angle >= 0.0f) != (kind == 2)) {
        axis.x = -axis.x;
        axis.y = -axis.y;
        axis.z = -axis.z;
        angle = (angle < 0.0f ? -360.0f : 360.0f) - angle;
    }
    const Object00206a90 part(axis.x, axis.y, axis.z, angle * weight);
    const Float4A rotation(part.rotation);
    Float4A result;
    FUN_013439c0(&result, &rotation, &from);
    return result;
}

/* derived name: the point at `t` of the cubic with four control points, the
 * first one's w kept */
static inline Float4A cubicPoint(const Float4A &p0, const Float4A &p1, const Float4A &p2,
                                 const Float4A &p3, float t)
{
    const float t2 = t * t;
    const float t3 = t2 * t;
    const float a = -t3 + 3.0f * t2 - 3.0f * t + 1.0f;
    const float b = 3.0f * t3 - 6.0f * t2 + 3.0f * t;
    const float c = -3.0f * t3 + 3.0f * t2;
    return Float4A(p0.x * a + p1.x * b + p2.x * c + p3.x * t3,
                   p0.y * a + p1.y * b + p2.y * c + p3.y * t3,
                   p0.z * a + p1.z * b + p2.z * c + p3.z * t3, p0.w);
}

/* derived name: the path's point at a distance from its current one */
static inline PathPoint0051b980 pointAt(Object016ab1d8 *path, float distance)
{
    float offset;
    PathPoint0051b980 *point = path->pointAtLength(distance, offset);
    return FUN_0051e920(path, point, offset, distance >= 0.0f);
}

// NONMATCHING: 7,845 of 7,877 bytes, 1,342 of 1,521 instructions aligned, the
// frame the base's (0x318). The call list, the loops and the walks are the
// base's. Left, in order: which of the first two answers is asked for first
// (0x517c72); 0x517e39; 0x51814b and 0x518155; the unit rotation's slot
// (0x518b60: -0xb0, shared); the compare behind the divide made once
// (0x518bea, 0x518c15); the turn one vector at the join (0x518d6a to 0x518d98,
// 0x519067), ours four integers; 0x51861f, 0x51889c, 0x518ff0.
/* derived names: the path made of two others, `blend` of the way from the
 * first to the second, each taken from its own current point moved by its
 * offset and by its share of `step`. Both are cut into points at the same
 * lengths ahead and behind (the longer of the two, or the lengths given),
 * `count` in all; each point is blended as seen from its neighbour nearer
 * the current one, so the shape is blended and not the place; the current
 * point's turn goes the way `turnKind` says (0 the shorter, 1 and 2 to one
 * side). When the path moves on (`extra`, `step`) the whole is put where a
 * cubic between the two current points passes. */
void FUN_00517c40(Object016ab1d8 *path, Object016ab1d8 *from, Object016ab1d8 *to, float fromOffset,
                  float toOffset, float step, float blend, float extra, float frontLength,
                  float backLength, int count, const int &mode,
                  const int &turnKind) /* derived name */
{
    if ((fromOffset == 0.0f && blend <= 0.0f) || from == to) {
        emptyPath(path);
        FUN_005155c0(path, from, from->pointsMode, 0);
        return;
    }
    if (toOffset == 0.0f && blend >= 1.0f) {
        emptyPath(path);
        FUN_005155c0(path, to, to->pointsMode, 0);
        return;
    }
    const float t = blend < 0.0f ? 0.0f : (blend < 1.0f ? blend : 1.0f);
    const float fromShift = t * step + fromOffset;
    float fromFront, fromBack;
    shiftedLengths(from, fromShift, fromFront, fromBack);
    const float toShift = (t - 1.0f) * step + toOffset;
    float toFront, toBack;
    shiftedLengths(to, toShift, toFront, toBack);
    float front = fromFront > toFront ? fromFront : toFront;
    float back = fromBack > toBack ? fromBack : toBack;
    if (frontLength > 0.0f)
        front = frontLength;
    if (backLength > 0.0f)
        back = backLength;
    const float scale = 1.0f / (front + back) * count;
    const int backCount = int(scale * back + 1.0f) + 1;
    const int frontCount = int(scale * front + 1.0f) + 1;
    const int total = frontCount + backCount;

    Array01343a80<Float4A> buffer;
    buffer.resize(total * 6);
    Float4A *fromPoints = buffer.begin();
    Float4A *toPoints = fromPoints + total;
    const int current =
        FUN_00517520(fromPoints, from, frontCount, backCount, fromShift, front, back);
    FUN_00517520(toPoints, to, frontCount, backCount, toShift, front, back);
    Float4A *fromTurns = fromPoints + total * 2;
    Float4A *toTurns = fromPoints + total * 3;
    turnsAlong(fromTurns, fromPoints, total);
    turnsAlong(toTurns, toPoints, total);
    Float4A *points = fromPoints + total * 4;
    Float4A *turns = fromPoints + total * 5;

    for (int i = 0; i < total; ++i) {
        if (i < current) {
            Float4A fromStep, toStep;
            const Vector4 fromTurn = relativeTo(fromPoints[i + 1], fromTurns[i + 1], fromPoints[i],
                                                fromTurns[i], fromStep);
            const Vector4 toTurn =
                relativeTo(toPoints[i + 1], toTurns[i + 1], toPoints[i], toTurns[i], toStep);
            const Vector4 turn = blendRotations(fromTurn, toTurn, t);
            points[i] = lerpPoint(fromStep, toStep, t);
            turns[i] = turn.floats();
        } else if (i > current) {
            Float4A fromStep, toStep;
            const Vector4 fromTurn = relativeTo(fromPoints[i - 1], fromTurns[i - 1], fromPoints[i],
                                                fromTurns[i], fromStep);
            const Vector4 toTurn =
                relativeTo(toPoints[i - 1], toTurns[i - 1], toPoints[i], toTurns[i], toStep);
            const Vector4 turn = blendRotations(fromTurn, toTurn, t);
            points[i] = lerpPoint(fromStep, toStep, t);
            turns[i] = turn.floats();
        } else {
            const Float4A turn = blendTurns(fromTurns[i], toTurns[i], t, turnKind);
            points[i] = lerpPoint(fromPoints[i], toPoints[i], t);
            turns[i] = turn;
        }
    }
    for (int i = current - 1; i >= 0; --i)
        compose(points[i], turns[i], points[i + 1], turns[i + 1]);
    for (int i = current + 1; i < total; ++i)
        compose(points[i], turns[i], points[i - 1], turns[i - 1]);

    Object016b9108 *navmesh = from->Navmesh.get();
    const PathPoint0051b980 first = pointAt(from, fromOffset + extra);
    const PathPoint0051b980 second = pointAt(to, toOffset + extra);
    emptyPath(path);
    FUN_00516950(path, points, total, current, Float4A(0.0f, 0.0f, 0.0f, 0.0f), 0, mode);
    if (extra != 0.0f || step != 0.0f) {
        const PathPoint0051b980 here = pointAt(path, extra);
        const float reach = step * 0.3333f;
        const Float4A at = cubicPoint(first.point, first.point + first.direction30 * reach,
                                      second.point - second.direction30 * reach, second.point, t);
        Matrix01343890 matrix;
        FUN_01343890(&matrix, Float4A(VECTOR_W), at);
        for (int i = 0; i < total; ++i) {
            const Float4A offset = points[i] - here.point;
            points[i] = Float4A(offset.x * matrix.rows[0].x + offset.y * matrix.rows[1].x +
                                    offset.z * matrix.rows[2].x + matrix.rows[3].x,
                                offset.x * matrix.rows[0].y + offset.y * matrix.rows[1].y +
                                    offset.z * matrix.rows[2].y + matrix.rows[3].y,
                                offset.x * matrix.rows[0].z + offset.y * matrix.rows[1].z +
                                    offset.z * matrix.rows[2].z + matrix.rows[3].z,
                                1.0f);
        }
        FUN_00516950(path, points, total, current, Float4A(0.0f, 0.0f, 0.0f, 0.0f), 0, mode);
    }
    path->Navmesh.set(navmesh);
}
