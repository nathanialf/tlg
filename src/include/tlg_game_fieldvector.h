/* src/include/tlg_game_fieldvector.h: the four-float value the type
 * registrations record as kind 7 (game region; docs/TARGETS.md). Every name
 * here is derived: the executable is stripped and no string names it. */
#ifndef TLG_GAME_FIELDVECTOR_H
#define TLG_GAME_FIELDVECTOR_H

#include "tlg_math.h"

/* derived name: four floats held as an array in a 16-byte aligned value.
 * The registrations' field records of kind 7 put every such member at a
 * 16-byte aligned offset (678 of 678 records, round 2050C's kind7.tsv), the
 * class padded to reach it ("slideRotation" at +0xc0 after the base's tail
 * at +0xbc, FUN_00b81030; the object 0xe0 bytes, `mov edi, 0xe0` at
 * 0xb80e68). Its lanes are written through the array, at a float's
 * alignment: the four values merge into one unaligned store where Float4A's
 * named lanes give an aligned one (`vmovups` of +0xc0 at 0xb80ff0, of a
 * follower's speed at 0x61ad2d and 0x61ad6f; the same of a box's +0xd0 at
 * 0xcf848e and of +0x120 at 0x2dbbda). A whole value assigned is copied
 * aligned: the same members are stored `vmovaps` by a reset (0x61bdda,
 * 0x2dbef6). */
struct alignas(16) FieldVector { /* derived name */

    FieldVector() {}

    FieldVector(float x, float y, float z, float w)
    {
        v[0] = x;
        v[1] = y;
        v[2] = z;
        v[3] = w;
    }

    /* from the engine's vector, lane by lane: FUN_013b0f00 hands a measured
     * Float4A to the box's "halfSize" (tlg_game_physicsshape.h) */
    FieldVector(const Float4A &o)
    {
        v[0] = o.x;
        v[1] = o.y;
        v[2] = o.z;
        v[3] = o.w;
    }

    float v[4];
};

#endif
