/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collection00214e10.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c70d0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotation.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_math.h"

/* derived name: the node's rotation and position set relative to the node it is placed under
 * (leaf_00c57c10.cpp) */
void FUN_00c58450(Object016b85e0 *node, const Float4A &rotation, const Float4A &position);

/* derived name: a rotation turned back: x, y and z negated */
static inline Float4A conjugate(const Float4A &q)
{
    return Float4A(-q.x, -q.y, -q.z, q.w);
}

/* derived name: the matrix of two axes: they are its second and third rows, their cross the first, the w
 * axis the fourth. The same instructions stand in FUN_00215b90 (0x215d0b to 0x215d97), FUN_00216780
 * (0x216836 to 0x2168c4) and FUN_00742080 (0x74a365 to 0x74a43b): the caller's matrix is stored from its
 * first row to its last, a copy of the finished one */
static inline Matrix01343890 matrixOfAxes(const Vec4 &y, const Vec4 &z)
{
    Matrix01343890 result;
    result.rows[1].set(lane(y, 0), lane(y, 1), lane(y, 2), lane(y, 3));
    result.rows[2].set(lane(z, 0), lane(z, 1), lane(z, 2), lane(z, 3));
    const Float4A &a = result.rows[1];
    const Float4A &b = result.rows[2];
    result.rows[0] =
        Float4A(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x, 0.0f);
    result.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    return result;
}

/* derived names: the collection's frame placed: nothing while its kind (+0x8) is 0. The rotation and the
 * position kept at +0x10 and again at +0x2a0, and the node (+0x38) brought up to date. A collection of
 * kind 2 draws records: its node is put back to no rotation and to the origin, and the frame at +0x40 is the
 * one given relative to the first record's: a record holds a place and two axes (+0x10, +0x20), whose cross
 * (0x215d3a to 0x215d70) is the third, the first row of the matrix its rotation is made from. Kinds 1 and 3
 * place the node and the frame at +0x40 is the node's. Then the node's slot 7. */
void Object00214e10::FUN_00215b90(const Float4A &rotation, const Float4A &position)
{
    if (unknown8 == 0)
        return;
    frame10.rotation = rotation;
    frame10.position = position;
    frame2a0 = frame10;
    updateTransform(node38.get());
    switch (unknown8) {
    case 1:
    case 3:
        FUN_00c58450(node38.get(), rotation, position);
        frame40.rotation = node38.get()->rotation.xyzw;
        frame40.position = node38.get()->position;
        break;
    case 2: {
        node38.get()->setRotation(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        node38.get()->setPosition(Float4A(0.0f, 0.0f, 0.0f, 1.0f));
        const Record00217500 &record = held120->records30.at(0);
        const Vec4 &origin = record.unknown0.quad;
        Matrix01343890 matrix;
        matrix = matrixOfAxes(record.unknown10.quad, record.unknown20.quad);
        Quaternion turn;
        FUN_013435f0(&turn, &matrix);
        frame40.rotation = product(conjugate(turn.xyzw), rotation);
        frame40.position =
            turnedPoint(Float4A(position.x - lane(origin, 0), position.y - lane(origin, 1),
                                position.z - lane(origin, 2), position.w),
                        conjugate(turn.xyzw));
        break;
    }
    }
    node38.get()->FUN_00c59010();
}
