/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotation.h"
#include "tlg_game_up0078e160.h"
#include "tlg_game_object016ad548.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_record0136ad80.h"
#include "tlg_game_fade013e7030.h"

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

/* the product of two rotations (func_01249ca0.cpp) */
void FUN_013439c0(Float4A *out, const Float4A *a, const Float4A *b); /* derived name */

/* a point turned by a rotation */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */
/* the walker's sides turned by `rotation` and moved to `point`, and the body that holds them: it
 * writes no answer (0x7753f6) and reads x, y and z of the point (0x775117 to 0x775124) and two dwords
 * of the body (0x775329, 0x775330) */
void FUN_00774fd0(Object0136b4f0 *sides, const Float4A &rotation, const Float4A &point,
                  const Body0077bac0 *body); /* derived name */

Object01343880 *FUN_0075d110(Object016b85e0 *node, const Name &name, int active); /* derived name */

/* the walker's elements asked with a record, which goes in by address
 * (0x78e834, 0x78f2fd: rdi the elements at +0x298 of the walker, rsi the
 * record; the function writes rcx and rdx in its entry block, 0x7a52ae and
 * 0x7a52c2, ahead of any read of them: two parameters); the answer comes
 * back in the record */
void FUN_007a5270(Array05943280<Element01367690> *elements,
                  Record0136ad80 *record); /* derived name */

/* derived names: the rotation whose axes are a direction (turned to the
 * side of a reference direction), the up axis, and the two crosses between:
 * the matrix's rows are the cross of the direction with the up axis, the
 * cross of the up axis with that, the up axis itself and this file's w axis.
 * File-local: the base's body takes three lanes of each direction in
 * registers and the up axis by address. The first is a reference, whose
 * three loads the link's argument promotion puts at the call (0x78eb42 to
 * 0x78eb4e; the up axis, copied whole at 0x790843, is left a pointer); the
 * reference direction comes in as three lanes, as FUN_0075cc60 takes its
 * point: FUN_0078e160 reads its x and y ahead of the first's loads, while
 * the edges' register is still held (rdx at 0x78eb10 and 0x78eb58). Both of
 * the base's callers are this file's (0x78eb63, 0x78f42c). The
 * test has the reference's lane first in each product, as the walker's test
 * of its way has: the lanes are read in that order, and the base keeps each
 * product with the lane read last as its first operand (0x790772, 0x790776,
 * 0x790781) and the sum with the second product ahead of the first
 * (0x79077d), then the third (0x790788).
 * Both crosses are made whole before the matrix is filled, each product
 * with the second vector's lane first (the six of the second row at
 * 0x7907f7 to 0x79080b, ahead of the first row's stores at 0x79080f); the
 * up axis is copied into the third row whole (vmovaps at 0x790843 and
 * 0x79084b); the w axis is this file's VECTOR_W (two qword loads at
 * 0x7907bc and 0x7907c3, four dword stores at 0x790850 to 0x790861); the
 * result is copied lane after lane (z and w are read at 0x790876, behind
 * the stores of x and y) */
