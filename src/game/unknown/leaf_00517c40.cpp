/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_axisangle.h"
#include "tlg_game_direction.h"
#include "tlg_game_directionto.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotationproduct.h"
#include "tlg_game_rows0134b9f0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived name: the greater of two values, the second where they are equal
 * (`vmaxss` with the length first and the one second at 0x517e34 and 0x517f5a,
 * the first path's length first at 0x517f72; std::max has them reversed) */
template <class T> static inline const T &greater(const T &a, const T &b)
{
    return a > b ? a : b;
}

/* derived names: how far a path goes ahead of its current point and behind
 * it, each kept at one or more */
struct PathLengths {
    PathLengths(float ahead, float behind)
        : front(greater(ahead, 1.0f)), back(greater(behind, 1.0f))
    {
    }

    float front;
    float back;
};

/* derived name: a path's lengths when its current point moves by `shift`
 * along it */
static inline PathLengths shiftedLengths(const Object016ab1d8 *path, float shift)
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
    return PathLengths(ahead, behind);
}

/* derived name: the turn about Y at each of the points towards the next
 * one, the last point's the one before it */
static inline void turnsAlong(Float4A *turns, const Float4A *points, int count)
{
    Float4A turn(0.0f, 0.0f, 0.0f, 1.0f);
    for (int i = 0; i < count - 1; ++i) {
        const Float4A direction = directionTo(points[i], points[i + 1]);
        turn = Float4A(rotationY(atan2f(direction.x, direction.z) * (180.0f / 3.14159265f)).xyzw);
        turns[i] = turn;
    }
    turns[count - 1] = turn;
}

/* derived name: a vector turned by a rotation's rows, w 1; `out` may be the
 * vector itself, so x and y wait until z is made. Both composing loops show
 * it: x's and y's sums are added as written, as a named value's are, z's is
 * regrouped (0x51916d, 0x5192f4) */
static inline void turnBy(Float4A &out, const Float4A &v, const Rows0134b9f0 &rows)
{
    const float x = v.x * rows.rows[0].x + v.y * rows.rows[1].x + v.z * rows.rows[2].x;
    const float y = v.x * rows.rows[0].y + v.y * rows.rows[1].y + v.z * rows.rows[2].y;
    out.z = v.x * rows.rows[0].z + v.y * rows.rows[1].z + v.z * rows.rows[2].z;
    out.x = x;
    out.y = y;
    out.w = 1.0f;
}

/* derived name: a rotation made unit length, VECTOR_W when it is too short
 * to scale */
static inline Float4A unitRotation(const Vector4 &q)
{
    const float lengthSquared = dot4(q.v, q.v);
    if (lengthSquared > VECTOR_EPSILON_SQ_VALUE) {
        const float scale = 1.0f / sqrtf(lengthSquared);
        return Float4A(lane(q.v, 0) * scale, lane(q.v, 1) * scale, lane(q.v, 2) * scale,
                       lane(q.v, 3) * scale);
    }
    return Float4A(VECTOR_W);
}

/* derived name: the rotation a weight of the way from one to another along
 * the straight line, on the first one's side, made unit length. The negation
 * is one operation on the whole vector (0x518970), as slerp()'s is, and the
 * blend is written out lane by lane, as nlerp()'s is (tlg_game_vector.h): the
 * scale is then the second operand of the last product here (0x518a4d,
 * 0x518e80, 0x518fe6) and the first where the rotation comes whole from
 * memory (0x518b5c) */
static inline Float4A blendRotations(const Vector4 &from, const Vector4 &to, float weight)
{
    Vector4 target(to);
    if (dot4(to.v, from.v) < 0.0f)
        target.v = -target.v;
    const Vector4 r(lane(from.v, 0) + (lane(target.v, 0) - lane(from.v, 0)) * weight,
                    lane(from.v, 1) + (lane(target.v, 1) - lane(from.v, 1)) * weight,
                    lane(from.v, 2) + (lane(target.v, 2) - lane(from.v, 2)) * weight,
                    lane(from.v, 3) + (lane(target.v, 3) - lane(from.v, 3)) * weight);
    return unitRotation(r);
}

/* derived name: a point and its rotation seen from another's (the rotation
 * handed in first: the main loop takes its address before it asks on which
 * side of the current point it is, 0x5186f0, as blendTurns() begins with it) */
