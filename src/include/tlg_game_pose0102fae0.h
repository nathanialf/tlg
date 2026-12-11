/* src/include/tlg_game_pose0102fae0.h: the poses FUN_0102fae0 and its copy
 * FUN_012801d0 read (their callers FUN_01027740 and FUN_01277e50 are the
 * same 17,298 bytes in two files). Every name here is derived. */
#ifndef TLG_GAME_POSE0102FAE0_H
#define TLG_GAME_POSE0102FAE0_H

#include "tlg_game_array.h"
#include "tlg_game_rotation.h"
#include "tlg_math.h"

/* derived names: a joint of a pose: its position, then its rotation (32
 * bytes, the rotations read at +0x10, +0x30, +0x50 and +0x70) */
struct Joint0102fae0 { /* derived name */
    Float4A position;  /* +0x0 */
    Float4A rotation;  /* +0x10 */
};

/* derived names: the node the owner points to at +0x60, as far as its
 * rotation at +0x30 */
struct Node0102fae0 { /* derived name */
    u8 unknown0[0x30];
    Float4A rotation; /* +0x30 */
};

/* derived names: the owner FUN_0102fae0 reads: the node at +0x60 and its
 * poses, arrays of joints from +0x78 (0x18 bytes apart) */
struct Object0102fae0 { /* derived name */
    u8 unknown0[0x60];
    Node0102fae0 *root; /* +0x60 */
    u8 unknown68[0x10];
    Array05943280<Joint0102fae0> poses[1]; /* +0x78 */
};

static inline Float4A conjugate(const Float4A &q) /* derived name */
{
    return Float4A(-q.x, -q.y, -q.z, q.w);
}

#endif