static void FUN_00790760(Float4 *out, const Float4 &direction, float referenceX, float referenceY,
                         float referenceZ, const Float4A &up) /* derived name */
{
    float x;
    float y;
    float z;
    if (referenceX * direction.x + referenceY * direction.y + referenceZ * direction.z < 0.0f) {
        x = -direction.x;
        y = -direction.y;
        z = -direction.z;
    } else {
        x = direction.x;
        y = direction.y;
        z = direction.z;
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

/* derived name: the point of the way from `from` to `to` that `plane` cuts;
 * where both ends stand on one side of the plane, or the way runs along it, the end
 * nearer to `beside`. The test, the quotient and its bounds are shareOfWay's (0x78fd55 to 0x78fdee);
 * the bounds are clampBetween's, behind which the two ends are read again, as FUN_00758e20 reads its
 * step: each lane's difference is the first factor of its product (0x78fdfd to 0x78fe05);
 * the point is made lane by lane with the first end's w (0x78fdd5 to 0x78fe30) or is one of the two
 * ends whole (0x78fec0 to 0x78fec8), each written straight into the caller's local. FUN_0078ef00 has
 * it once in line, over an edge's own two points; file-local, as its caller is this unit's and the
 * base holds no body of it */
static void pointOfWay(Float4A *cut, const Float4A &plane, const Float4A &beside,
                       const Float4A &from, const Float4A &to)
{
    const float fromSide = from.x * plane.x + from.y * plane.y + from.z * plane.z;
    const float fromOff = fromSide - plane.w;
    if (offPlane(plane.unaligned(), to, plane.w) * fromOff <= 0.0f) {
        const float way = offPlane(plane.unaligned(), to, fromSide);
        if (fabsf(way) > 0.00001f) {
            const float share = clampBetween(-fromOff / way, 0.0f, 1.0f);
            *cut = Float4A((to.x - from.x) * share + from.x, (to.y - from.y) * share + from.y,
                           (to.z - from.z) * share + from.z, from.w);
            return;
        }
    }
    const float fromX = from.x - beside.x;
    const float fromY = from.y - beside.y;
    const float fromZ = from.z - beside.z;
    const float toX = to.x - beside.x;
    const float toY = to.y - beside.y;
    const float toZ = to.z - beside.z;
    *cut = sqrtf(toX * toX + toY * toY + toZ * toZ) >
                   sqrtf(fromX * fromX + fromY * fromY + fromZ * fromZ)
               ? from
               : to;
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
 * of its own, 0x78e728; the lesser of the two as unsigned, 0x78e731). Where the body's +0x1c14 is
 * 7 and no step is left (0x78e73d; the count less one below nothing, 0x78e74a), the walker's
 * elements are asked with a record (0x78e78e to 0x78e834): the member's edge, whether the reference
 * points against the edge's side (the products summed as x with z, then y: 0x78e7ef, 0x78e7f3), the
 * edge's end where it does and its first point where not (one address chosen at 0x78e805 and handed
 * on as well), the walker's id and 0.1. The answer's edge is aimed at from the answer's point
 * (0x78e897) and the steps are that point's share of the edge's own way, from the lower of its two
 * points to the higher (0x78e8da to 0x78e8f4), times the edge's length in the walker's steps
 * (0x78ea47 to 0x78ea68). The walker's edge of the
 * link's support is searched for as slot 17 does (0x78eab3 to 0x78eb0b) and read with no test of
 * the answer (0x78eb42), and the rotation is made from its side, the reference and the member's
 * vector at +0x30 (0x78eb63). The rotation at +0xb0 is this file's VECTOR_W in the body's states
 * 26 and 27 (one test of the state less 26 below 2, 0x78eb72; two qword loads and four dword
 * stores, 0x78eb7a to 0x78eba5), half a turn about the y axis in state 25 (0x78ebb3 to 0x78ebcf) and
 * left as it is in any other. The rotation at +0xc0 is the made rotation turned back (x, y and z
 * negated, w copied: 0x78ebd8 to 0x78ec36) times the start's (0x78ec3c), times the one at +0xb0
 * turned back the same way (0x78ec41 to 0x78ecaa), stored whole (0x78ecbe). */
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
        const PathPoint00b0bbf0 &edge = walker.edges[walker.member1c0.unknown58];
        Float4A point;
        point = walker.member1c0.unknown0.unaligned();
        FUN_0078ecf0(&edge, point);
    }
    const GameObjectExt *component =
        static_cast<const GameObjectExt *>(FUN_0075d110(link100.held8.get()->node, D_5818340, 1));
    name138.release();
    if (component)
        name138 = component->name58;
    /* made ahead of the name's test (its 1.0 is loaded before the compare, 0x78e3e0 and 0x78e3e8)
     * and written over where the name is D_5818344 (0x78e3f0) */
    Float4A reference = rotationUp(start->rotationd0.xyzw);
    if (name138 == D_5818344)
        reference = Float4A(VECTOR_Y);
    /* the walker's edge is read once as an integer (0x78e4b9), widened for the element (0x78e4d5),
     * kept in the frame (0x78e4cf) and read from there for the record (0x78e7a2) */
    const int current = walker.member1c0.unknown58;
    const PathPoint00b0bbf0 &way = walker.edges[current];
    /* taken ahead of the record (0x78e752, 0x78e772), read for the request (0x78e7b1) */
    Array05943280<Element01367690> &elements = walker.elements;
    bool counted = true;
    if (unknown68->unknown1c18 == 25)
        counted = unknown68->unknown678 == 3 && 0.00001f < unknown68->position.y;
    /* the plane through the start's point, as FUN_0078ef00 makes its own (0x78f67b to 0x78f6e6): the
     * point's three lanes are read together (0x78e4fd to 0x78e50f), and so are the side's (0x78e542
     * to 0x78e550) */
    const Float4A plane(way.side.x, way.side.y, way.side.z,
                        way.side.x * start->pointe0.x + way.side.y * start->pointe0.y +
                            way.side.z * start->pointe0.z);
    float share;
    shareOfWay(&share, way.side, plane.w, start->pointe0, walker.member1c0.ends);
    const float length = walker.member1c0.unknown60;
    const float gone = share * length;
    /* the step is read behind the way gone (0x78e69c, 0x78e6a8) */
    const float step = walker.step;
    const float rest = fmodf(gone, step);
    u32 steps = static_cast<u32>(gone / step);
    /* the rest's share of a step is made ahead of the flag's test and held between nothing and
     * all by the engine's clamp, its value and bounds by reference: fmodf's call stands ahead of
     * the test (0x78e6c0, 0x78e6ee) and the product first in the arm (0x78e6f0). It and the steps
     * are two divisions by the step: the compiler makes the one reciprocal of the two (0x78e6db)
     * and each a product with its dividend first (0x78e6e1, 0x78e6f0) */
    const float over = rest / step;
    if (counted) {
        if (fade013e7030::clamp(over, 0.0f, 1.0f) > unknown134)
            ++steps;
    }
    const u32 all = static_cast<u32>(length / step);
    unknown130 = steps < all ? steps : all;
    if (unknown68->unknown1c14 == 7 && static_cast<int>(unknown130 - 1) < 0) {
        Record0136ad80 record;
        /* the record's own type, as FUN_0078ef00 keeps its flag (made at 0x78e7ff, ahead of the
         * second test at 0x78e801) */
        const int against = alongSide(reference, way.side) < 0.0f;
        /* the way's end is aimed at, its address taken ahead of the edge's store (0x78e7ac,
         * 0x78e7e2), and the first point's put over it where the reference points along the
         * side (0x78e805: the end's register is the one written); moved whole (0x78e812) */
        const Float4A *aim = &way.end; /* derived name */
        record.edge = current;
        record.unknown4 = against;
        if (!against)
            aim = &way.position;
        record.target = *aim;
        record.id = walker.id;
        record.unknownc = 0.1f;
        FUN_007a5270(&elements, &record);
        const PathPoint00b0bbf0 &found = walker.edges[record.found];
        /* the point found is copied lane by lane into an aligned local at [rbp-0xb0]
         * (0x78e868, 0x78e881, 0x78e887, 0x78e891), handed on by its address (0x78e84c)
         * and read for the share behind the side's lanes (each product has the point's
         * lane first, 0x78e8e0 to 0x78e8e8) */
        const Float4A point(record.point);
        FUN_0078ecf0(&found, point);
        /* the plane through the point found, made the same way (0x78e8c5 to 0x78e8f8) */
        const Float4A foundPlane(found.side.x, found.side.y, found.side.z,
                                 found.side.x * point.x + found.side.y * point.y +
                                     found.side.z * point.z);
        float part;
        shareOfWay(
            &part, found.side, foundPlane.w, point,
            WayEnds01367690::ordered(found.position, found.end, found.end.y > found.position.y));
        unknown130 = static_cast<u32>(part * found.length / walker.step);
    }
    const int index = walker.indexOfEdge(link100.unknown0, link100.held8);
    const PathPoint00b0bbf0 &edge = walker.edges[index];
    /* taken ahead of the call (0x78eb22), kept over it and the choice, handed on at 0x78ec0c */
    const Float4A &startRotation = start->rotationd0.xyzw;
    Float4 rotation;
    FUN_00790760(&rotation, edge.side, reference.x, reference.y, reference.z,
                 walker.member1c0.unknown30);
    const int state = unknown68->unknown1c18;
    switch (state) {
    case 26:
    case 27:
        unknownb0 = Float4A(VECTOR_W);
        break;
    case 25:
        unknownb0 = rotationY(180.0f).xyzw;
        break;
    }
    /* the operands are made in the calls of their results: the result's slot stands ahead of the
     * inner product's, then the two turned back (0x78ec62, 0x78ebfe, 0x78ec05, 0x78ec69) */
    unknownc0 =
        product(product(Float4A(-rotation.x, -rotation.y, -rotation.z, rotation.w), startRotation),
                Float4A(-unknownb0.x, -unknownb0.y, -unknownb0.z, unknownb0.w));
}