static inline Vector4 relativeTo(const Float4A &turn, const Float4A &point, const Float4A &baseTurn,
                                 const Float4A &basePoint, Float4A &offset)
{
    const Float4A inverse = conjugate(baseTurn);
    Float4A product;
    FUN_013439c0(&product, &inverse, &turn);
    const Vector4 relative(product);
    Rows0134b9f0 rows;
    FUN_0134b9f0(&rows, inverse);
    turnBy(offset, point - basePoint, rows);
    return relative;
}

/* derived name: a point and its rotation taken back from being seen from
 * another's (the rotation first, as relativeTo() has them: both loops form the
 * points' index before the turns', 0x5190c7 and 0x519215) */
static inline void compose(Float4A &turn, Float4A &point, const Float4A &baseTurn,
                           const Float4A &basePoint)
{
    Float4A product;
    FUN_013439c0(&product, &baseTurn, &turn);
    turn = product;
    Rows0134b9f0 rows;
    FUN_0134b9f0(&rows, baseTurn);
    Float4A offset;
    turnBy(offset, point, rows);
    point = offset + basePoint;
}

/* derived name: an axis made unit length, the fallback when it has none */
static inline void makeUnitAxis(Float4A &axis, const Vector4 &fallback)
{
    const Vector4 v(axis);
    float lengthSquared = 0.0f;
    for (int i = 0; i < 3; ++i)
        lengthSquared += lane(v.v, i) * lane(v.v, i);
    const float length = sqrtf(lengthSquared);
    const bool tiny = length < 0.00001f;
    const Vec4 lengths = _mm_set1_ps(length);
    const Vec4 divisor = tiny ? _mm_set1_ps(1.0f) : lengths;
    setXYZ(axis.unaligned(), _mm_div_ps(v.v, divisor), fallback.v, tiny);
}

/* derived name: the point `t` of the way from one to another: the second one
 * read whole and moved back toward the first lane by lane, the first one's w
 * kept, as FUN_013a0850 has it between two keys (0x13a0993 to 0x13a09e6, the
 * same instructions and registers as 0x518ff0 to 0x51905b) */
static inline Float4 pointBetween(const Float4A &from, const Float4A &to, float t)
{
    Float4 point = to.unaligned();
    point.x = (point.x - from.x) * t + from.x;
    point.y = (point.y - from.y) * t + from.y;
    point.z = (point.z - from.z) * t + from.z;
    point.w = from.w;
    return point;
}

/* derived name: the turn a weight of the way from one to another, by the way
 * `kind` says: 0 the straight blend, 1 and 2 about the axis between them, to
 * one side whatever is shorter once they are more than 45 degrees apart. The
 * base has no second site of it (of FUN_0134bb20's 24 calls only this one is
 * followed by the 45 degree test, and the {360, -360} pair has one reader,
 * 0x518cca), so it stays this file's. That it is a function shows in three
 * places: `kind` is read twice from memory (0x518a77, 0x518cb6); the product's
 * lanes leave as two quadwords (0x518d4a), a copy made before it was inlined;
 * its objects share the slots of the caller's other helpers (-0xb0, -0xf0) */
static inline Float4A blendTurns(const Float4A &from, const Float4A &to, float weight,
                                 const int &kind)
{
    if (kind == 0)
        return blendRotations(Vector4(static_cast<const Float4Data &>(from)),
                              Vector4(static_cast<const Float4Data &>(to)), weight);
    Float4A difference;
    const Float4A inverse = conjugate(from);
    Float4A product;
    FUN_013439c0(&product, &to, &inverse);
    difference = unitRotation(Vector4(product));
    Float4A axis;
    float angle = FUN_0134bb20(difference, axis);
    makeUnitAxis(axis, Vector4(0.0f, 1.0f, 0.0f, 0.0f));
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
    const Float4A rotation(Object00206a90(axis.x, axis.y, axis.z, angle * weight).rotation);
    Float4A result;
    FUN_013439c0(&result, &rotation, &from);
    return result;
}

