/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_object016ad548.h"

/* derived names: FUN_00790530 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1595594[16];
extern const char D_15955a4[13];
extern const char D_15955b1[8];
extern const char D_15955b9[10];

Name D_5818360(D_1595594, false);
Name D_5818340(D_15955a4, false);
Name D_5818344(D_15955b1, false);
Name D_5818480(D_15955b9, false);

/* the quaternion of a 4x4 matrix's rotation (leaf_013435f0.cpp) */
void FUN_013435f0(Quaternion *out, const Matrix01343890 *matrix); /* derived name */

Object01343880 *FUN_0075d110(Object016b85e0 *node, const Name &name, int active); /* derived name */

/* derived names: the rotation whose axes are a direction (turned to the
 * side of a reference direction), the up axis, and the two crosses between:
 * the matrix's rows are the cross of the direction with the up axis, the
 * cross of the up axis with that, the up axis itself and this file's w axis.
 * Both crosses are made whole before the matrix is filled, each product
 * with the second vector's lane first (the six of the second row at
 * 0x7907f7 to 0x79080b, ahead of the first row's stores at 0x79080f); the
 * up axis is copied into the third row whole (vmovaps at 0x790843 and
 * 0x79084b); the w axis is this file's VECTOR_W (two qword loads at
 * 0x7907bc and 0x7907c3, four dword stores at 0x790850 to 0x790861); the
 * result is copied lane after lane (z and w are read at 0x790876, behind
 * the stores of x and y) */
// NONMATCHING: 78/81 in the mini, 316 bytes as the base's (rounds 2500S and 2502S): the test's three products
// have the direction's lane first in the base (0x790772, 0x790776, 0x790781: `vmulss xmm3, xmm0, xmm3`) and the
// reference's first here, whichever way the text has them
void FUN_00790760(Float4 *out, float x, float y, float z, float referenceX, float referenceY,
                  float referenceZ, const Float4A &up) /* derived name */
{
    if (x * referenceX + y * referenceY + z * referenceZ < 0.0f) {
        x = -x;
        y = -y;
        z = -z;
    }
    const Float4A side(up.z * y - up.y * z, up.x * z - up.z * x, up.y * x - up.x * y, 0.0f);
    const Float4A top(side.z * up.y - side.y * up.z, side.x * up.z - side.z * up.x,
                      side.y * up.x - side.x * up.y, 0.0f);
    Matrix01343890 matrix;
    matrix.rows[0] = side;
    matrix.rows[1] = top;
    matrix.rows[2] = up;
    matrix.rows[3] = Float4A(VECTOR_W);
    Quaternion rotation;
    FUN_013435f0(&rotation, &matrix);
    out->x = rotation.xyzw.x;
    out->y = rotation.xyzw.y;
    out->z = rotation.xyzw.z;
    out->w = rotation.xyzw.w;
}

/* derived name: a share held between nothing and all: FUN_0078e160 has it three times in line
 * (`vminss` with one, `vcmpltss` with zero, `vandnps`: 0x78e5ef, 0x78e6f4, 0x78e9ac); file-local,
 * as every caller is this unit's and the base holds no body of it */
static float saturate(float value)
{
    return value < 0.0f ? 0.0f : (value < 1.0f ? value : 1.0f);
}

/* derived name: how far along the way from `from` to `to` the plane through `point` whose normal
 * is `side` cuts it, as a share of the way; where both ends stand on one side of the plane, or the
 * way runs along it (their difference within 0.00001), nothing for the end `from` nearer to the
 * point and all for the other. FUN_0078e160 has it twice in line: 0x78e557 to 0x78e68d over the
 * walker's member, 0x78e8e0 to 0x78ea43 over an edge's own two points; file-local, as every caller
 * is this unit's and the base holds no body of it */
static float shareOfWay(const Float4 &side, const Float4A &point, const Float4A &from,
                        const Float4A &to)
{
    const float pointSide = point.x * side.x + point.y * side.y + point.z * side.z;
    const float fromSide = from.x * side.x + from.y * side.y + from.z * side.z;
    const float toSide = to.x * side.x + to.y * side.y + to.z * side.z;
    if ((toSide - pointSide) * (fromSide - pointSide) <= 0.0f) {
        const float way = toSide - fromSide;
        if (fabsf(way) > 0.00001f)
            return saturate((pointSide - fromSide) / way);
    }
    const float fromX = from.x - point.x;
    const float fromY = from.y - point.y;
    const float fromZ = from.z - point.z;
    const float toX = to.x - point.x;
    const float toY = to.y - point.y;
    const float toZ = to.z - point.z;
    return sqrtf(fromX * fromX + fromY * fromY + fromZ * fromZ) <
                   sqrtf(toX * toX + toY * toY + toZ * toZ)
               ? 0.0f
               : 1.0f;
}