/* FUN_0078ef00: slot 9 of the vtable at 0x16ad548 (the word at 0x16ad590), handed the step in rsi
 * (0x78ef1e). The body's rotation and point at +0xb90 and +0xba0 are this file's VECTOR_W first
 * (0x78ef28 to 0x78ef88: two qword loads of 0x5818330 and four dword stores each, the body read
 * again for the second). Where slot 22 answers (0x78ef92) and the walker holds the edge of the
 * link's support (slot 17's search in line, 0x78efa5 to 0x78f02d: the count's test at 0x78efac,
 * the answer's at 0x78f029), they are the step's rotation and point at +0x80 and +0x90, each one
 * aligned move (0x78f03e to 0x78f05c). The point asked for stands the link's distance off the edge
 * along its side (0x78f064 to 0x78f0c6: each product with the side's lane first, each sum with the
 * product first, the w the edge's own). The step's rotation is copied whole with a float's
 * alignment (0x78f0e4, as slot 17 reads the pose's) and the reference direction is made of the step's as
 * slot 6 makes its own (0x78f0f4 to 0x78f1c1; the squares summed as y with x and z with w,
 * 0x78f16f to 0x78f181). The edge's side times the reference (0x78f1f3 to 0x78f20b)
 * and the step's float at +0x74 (0x78f20f) are read ahead of the matrix made
 * of the step's rotation and point (0x78f224); the record is made behind the choice of the side
 * (0x78f277) and filled in its members' order of use: the edge's index, the side, the point, the
 * walker's id and the float's size (0x78f284 to 0x78f2f5), and the walker's elements are asked
 * with it (0x78f2fd: rdi and rsi alone). The edge found (the record's +0x30) is asked its
 * direction near the point (0x78f358: the walker's edges, the index, the record's +0x50, no
 * mask, the body's float at +0x5694 and the record's float at +0x34), and the rotation is made of
 * the found edge's side, the reference and that direction, into the local that held the step's
 * rotation (0x78f40a, 0x78f42c). Ahead of that call the found edge is read the way its side faces
 * the reference: its two points in that order and the side's lanes, negated where it faces away
 * (0x78f3bd to 0x78f402). The object's rotation at +0xb0 is half a turn about the y axis in the
 * body's state 25 without bit 0 of the held object's +0x14c, else turned by the step's at +0x60
 * (0x78f431 to 0x78f4a8). The place of the joint named at +0xfc (0x78f4d9 to 0x78f5b8; its search in
 * line) has its height taken modulo the walker's step (0x78f61a) and is turned by the edge's
 * rotation after the one at +0xb0 (0x78f659). The start's point's share of the edge's way times its
 * length, with the step's float at +0x74 added and kept on the edge (0x78f65e to 0x78f87e), is the
 * way gone; outside a transition the steps are counted from it as slot 6 counts them, where the
 * edge is another one or the joint's height is within 0.1 of a step (0x78f897 to 0x78f910). The
 * place is that many steps along the way (0x78f918 to 0x78f962); where the transition is entered
 * the joint's offset from it is kept at +0xd0 (0x78f9bf), which fades with the transition's fraction
 * (0x78fa1d to 0x78fa7f), and the body gets the place and the rotation left over the start's
 * (0x78fb45 to 0x78fb81). The member of the step's group is followed (0x78fb89), the hit at +0x70 is
 * made of the edge found, as slot 7 of the class at 0x16ad2f0 makes its own: emptied, then found, at
 * the start's point moved by the body's place (0x78fb98 to 0x78fbd1), with the edge's direction and
 * its support's object, whose kind is taken in line (0x78fbd9 to 0x78fd0c). The link is aimed at the
 * edge found from the point where the plane through the start's point cuts it (0x78fd10 to
 * 0x78feda). Behind the record's end the walker's sides are turned: this file's VECTOR_Y is turned
 * back by the step's rotation (0x78ff20 to 0x78ffb7), the rotation from VECTOR_Y to it
 * (0x78ffbc to 0x78fff3) is put behind the step's (0x78fff8 to 0x79003e), as trackMember
 * (func_00775420.cpp) makes its own, and the sides are handed on with it, the step's point and the
 * body, read again (0x790043 to 0x790059). */