/* derived name: the point at `t` of the cubic from one point to another whose
 * inner control points are a third of each end's tangent away, the first
 * one's w kept (each sum's left operand's, as the operators have it). The two
 * ends are weighed first, then the two inner points, in the parameters' order:
 * the second end's products free the registers the first inner point's take
 * (0x519603 before 0x519607 and 0x51960b) */
static inline Float4A cubicPoint(const Float4A &from, const Float4A &to, const Float4A &fromTangent,
                                 const Float4A &toTangent, float t)
{
    const float t2 = t * t;
    const float t3 = t2 * t;
    const Float4A first = from + fromTangent * 0.3333f;
    const Float4A second = to - toTangent * 0.3333f;
    const float b0 = -t3 + 3.0f * t2 - 3.0f * t + 1.0f;
    const float b1 = 3.0f * t3 - 6.0f * t2 + 3.0f * t;
    const float b2 = -3.0f * t3 + 3.0f * t2;
    return from * b0 + to * t3 + first * b1 + second * b2;
}

/* derived name: a point put through a matrix, w 1: the function that
 * func_00a104a0.cpp has under this name, the result four floats. That it is a
 * function shows in the last loop too, which stays scalar (0x519750): the 1
 * goes into the array as an integer, copied out of the returned value, and
 * the vectoriser takes no loop whose loads and stores of one array differ in
 * type */
static inline Float4 transformPoint(const Matrix01343890 &matrix, const Float4A &point)
{
    return Float4(point.x * matrix.rows[0].x + point.y * matrix.rows[1].x +
                      point.z * matrix.rows[2].x + matrix.rows[3].x,
                  point.x * matrix.rows[0].y + point.y * matrix.rows[1].y +
                      point.z * matrix.rows[2].y + matrix.rows[3].y,
                  point.x * matrix.rows[0].z + point.y * matrix.rows[1].z +
                      point.z * matrix.rows[2].z + matrix.rows[3].z,
                  1.0f);
}

/* derived name: the point `along` lies on, walked by the points' lengths from
 * `point` ahead (along above 0) or behind it (below 0), `offset` set as
 * Object016ab1d8::pointAtLength() sets it. The sum is handed in, as
 * FUN_00521a80 and FUN_0051afa0 hand it to theirs: FUN_00517520 makes the
 * address of +0x278 for its last walk ahead of the test of the point, beside
 * +0x270's (0x5178bd, 0x5178cb; the test 0x5178f5) */
static inline PathPoint0051b980 *pointAlong(const Object016ab1d8 *path, PathPoint0051b980 *point,
                                            float along, float &offset)
{
    offset = 0.0f;
    if (!point)
        return 0;
    if (along == 0.0f)
        return point;
    if (along > 0.0f) {
        for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
            if (!(along > point->length10)) {
                offset = along;
                return point;
            }
            along -= point->length10;
        }
        offset = along + path->tail288->length10;
        return 0;
    }
    along = -along;
    for (point = static_cast<PathPoint0051b980 *>(point->previous8); point;
         point = static_cast<PathPoint0051b980 *>(point->previous8)) {
        if (!(along > point->length10)) {
            offset = point->length10 - along;
            return point;
        }
        along -= point->length10;
    }
    offset = along;
    return 0;
}

/* derived name: the path's point at a distance from its current one */
static inline PathPoint0051b980 pointAt(Object016ab1d8 *path, float distance)
{
    float offset;
    PathPoint0051b980 *point =
        pointAlong(path, path->unknown270, distance + path->unknown278, offset);
    return FUN_0051e920(path, point, offset, distance >= 0.0f);
}

/* derived names: the points of a path at even steps: `backCount` of them from
 * `backLength` behind up to its current point moved by `shift`, then the rest
 * of `frontCount` up to `frontLength` ahead, and one more past the last by the
 * path's direction there. The number of the current point is returned. Each
 * loop's step is one division ahead of it (0x517591, 0x51774e) */
