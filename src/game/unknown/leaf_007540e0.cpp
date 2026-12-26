/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axisangle.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_request00759270.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what two walks from an edge answered, one each way: whether
 * each was answered, where, and the number FUN_007a5aa0 sets beside it */
struct Answers007540e0 { /* derived name */
    int hasFound[2];     /* +0x0 */
    float found[2];      /* +0x8 */
    int unknown10[2];    /* +0x10 */
};

/* derived names: what the two functions below fill: FUN_00753b90 writes +0x0
 * to +0x67 (0x753e8d to 0x7540ac), a point as it stands to an edge and to a
 * second point; FUN_007540e0 the two groups behind */
struct Target007540e0 {           /* derived name */
    Float4A point;                /* +0x0 */
    Float4A nearEnd;              /* +0x10: the edge's end nearer to the point */
    Float4A farEnd;               /* +0x20 */
    int isSet;                    /* +0x30: 1 (0x753ede) */
    float distance;               /* +0x34: to the second point */
    float wayAlong;               /* +0x38: the next, below 0 against the edge's direction */
    float distanceXZ;             /* +0x3c: the same on the ground */
    float height;                 /* +0x40: the point's y over the position's */
    u32 flags;                    /* +0x44: the edge's */
    int index;                    /* +0x48: the edge's */
    const Object016b9108 *object; /* +0x50: the edge's support, not counted (0x753eee) */
    float weight;                 /* +0x58: 0 at the nearer end, 1 from the reach on */
    float edgeAngle;              /* +0x5c: FUN_0075cee0's, of the edge's direction */
    float edgeLength;             /* +0x60 */
    float angle;                  /* +0x64: from ahead to the second point, 0 beside it */
    u8 unknown68[0x14];
    Answers007540e0 answers;      /* +0x7c: the walks with the first flags */
    Answers007540e0 otherAnswers; /* +0x94: the walks with the other flags */
};

/* derived names: the owner of the edges walked */
struct Object007540e0 { /* derived name */

    void FUN_00753b90(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                      const Float4A &point, const Float4A &turn, const Float4A &position,
                      const Float4A &d); /* derived name */
    void FUN_007540e0(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                      const Float4A &point, const Float4A &turn, const Float4A &position,
                      const Float4A &d, int flags, int otherFlags); /* derived name */

    u8 unknown0[0x8];
    int flags; /* +0x8: used where the caller gives none */
    u8 unknownc[0x20];
    float reach; /* +0x2c: how far from an edge's end the weight grows (0x753d82) */
    u8 unknown30[0x70];
    const PathPoint00b0bbf0 *edges; /* +0xa0 */
};

/* derived name: a point put through a matrix, w 1, as func_00a104a0.cpp's */
static inline Float4 transformPoint(const Matrix01343890 &matrix, const Float4 &point)
{
    const Float4A *m = matrix.rows;
    return Float4(point.x * m[0][0] + point.y * m[1][0] + point.z * m[2][0] + m[3][0],
                  point.x * m[0][1] + point.y * m[1][1] + point.z * m[2][1] + m[3][1],
                  point.x * m[0][2] + point.y * m[1][2] + point.z * m[2][2] + m[3][2], 1.0f);
}

/* derived name: the angle from ahead to a direction seen from a rotation
 * (func_007606f0.cpp); given the path point's own where it stands (0x753e6b) */
float FUN_0075cee0(const Float4A &rotation, const Float4A &direction); /* derived name */

static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    const float x = a.x - b.x;
    const float y = a.y - b.y;
    const float z = a.z - b.z;
    return sqrtf(x * x + y * y + z * z);
}

/* derived name: one of two vectors by one answer, the address chosen (0x753fea,
 * 0x754000): tlg_game_vector.h's select() with a single answer */
static inline Float4A select(const Float4Data &a, const Float4Data &b, bool second)
{
    const Float4Data &chosen = second ? b : a;
    return Float4A(chosen.x, chosen.y, chosen.z, chosen.w);
}

