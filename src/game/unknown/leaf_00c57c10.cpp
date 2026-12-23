/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_transform00c587f0.h"
#include "tlg_math.h"

/* derived name: the node this one is placed under: the node its name at
 * +0x228 names (of the node's type, D_5939080) when it has one, else its
 * parent when bit 1 of +0x24 is clear; null when there is none (0xc581e0 to
 * 0xc58288, the same head in the five functions here). This unit saw the
 * type's walk in line: the lookup's nulls and the walk's two hits meet in
 * one test (0xc58285), and only the null of bit 1 goes past it (0xc58277) */
static inline Object016b85e0 *placedUnder(const Object016b85e0 *node) /* derived name */
{
    if (node->unknown228.index != 0)
        return findNamedInLine<Object016b85e0>(node->unknown228, D_5939080);
    if (!(node->unknown24 & 2))
        return node->parent;
    return 0;
}

/* derived name: a point taken through a matrix: its rows by the point's x, y
 * and z and the translation added, w 1 (0xc57e0e to 0xc57eb1 and 0xc5867d to
 * 0xc58726, the same instructions) */
static inline Float4A pointThrough(const Matrix01343890 &matrix, const Float4A &point)
{
    const Float4A *m = matrix.rows;
    return Float4A(point.x * m[0].x + point.y * m[1].x + point.z * m[2].x + m[3].x,
                   point.x * m[0].y + point.y * m[1].y + point.z * m[2].y + m[3].y,
                   point.x * m[0].z + point.y * m[1].z + point.z * m[2].z + m[3].z, 1.0f);
}

/* the node's position (+0xf0) set relative to the node it is placed under:
 * that node brought up to date under the world's reader lock, then, under
 * its spin lock (+0x2c, 0xc57d4b), the point given taken through its
 * transform (+0xb0); with no such node the position is the point given
 * (`vmovaps` at 0xc57eca). The node is marked changed (bit 0 of +0x20,
 * 0xc57ed6) */
void FUN_00c57c10(Object016b85e0 *node, const Float4A *point)
{
    if (Object016b85e0 *under = placedUnder(node)) {
        updateTransform(under);
        under->lock2c.lock();
        node->position = pointThrough(under->worldMatrix, *point);
        under->lock2c.unlock();
    } else {
        node->position = *point;
    }
    node->flags |= 1;
}

/* the node's rotation (+0x110) set relative to the node it is placed
 * under: that node brought up to date under the world's reader lock, then,
 * under its spin lock (+0x2c, 0xc5803c), the rotation given turned back by
 * that node's (+0x140): the product (FUN_013439c0) of its conjugate (x, y
 * and z negated, `vxorps` at 0xc58125) and the rotation given; with no such
 * node the rotation is the one given (`vmovaps` at 0xc5817e). The node is
 * marked changed (bit 0 of +0x20, 0xc5818b) */
void FUN_00c57f00(Object016b85e0 *node, const Float4A *rotation)
{
    if (Object016b85e0 *under = placedUnder(node)) {
        updateTransform(under);
        under->lock2c.lock();
        const Float4A &turn = under->unknown140.xyzw;
        node->rotation.xyzw = product(Float4A(-turn.x, -turn.y, -turn.z, turn.w), *rotation);
        under->lock2c.unlock();
    } else {
        node->rotation.xyzw = *rotation;
    }
    node->flags |= 1;
}

/* the node's scale (+0x100) set relative to the node it is placed under:
 * that node brought up to date under the world's reader lock, then, under
 * its spin lock (+0x2c, 0xc582fb), the scale given divided by its world
 * scale (+0x130) in x, y and z, w as given; with no such node the scale is
 * the one given (`vmovaps` at 0xc58419). The node is marked changed (bit 0
 * of +0x20, 0xc58425) */
void FUN_00c581c0(Object016b85e0 *node, const Float4A *scale)
{
    if (Object016b85e0 *under = placedUnder(node)) {
        updateTransform(under);
        under->lock2c.lock();
        node->scale = Float4A(scale->x / under->worldScale.x, scale->y / under->worldScale.y,
                              scale->z / under->worldScale.z, scale->w);
        under->lock2c.unlock();
    } else {
        node->scale = *scale;
    }
    node->flags |= 1;
}

/* the node's rotation and position set together relative to the node it is
 * placed under, as FUN_00c57f00 and FUN_00c57c10 set each: both under one
 * hold of that node's spin lock (+0x2c, 0xc585a3), the position first
 * (0xc58703), then the rotation (0xc58791); with no such node both are the
 * ones given (0xc587a1). The node is marked changed (bit 0 of +0x20,
 * 0xc587bd) */
void FUN_00c58450(Object016b85e0 *node, const Float4A &rotation, const Float4A &position)
{
    if (Object016b85e0 *under = placedUnder(node)) {
        updateTransform(under);
        under->lock2c.lock();
        node->position = pointThrough(under->worldMatrix, position);
        const Float4A &turn = under->unknown140.xyzw;
        node->rotation.xyzw = product(Float4A(-turn.x, -turn.y, -turn.z, turn.w), rotation);
        under->lock2c.unlock();
    } else {
        node->position = position;
        node->rotation.xyzw = rotation;
    }
    node->flags |= 1;
}

/* the node's position, rotation and scale set from a transform given
 * relative to the node it is placed under: that node brought up to date
 * under the world's reader lock, then, under its spin lock (+0x2c,
 * 0xc5893e), the transform given carried through that node's own (+0xb0);
 * with no such node the transform is the one given (0xc58e70). The node is
 * marked changed (bit 0 of +0x20, 0xc58fd4), and its slot 7 run when the
 * last argument is not 0 (0xc58fea) */
void FUN_00c587f0(Object016b85e0 *node, const Matrix01343890 *transform, int flags)
{
    if (Object016b85e0 *under = placedUnder(node)) {
        updateTransform(under);
        Matrix01343890 placed;
        under->lock2c.lock();
        placed = *transform * under->worldMatrix;
        under->lock2c.unlock();
        setTransform(node, placed);
    } else {
        setTransform(node, *transform);
    }
    node->flags |= 1;
    if (flags)
        node->FUN_00c59010();
}