// NONMATCHING: every stretch of the base has its statements; 4,495 bytes of its 4,479, 827 of its 828
// instructions alike with registers masked; not equal: the edges' register (0x78f334, 0x78f44d to
// 0x78f4bb)
void Object016ad548::slot9(const Start00774760 *step)
{
    unknown68->rotation.xyzw = Float4A(VECTOR_W);
    unknown68->position = Float4A(VECTOR_W);
    if (!slot22())
        return;
    /* the step's members that are handed on by address, and the held object, are taken ahead of the
     * search (0x78efb4, 0x78efbb, 0x78efc2, 0x78efc6) and read behind it (0x78f224, 0x78ffff and
     * 0x790048 the first two) */
    const Float4A &stepRotation = step->rotationd0.xyzw;
    const Float4A &stepPoint = step->pointe0;
    const Float4A &stepTurn = step->rotation60;
    const Held00773d80 *held = step->unknown58;
    Object01367690 &walker = unknown68->walker53c0;
    /* taken ahead of the search too (0x78efe4), read behind it (0x78f298) */
    Array05943280<Element01367690> &elements = walker.elements;
    const int index = walker.indexOfEdge(link100.unknown0, link100.held8);
    if (index == -1)
        return;
    unknown68->rotation.xyzw = step->rotation80;
    unknown68->position = step->point90;
    const PathPoint00b0bbf0 &edge = walker.edges[index];
    const float distance = link100.distance;
    /* made in the record's scope (0x78f224) and not given back with it: the record's slot, the point's
     * and the joint's are taken again behind its end (0x78ff2f, 0x790006, 0x79000d), this one's
     * (0x78f1d1) is not; the two functions that ask the edge with a request hold theirs ahead of its
     * scope too (leaf_007540e0.cpp, leaf_007563b0.cpp) */
    Matrix01343890 matrix;
    /* the record and the point have a scope of their own: the base gives the record's values back at
     * 0x78fedf to 0x78ff1b, ahead of the next statement at 0x78ff20, which has its local in the
     * record's slot (0x78ff2f), and the last product is made in the point's (0x790006); no branch
     * from the point's making (0x78f087) on goes past that end, and the exits ahead of it (0x78ef9a,
     * 0x78efae, 0x78f02d) go behind the last statement (0x79005e) */
    {
        /* one local for the point asked for and, at the end, the cut's (0x78f0ae to 0x78f0c6,
         * 0x78fe18 to 0x78fed0: the same slot); the three products are made first (0x78f087 to
         * 0x78f08f), then the four lanes ahead of the first store (0x78f093 to 0x78f0a4): the
         * edge's position moved along its side, its w kept as an integer */
        Float4A point(edge.position + Vector0077bac0(distance * edge.side.x, distance * edge.side.y,
                                                     distance * edge.side.z));
        Float4A rotation(step->rotationd0.xyzw.unaligned());
        /* the step's up axis is made ahead of the name's test, as slot 6 makes its own (its 1.0 is
         * loaded at 0x78f036, the test is at 0x78f0fc), of a copy of the rotation, whose lanes are
         * integers up to the first product (0x78f12b to 0x78f15b), and written over where the name is
         * D_5818344 (0x78f104, 0x78f10b) */
        Float4A reference = rotationUp(rotation.unaligned());
        if (name138 == D_5818344)
            reference = Float4A(VECTOR_Y);
        /* the reference is handed on by its address: its three lanes are integers up to here
         * (0x78f1b9 to 0x78f1cd) and read ahead of the first product (0x78f1f3) */
        const float along = alongSide(reference, edge.side);
        const float side = step->unknown74;
        FUN_01343890(&matrix, stepRotation, stepPoint);
        /* both tests are of the side below nothing: the first compares nothing with the side
         * (0x78f235, jbe), the second, in the arm of its own sign, the side with nothing (0x78f246,
         * jae); the product there by the complement of the other arm's test (0x78f250, 0x78f265) */
        int against = 0;
        if (!(side < 0.0f))
            against = along >= 0.0f;
        else if (!(side >= 0.0f))
            against = !(along >= 0.0f);
        Record0136ad80 record;
        record.edge = index;
        record.unknown4 = against;
        record.target = Float4A(point);
        record.id = walker.id;
        record.unknownc = fabsf(step->unknown74);
        FUN_007a5270(&elements, &record);
        /* read once (0x78f302) and kept over the calls (0x78f326) for the test at 0x78f8a9 */
        const int foundIndex = record.found;
        const PathPoint00b0bbf0 &found = walker.edges[foundIndex];
        Float4A up;
        FUN_007a5d90(&up.x, walker.edges, foundIndex, record.unknown50, 0, walker.edgeReach,
                     record.unknown34);
        const bool rising = alongSide(reference, found.side) >= 0.0f;
        /* the first end is chosen and copied (0x78f3c5, 0x78f3c9) ahead of the second's choice
         * (0x78f3d0, 0x78f3dc): one after the other, where slot 6 chooses both first (0x78e8f0) */
        WayEnds01367690 ends;
        ends.from = (rising ? found.position : found.end).unaligned();
        ends.to = (rising ? found.end : found.position).unaligned();
        /* the side's three lanes alone are read (0x78f35d, 0x78f36c, 0x78f37b) */
        Vector0077bac0 way(found.side.x, found.side.y, found.side.z);
        if (!rising) {
            way.x = -way.x;
            way.y = -way.y;
            way.z = -way.z;
        }
        FUN_00790760(&rotation.unaligned(), found.side, reference.x, reference.y, reference.z, up);
        /* the object's rotation is taken behind the condition, on each way to the choice (0x78f44d,
         * 0x78f486), stored once (0x78f4a8) and kept in a register for the products (0x78f5de) */
        const bool half = unknown68->unknown1c18 == 25 && !(held->unknown14c & 1);
        Float4A &own = unknownb0;
        if (half)
            own = rotationY(180.0f).xyzw;
        else
            rotateBy(own, stepTurn); /* its product in the frame's first free slot (0x78f48e) */
        /* read ahead of the joint's search (0x78f4c6), used behind it (0x78f5aa) */
        const Entry00c14000 *transforms = step->transforms;
        const s16 joint = step->skeleton.jointIndex(namefc);
        /* read whole once (0x78f5aa) into the point (0x78f5b8), whose height is the value read there,
         * kept over the products (0x78f5b0, 0x78f5f7, 0x78f608) */
        Float4A foot(transforms[joint].transform.position.unaligned());
        const Float4A left = FUN_0136b280();
        /* the operand is made in the call of the result: its slot stands behind the result's
         * (0x78f5c5 and 0x78f5e5; so at 0x78f61f and 0x78f648, 0x78fa45 and 0x78fa4c) */
        const Float4A facing = product(product(rotation, left), own);
        const float stride = walker.step;
        const float height = fmodf(foot.y, stride);
        foot.y = height;
        Float4A offset;
        FUN_01343bb0(&offset, foot, product(rotation, own));
        /* the plane through the start's point: made here (0x78f67b to 0x78f6e6), its four floats kept
         * over the calls (0x78f6b2, 0x78f6ba, 0x78f6de, 0x78f706) for the cut at the end (0x78fd1e,
         * 0x78fd2d, 0x78fd3c, 0x78fd69) */
        const Float4A plane(found.side.x, found.side.y, found.side.z,
                            found.side.x * step->pointe0.x + found.side.y * step->pointe0.y +
                                found.side.z * step->pointe0.z);
        float share;
        shareOfWay(&share, found.side, plane.w, step->pointe0, ends);
        const float gone = clampBetween(found.length * share + step->unknown74, 0.0f, found.length);
        const float rest = fmodf(gone, stride);
        /* how far the joint stands from a step, either way (0x78f8b6): the steps are counted again on
         * another edge (0x78f8a9) or with the joint near a step (0x78f8be) */
        const float off = fabsf(height); /* derived name */
        if (!IsTransitioning && (foundIndex != index || off < 0.1f)) {
            /* the rest's share of a step is made first (0x78f8e0), the way gone's behind it
             * (0x78f8e4), its cast last (0x78f903) */
            const float over = clampBetween(rest / stride, 0.0f, 1.0f);
            u32 steps = static_cast<u32>(gone / stride);
            if (over > unknown134)
                ++steps;
            unknown130 = steps;
        }
        const float moved = static_cast<float>(unknown130) * stride;
        const Float4A place(ends.from + moved * way);
        if (IsTransitEnter) {
            /* the joint's offset is read whole (0x78f97a to 0x78f98a), the place taken off it and the
             * start's point added, its w kept (0x78f992 to 0x78f9b7), lane by lane: y is finished
             * (0x78f9a2) ahead of z's first step (0x78f9aa) */
            const Vector0077bac0 reach(offset);                      /* derived name */
            const Float4A apart(reach.x - place.x + step->pointe0.x, /* derived name */
                                reach.y - place.y + step->pointe0.y,
                                reach.z - place.z + step->pointe0.z, step->pointe0.w);
            unknownd0 = Float4(apart.x, apart.y, apart.z, apart.w);
        }
        const Vector0077bac0 start(unknownd0.x, unknownd0.y, unknownd0.z);
        /* the fade's three lanes are read (0x78f9e7 to 0x78f9fb) ahead of the offset's (0x78fa05 to
         * 0x78fa15), which are read again on the way that does not enter; this file's w axis is read
         * whole (0x78fa1d, 0x78fa2f, 0x78fa37: each lane in a register of its own) and the fade is
         * made of it lane by lane (0x78fa5a to 0x78fa62 x's, whose register y's first step takes at
         * 0x78fa66); the place is added first (0x78fa76 to 0x78fa8d), its w kept, then the offset
         * taken off (0x78fa83 to 0x78faa6). The transition's fraction is read once (0x78fa25), ahead
         * of the axis: it is the second factor of each product (0x78fa5e, 0x78fa6e, 0x78fa72) */
        const float fraction = unknown84;              /* derived name */
        const Vector0077bac0 still(VECTOR_W.floats()); /* derived name */
        const Vector0077bac0 faded((still.x - start.x) * fraction + start.x,
                                   (still.y - start.y) * fraction + start.y,
                                   (still.z - start.z) * fraction + start.z);
        const Float4A reached = faded + place;
        const Float4A goal(reached.x - offset.x, reached.y - offset.y, reached.z - offset.z,
                           reached.w);
        /* made ahead of the product (0x78fa9e, 0x78fabb, 0x78fad3), kept over its call (0x78facb,
         * 0x78fae3, 0x78faf7) and stored behind it (0x78fb45 to 0x78fb6d) */
        const Float4A position(goal.x - step->pointe0.x, goal.y - step->pointe0.y,
                               goal.z - step->pointe0.z, goal.w);
        const Float4A leftOver = /* derived name */
            product(Float4A(-step->rotationd0.xyzw.x, -step->rotationd0.xyzw.y,
                            -step->rotationd0.xyzw.z, step->rotationd0.xyzw.w),
                    facing);
        unknown68->position = position;
        unknown68->rotation.xyzw = leftOver;
        trackMember(step);
        const Float4A at(unknown68->position.x + step->pointe0.x,
                         unknown68->position.y + step->pointe0.y,
                         unknown68->position.z + step->pointe0.z, step->pointe0.w);
        unknown70->hit.reset();
        unknown70->hit.found = 1;
        unknown70->hit.point = at;
        unknown70->hit.unknown40 = found.direction;
        unknown70->hit.object = found.support.object.get();
        unknown70->hit.setKind();
        pointOfWay(&point, plane, goal, found.position, found.end);
        FUN_0078ecf0(&found, point);
    }
    Float4A turned;
    FUN_01343bb0(&turned, Float4A(VECTOR_Y),
                 Float4A(-step->rotationd0.xyzw.x, -step->rotationd0.xyzw.y,
                         -step->rotationd0.xyzw.z, step->rotationd0.xyzw.w));
    const Float4A lean(Object0020d4b0(VECTOR_Y.floats(), turned).rotation.xyzw);
    Float4A product;
    FUN_013439c0(&product, &stepRotation, &lean);
    FUN_00774fd0(&unknown68->walker53c0.sides30, product, stepPoint, unknown68);
}