/* FUN_0078e160: slot 6 of the vtable at 0x16ad548 (the word at 0x16ad588). It starts with the base's
 * slot 6 in line (0x78e174 to 0x78e23b; that body is func_00775420.cpp's and keeps that file's w axis,
 * 0x5817a20: it arrives at the link), then sets this class's flags (0x78e242 to 0x78e28d) and the
 * body's state (0x78e294 to 0x78e2cd). The body's walker is taken once, ahead of slot 22's call
 * (`mov rbx, [r14+0x68]` at 0x78e2cd, kept over the call; only the walker's fields are read through it,
 * 0x78e2e1 to 0x78e302): where slot 22 answers, the walker's edge of its member's index is aimed at
 * from the member's first point, which is copied whole with a float's alignment into a point of this
 * function's own (`vmovups` at 0x78e2e8, `vmovaps` to the frame at 0x78e309: the read slot 17 makes
 * of the pose's rotation, leaf_00790260.cpp) and handed on by its address (0x78e2f0). Then the
 * object's name at +0x138 is the subtype of the component D_5818340 names under the held object's
 * node: it is emptied whatever the answer (0x78e335 to 0x78e368) and assigned where there is a
 * component (0x78e378 to 0x78e3d9: the one test of the component's name at 0x78e382 is the
 * assignment's own, against the empty name). The reference direction is this file's VECTOR_Y for
 * the name D_5818344 (one qword and one dword of 0x5818350, 0x78e3f0), else the y axis of the
 * start's rotation over the rotation's squared length (0x78e41a to 0x78e4ae: the squares summed as
 * x with z and y with w, 0x78e44e to 0x78e456). The steps left at +0x130: the member's edge and
 * its index are read first (0x78e4b9, 0x78e4bf), then whether a begun step counts (0x78e4c8 to
 * 0x78e4f7: always, but in the body's state 25 only for its kind 3 above the ground's 0.00001);
 * the start's point's share of the member's way times the way's length (0x78e691) is the way
 * gone, and the steps are the way gone in the walker's steps (one reciprocal of the step behind
 * fmodf's call, 0x78e6db, and two products, 0x78e6e1 and 0x78e6f0), one more where the rest of
 * the last is past the share at +0x134 (0x78e709), and never more than the whole way's (a division
 * of its own, 0x78e728; the lesser of the two as unsigned, 0x78e731). The walker's edge of the
 * link's support is searched for as slot 17 does (0x78eab3 to 0x78eb0b) and read with no test of
 * the answer (0x78eb42), and the rotation is made from its side, the reference and the member's
 * vector at +0x30 (0x78eb63). */
// NONMATCHING: a draft of stretches one to six and eight of nine only (0x78e160 to 0x78e73d and
// 0x78eab0 to 0x78eb63 of 2,952 bytes; rounds 2504S to 2510S): 0x78e73d to 0x78eab0 (the body's
// state 7 with no step left: the query) and 0x78eb68 on (the reader of the rotation) are not
// written, and in the third stretch the point is read and stored ahead of the index here, behind it
// in the base (0x78e2e1, 0x78e309)
void Object016ad548::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown4 = 1;
    unknown24.unknown8 = 1;
    unknown24.unknownc = 1;
    unknown24.requested = 1;
    unknown24.unknown24 = 1;
    unknown70->unknownc8 = 0;
    unknown24.unknown18 = 0;
    unknown70->unknown0 = 1.0f;
    unknown70->unknown4[0] = 0.01f;
    unknown70->unknown4[1] = 0.4f;
    unknown68->unknownc00->setUnknown60(0);
    unknown68->unknownc00->setUnknown64(unknown68->unknownb0c);
    Object01367690 &walker = unknown68->walker53c0;
    if (slot22()) {
        Float4A point;
        point = walker.member1c0.unknown0.unaligned();
        FUN_0078ecf0(&walker.edges[walker.member1c0.unknown58], point);
    }
    const GameObjectExt *component =
        static_cast<const GameObjectExt *>(FUN_0075d110(link100.held8.get()->node, D_5818340, 1));
    name138.release();
    if (component)
        name138 = component->name58;
    Float4A reference;
    if (name138 == D_5818344) {
        reference = Float4A(VECTOR_Y);
    } else {
        const float x = start->rotationd0.xyzw.x;
        const float y = start->rotationd0.xyzw.y;
        const float z = start->rotationd0.xyzw.z;
        const float w = start->rotationd0.xyzw.w;
        const float scale = 1.0f / ((x * x + z * z) + (y * y + w * w));
        reference.x = scale * ((y * x - w * z) * 2.0f);
        reference.y = (y * y - x * x - z * z + w * w) * scale;
        reference.z = scale * ((w * x + z * y) * 2.0f);
    }
    const PathPoint00b0bbf0 &way = walker.edges[walker.member1c0.unknown58];
    bool counted = true;
    if (unknown68->unknown1c18 == 25)
        counted = unknown68->unknown678 == 3 && 0.00001f < unknown68->position.y;
    const float share = shareOfWay(way.side, start->unknowne0, walker.member1c0.unknown10,
                                   walker.member1c0.unknown20);
    const float length = walker.member1c0.unknown60;
    const float step = walker.step;
    const float gone = share * length;
    const float rest = fmodf(gone, step);
    const float rate = 1.0f / step;
    u32 steps = static_cast<u32>(gone * rate);
    if (counted) {
        if (saturate(rest * rate) > unknown134)
            ++steps;
    }
    const u32 all = static_cast<u32>(length / step);
    unknown130 = steps < all ? steps : all;
    const int index =
        indexOfPoint(walker.edges, walker.edgeCount, link100.unknown0, link100.held8.get());
    const PathPoint00b0bbf0 &edge = walker.edges[index];
    Float4 rotation;
    FUN_00790760(&rotation, edge.side.x, edge.side.y, edge.side.z, reference.x, reference.y,
                 reference.z, walker.member1c0.unknown30);
}