/* derived name: a vector made of unit length in place, zero where it is shorter
 * than 0.00001, its w kept, and the length it had. It squares all three lanes:
 * the one site lays the vector flat first, as directionXZ() of func_0045f8f0.cpp
 * does ahead of normalized(). The lengths, the quotient and the zero are
 * temporaries of the two choices, as normalized()'s are (rbp-0x40, rbp-0x50 and
 * rbp-0x60, the zero made last: 0x753fe5, 0x754004, 0x75401e). The one chosen is
 * read whole ahead of the first store (0x754023 to 0x75402f) */
static inline float normalizeOrZero(Float4A &v)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const bool tiny = length < 0.00001f;
    const Float4A divisor = select(Float4A(length, length, length, length), FLOAT4_ONE, tiny);
    const Float4A unit =
        select(Float4A(v.x / divisor.x, v.y / divisor.y, v.z / divisor.z, v.w / divisor.w),
               Float4A(0.0f, 0.0f, 0.0f, 0.0f), tiny);
    v.x = unit.x;
    v.y = unit.y;
    v.z = unit.z;
    return length;
}

/* derived names: how a point stands to an edge and to a second point: the
 * edge's ends by their distance from the point, a weight that grows from the
 * nearer end up to the reach or the edge's middle, the way to the second point
 * on the ground with a sign (below 0 against the edge's direction), and the
 * angles of the edge and of that way seen from the rotation */
void Object007540e0::FUN_00753b90(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                                  const Float4A &point, const Float4A &turn,
                                  const Float4A &position, const Float4A &d)
{
    Float4A nearEnd(edge->position.unaligned());
    Float4A farEnd(edge->end.unaligned());
    if (distance(farEnd, point) < distance(nearEnd, point)) {
        nearEnd = Float4A(edge->end.unaligned());
        farEnd = Float4A(edge->position.unaligned());
    }
    /* the way from the nearer end to the farther, made in place: the nearer end's lane is read ahead of
     * the farther's in each pair (0x753ca8, 0x753cad), as in triangle_normal.cpp */
    Float4A edgeWay(farEnd);
    edgeWay.x -= nearEnd.x;
    edgeWay.y -= nearEnd.y;
    edgeWay.z -= nearEnd.z;
    const float edgeLength =
        sqrtf(edgeWay.x * edgeWay.x + edgeWay.y * edgeWay.y + edgeWay.z * edgeWay.z);
    const float away = distance(point, nearEnd);
    const float limit = reach < edgeLength * 0.5f ? reach : edgeLength * 0.5f;
    const float ratio = (away < limit ? away : limit) / limit;
    const float weight = ratio < 0.0f ? 0.0f : (ratio < 1.0f ? ratio : 1.0f);
    const Float4A way(d.x - point.x, d.y - point.y, d.z - point.z, d.w);
    /* the lanes are read one after the other and squared in that order: y's square keeps the register the
     * whole sum takes over (0x753da1, 0x753def) */
    const float x = way.x, y = way.y, z = way.z;
    /* both sums stand ahead of both roots (0x753de7, 0x753def), and the whole one's root ahead of the
     * ground's (0x753e2f, 0x753e45) */
    const float lengthSquared = x * x + y * y + z * z;
    const float lengthSquaredXZ = x * x + z * z;
    const float length = sqrtf(lengthSquared);
    const float distanceXZ = sqrtf(lengthSquaredXZ);
    const float scale = lengthSquared - 1e-5f * 1e-5f > 0.0f ? 1.0f / length : 0.0f;
    const float along =
        (way.x * edge->direction.x + way.y * edge->direction.y + way.z * edge->direction.z) * scale;
    /* the sign is chosen ahead of the stores: the negated length is made ahead of the point's load
     * (0x753e73, 0x753e7f) */
    const float wayAlong = along >= 0.0f ? distanceXZ : -distanceXZ;
    target->point = point;
    target->nearEnd = nearEnd;
    target->farEnd = farEnd;
    target->distance = length;
    target->wayAlong = wayAlong;
    target->distanceXZ = distanceXZ;
    target->height = point.y - position.y;
    target->isSet = 1;
    target->flags = edge->flags;
    target->index = index;
    target->object = edge->support.object.get();
    target->weight = weight;
    target->edgeAngle = FUN_0075cee0(turn, edge->direction);
    target->edgeLength = edgeLength;
    target->angle = 0.0f;
    Float4A local;
    FUN_01343bb0(&local, way, Float4A(-turn.x, -turn.y, -turn.z, turn.w));
    local.y = 0.0f; /* the sum has no y (0x753fa1), nor has the division (0x75400d) */
    if (normalizeOrZero(local) > 0.00001f) {
        const Float4A turned(Object0020d4b0(Float4A(0.0f, 0.0f, 1.0f, 0.0f), local).rotation.xyzw);
        Float4A axis;
        float angle = FUN_0134bb20(turned, axis);
        if (axis.y < 0.0f)
            angle = -angle;
        target->angle = angle;
    }
}

