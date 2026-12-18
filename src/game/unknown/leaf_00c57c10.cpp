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
 * 0xc58288, the same head in FUN_00c57c10 and FUN_00c57f00) */
static inline Object016b85e0 *placedUnder(const Object016b85e0 *node) /* derived name */
{
    if (node->unknown228.index != 0)
        return findNamed<Object016b85e0>(node->unknown228, D_5939080);
    if (!(node->unknown24 & 2))
        return node->parent;
    return 0;
}

/* the node's rotation (+0x110) set relative to the node it is placed
 * under: that node brought up to date under the world's reader lock, then,
 * under its spin lock (+0x2c, 0xc5803c), the rotation given turned back by
 * that node's (+0x140): the product (FUN_013439c0) of its conjugate (x, y
 * and z negated, `vxorps` at 0xc58125) and the rotation given; with no such
 * node the rotation is the one given (`vmovaps` at 0xc5817e). The node is
 * marked changed (bit 0 of +0x20, 0xc5818b) */
// NONMATCHING: 709 bytes against 689 (round 2038S, mini with func_00503fb0.cpp; 3 compiles): every statement
// the base's; the head's nulls (no type, no record, a thread that may not use it) are threaded here straight to
// the else arm, where the base gives each a zero (`xor ebx, ebx` before its test) into one shared `test rbx, rbx`
// (0xc57fc6) and threads only the zero of bit 1 of +0x24 (0xc57fbc); the stack guard's address is then held in r13
// here where the base reloads it in rdx (0xc57f71, 0xc58167). Measured: findNamed<Object016b9108> with a
// static_cast and an out-of-line lookup in another unit (link-inlined) both still thread (see FUN_00c581c0)
void FUN_00c57f00(Object016b85e0 *node, const Float4A *rotation)
{
    if (Object016b85e0 *under = placedUnder(node)) {
        updateTransform(under);
        under->lock2c.lock();
        const Float4A &turn = under->unknown140;
        node->rotation = product(Float4A(-turn.x, -turn.y, -turn.z, turn.w), *rotation);
        under->lock2c.unlock();
    } else {
        node->rotation = *rotation;
    }
    node->flags |= 1;
}

/* the node's scale (+0x100) set relative to the node it is placed under:
 * that node brought up to date under the world's reader lock, then, under
 * its spin lock (+0x2c, 0xc582fb), the scale given divided by its world
 * scale (+0x130) in x, y and z, w as given; with no such node the scale is
 * the one given (`vmovaps` at 0xc58419). The node is marked changed (bit 0
 * of +0x20, 0xc58425) */
// NONMATCHING: 638 bytes against 648 (round 2038S, minis with func_00503fb0.cpp; 4 compiles): every statement
// the base's; the head's nulls threaded here (as FUN_00c57f00's), and the allocation then keeps the node in r15
// for the whole function and makes the lock's 1 again at each exchange, where the base spills the node and the
// scale before the world's lock (0xc58295) and holds the 1 in r15d across the wait (0xc582f3, 0xc583a2;
// removeChild's class). Measured: findNamed<Object016b9108> with a static_cast (the walk changes, the nulls still
// threaded); the lookup out of line in leaf_00c55320.cpp, inlined by the mini's link (unchanged, taken back).
// Lead: a form whose lookup result reaches the node test through a block of its own (a phi the test does not
// read directly), as the base's shared test after the walk's own joins shows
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