int FUN_00517520(Float4A *points, Object016ab1d8 *path, unsigned frontCount, unsigned backCount,
                 float shift, float frontLength, float backLength)
{
    const unsigned current = backCount - 1;
    int count = 0;
    const float backStep = 1.0f / (float)current;
    for (unsigned i = 0; i < backCount; ++i)
        points[count++] = pointAt(path, ((float)i * backStep - 1.0f) * backLength + shift).point;
    const float frontStep = 1.0f / (float)(frontCount - 1);
    for (unsigned i = 1; i < frontCount; ++i) {
        /* a value of its own: its lanes are stored one by one (0x51787f to
         * 0x517892), where the points behind are copied whole (0x5176c5) */
        const Float4A point = pointAt(path, (float)i * frontStep * frontLength + shift).point;
        points[count++] = point;
    }
    /* the pose first, the points' places after its call (0x51792b, 0x517937) */
    const PathPoint0051b980 last = pointAt(path, frontLength + shift);
    points[count] = points[count - 1] + last.direction30;
    return current;
}

// NONMATCHING: 1,451 of 1,538 in place, every instruction the base's in kind and
// order, the base's size, frame and slots; left, in order: the sum of the two
// lengths (0x517fa0, the front first in the base, the back here); two values read
// back in the other order (0x5183ec, 0x5183f3) and, from there, r14 and r15
// exchanged through the main loop.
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
    if ((blend <= 0.0f && fromOffset == 0.0f) || from == to) {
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
    const PathLengths fromLengths = shiftedLengths(from, fromShift);
    const float toShift = toOffset - (1.0f - t) * step;
    const PathLengths toLengths = shiftedLengths(to, toShift);
    const float front =
        frontLength > 0.0f ? frontLength : greater(fromLengths.front, toLengths.front);
    const float back = backLength > 0.0f ? backLength : greater(fromLengths.back, toLengths.back);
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
            const Vector4 fromTurn = relativeTo(fromTurns[i], fromPoints[i], fromTurns[i + 1],
                                                fromPoints[i + 1], fromStep);
            const Vector4 toTurn =
                relativeTo(toTurns[i], toPoints[i], toTurns[i + 1], toPoints[i + 1], toStep);
            const Float4A turn = blendRotations(fromTurn, toTurn, t);
            points[i] = pointBetween(fromStep, toStep, t);
            turns[i] = turn;
        } else if (i > current) {
            Float4A fromStep, toStep;
            const Vector4 fromTurn = relativeTo(fromTurns[i], fromPoints[i], fromTurns[i - 1],
                                                fromPoints[i - 1], fromStep);
            const Vector4 toTurn =
                relativeTo(toTurns[i], toPoints[i], toTurns[i - 1], toPoints[i - 1], toStep);
            const Float4A turn = blendRotations(fromTurn, toTurn, t);
            points[i] = pointBetween(fromStep, toStep, t);
            turns[i] = turn;
        } else {
            const Float4A turn = blendTurns(fromTurns[i], toTurns[i], t, turnKind);
            points[i] = pointBetween(fromPoints[i], toPoints[i], t);
            turns[i] = turn;
        }
    }
    for (int i = current - 1; i >= 0; --i)
        compose(turns[i], points[i], turns[i + 1], points[i + 1]);
    for (int i = current + 1; i < total; ++i)
        compose(turns[i], points[i], turns[i - 1], points[i - 1]);

    Object016b9108 *navmesh = from->Navmesh.get();
    const PathPoint0051b980 first = pointAt(from, fromOffset + extra);
    const PathPoint0051b980 second = pointAt(to, toOffset + extra);
    emptyPath(path);
    FUN_00516950(path, points, total, current, Float4A(0.0f, 0.0f, 0.0f, 0.0f), 0, mode);
    if (extra != 0.0f || step != 0.0f) {
        const PathPoint0051b980 here = pointAt(path, extra);
        const Float4A at = cubicPoint(first.point, second.point, first.direction30 * step,
                                      second.direction30 * step, t);
        /* both are values of their own: the rotation's slot is shared with
         * the main loop's (0x518b87, 0x519666), the point is copied behind it
         * and kept across the call (0x51966e to 0x519696) */
        const Float4A noTurn(VECTOR_W);    /* derived name */
        const Float4A origin = here.point; /* derived name */
        Matrix01343890 matrix;
        FUN_01343890(&matrix, noTurn, at);
        for (int i = 0; i < total; ++i) {
            points[i] = transformPoint(matrix, points[i] - origin);
        }
        FUN_00516950(path, points, total, current, Float4A(0.0f, 0.0f, 0.0f, 0.0f), 0, mode);
    }
    path->Navmesh.set(navmesh);
}