/* derived names: FUN_00753b90 with the same arguments; then, seen from the
 * rotation and the position, whether the edge runs to the side of x or away
 * from it, and the way walked from the point four times: that way and the
 * other with the first flags, that way and the other with the other flags.
 * Each request ends before the next is made and all four stand in one place
 * of the frame (their arrays are zeroed at 0x7543d5, 0x754579, 0x754723 and
 * 0x7548ca, freed from 0x754534, 0x7546d4, 0x754885 and 0x754a26). The last
 * two also say whether the edge has none of the other flags (0x754718) */
void Object007540e0::FUN_007540e0(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                                  const Float4A &point, const Float4A &turn,
                                  const Float4A &position, const Float4A &d, int flags,
                                  int otherFlags)
{
    FUN_00753b90(target, index, edge, point, turn, position, d);
    if (flags == 0)
        flags = this->flags;
    Matrix01343890 frame;
    FUN_01343890(&frame, turn, position);
    const Matrix01343890 back = inverse(frame);
    const int upward = transformPoint(back, edge->end.unaligned()).x >=
                       transformPoint(back, edge->position.unaligned()).x;
    {
        Request00759270 request;
        request.index = index;
        request.upward = upward;
        request.point = point;
        request.flags = flags;
        FUN_007a5aa0(edges, &request);
        target->answers.hasFound[0] = request.answered != 0;
        if (target->answers.hasFound[0]) {
            target->answers.found[0] = request.found;
            target->answers.unknown10[0] = request.unknown70;
        }
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = !upward;
        request.point = point;
        request.flags = flags;
        FUN_007a5aa0(edges, &request);
        target->answers.hasFound[1] = request.answered != 0;
        if (target->answers.hasFound[1]) {
            target->answers.found[1] = request.found;
            target->answers.unknown10[1] = request.unknown70;
        }
    }
    const int isWithout = (edge->flags & otherFlags) == 0;
    {
        Request00759270 request;
        request.index = index;
        request.upward = upward;
        request.point = point;
        request.flags = otherFlags;
        request.unknown8 = isWithout;
        FUN_007a5aa0(edges, &request);
        target->otherAnswers.hasFound[0] = request.answered != 0;
        if (target->otherAnswers.hasFound[0]) {
            target->otherAnswers.found[0] = request.found;
            target->otherAnswers.unknown10[0] = request.unknown70;
        }
    }
    {
        Request00759270 request;
        request.index = index;
        request.upward = !upward;
        request.point = point;
        request.flags = otherFlags;
        request.unknown8 = isWithout;
        FUN_007a5aa0(edges, &request);
        target->otherAnswers.hasFound[1] = request.answered != 0;
        if (target->otherAnswers.hasFound[1]) {
            target->otherAnswers.found[1] = request.found;
            target->otherAnswers.unknown10[1] = request.unknown70;
        }
    }
}
