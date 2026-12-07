/* src/include/tlg_game_transform00c587f0.h: a scene node's transform and
 * the functions that bring it up to date and set it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRANSFORM00C587F0_H
#define TLG_GAME_TRANSFORM00C587F0_H

#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived name: a node's 4x4 transform, four rows of four floats (+0x70 of
 * Object016b85e0, read by FUN_0082abe0 as one: its copy is two 32-byte
 * moves, `vmovups ymm0, [r12+0x70]` and `[r12+0x90]` at 0x82b1c1) */
struct Matrix0082abe0 { /* derived name */
    float m[4][4];
};

/* the node's transform at +0x70 (Object016b85e0's header names only its
 * first row there) */
inline const Matrix0082abe0 &localTransform(const Object016b85e0 *node) /* derived name */
{
    return *reinterpret_cast<const Matrix0082abe0 *>(&node->unknown70);
}

/* derived names: the node and its parents brought up to date
 * (leaf_00c59ef0.cpp) */
void FUN_00c59ef0(Object016b85e0 *node);
/* derived name: the node's transform set from the one given (flags 0 from
 * FUN_0082abe0, 1 from FUN_008d9380); not traced */
void FUN_00c587f0(Object016b85e0 *node, const Matrix0082abe0 *transform, int flags);
/* derived name: the node's scale at +0x130 set (FUN_008d9380 sets ones,
 * then puts the old one back); not traced */
void FUN_00c581c0(Object016b85e0 *node, const Float4A *scale);

/* the node and its parents brought up to date (FUN_00c59ef0) under the
 * world's reader lock (as leaf_00e6d420.cpp's) */
static inline void updateTransform(Object016b85e0 *node) /* derived name */
{
    D_5938c40->world->lockRead();
    FUN_00c59ef0(node);
    D_5938c40->world->unlockRead();
}

#endif
