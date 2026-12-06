/* src/include/tlg_game_object01347c00.h: the context a runner's nodes are
 * stepped with (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01347C00_H
#define TLG_GAME_OBJECT01347C00_H

#include "tlg_types.h"
#include "tlg_simd.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* a point of three floats and a w (stored lane by lane, 0x857c98) */
struct Point01347c00 { /* derived name */

    Point01347c00() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

    Point01347c00(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    float x, y, z, w;
};

/* a direction, four lanes in one register, copied whole (an aggregate
 * copy: `vmovaps` in and out, its lanes read again from the source after
 * it, 0x857cac to 0x857cdc) */
struct Vector01347c00 { /* derived name */

    Vector01347c00() : v(_mm_setzero_ps()) {}

    Vec4 v;
};

/* derived names: the context: counted references at +0x0 (the object every
 * child is run on, its pointer handed to them), +0x8, +0x40 and +0x48, a
 * point at +0x10, a direction at +0x20 and its length at +0x30, the group
 * of nodes to step at +0x34 (FUN_0086b4d0), an array of counted references
 * with its lock at +0x88. Its constructor is inline: FUN_00857b20 makes one
 * on its stack (every field cleared, -1 at +0x58, the heap's index at
 * +0x98, 0x857bdb to 0x857c79); its destructor is out of line
 * (leaf_01347c00.cpp: the references dropped, the last declared first, the
 * array's destructor 0x134f620). The other fields are not traced. */
struct Object01347c00 { /* derived name */

    Object01347c00()
        : length(0.0f), group(0), unknown38(0), unknown50(0), unknown58(-1), unknown5c(0),
          unknown60(0), unknown68(0), unknown70(0), unknown7c(0), unknown80(0), unknowna0(0),
          unknowna8(0)
    {
    }

    ~Object01347c00();

    Ref00503fb0<Object016b9108> unknown0;                 /* +0x0 */
    Ref00503fb0<Object016b9108> unknown8;                 /* +0x8 */
    Point01347c00 point;                                  /* +0x10 */
    Vector01347c00 direction;                             /* +0x20 */
    float length;                                         /* +0x30 */
    int group;                                            /* +0x34 */
    int unknown38;                                        /* +0x38 */
    Ref00503fb0<Object016b9108> unknown40;                /* +0x40 */
    Ref00503fb0<Object016b9108> unknown48;                /* +0x48 */
    void *unknown50;                                      /* +0x50 */
    int unknown58;                                        /* +0x58 */
    int unknown5c;                                        /* +0x5c */
    int unknown60;                                        /* +0x60 */
    void *unknown68;                                      /* +0x68 */
    void *unknown70;                                      /* +0x70 */
    int unknown78;                                        /* +0x78: not set by the constructor */
    int unknown7c;                                        /* +0x7c */
    int unknown80;                                        /* +0x80 */
    int unknown84;                                        /* +0x84: not set by the constructor */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown88; /* +0x88 */
    int unknowna0;                                        /* +0xa0 */
    void *unknowna8;                                      /* +0xa8 */
};

#endif
