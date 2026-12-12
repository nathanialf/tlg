/* src/include/tlg_game_chain010efa90.h: the chain of segments FUN_010efa90
 * measures and FUN_013e7a70 poses, and the curves FUN_01445ff0 fits to its
 * poses. Every name here is derived. */
#ifndef TLG_GAME_CHAIN010EFA90_H
#define TLG_GAME_CHAIN010EFA90_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a 32-byte pose, a position then a rotation (FUN_013e7a70
 * copies one whole and rotates by its second half) */
struct Pose010efa90 { /* derived name */
    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10 */
};

/* derived name: a list of poses, its first pose first (24 bytes) */
struct PoseList010efa90 { /* derived name */
    Pose010efa90 *first;  /* +0x0 */
    u8 unknown8[0x10];
};

/* derived names: a 384-byte segment record: its rest pose at +0x50, a
 * rotation at +0x70 and its length at +0x94 */
struct Segment01431450 { /* derived name */
    u8 unknown0[0x50];
    Pose010efa90 rest; /* +0x50 */
    Float4A rotation;  /* +0x70 */
    u8 unknown80[0x14];
    float length; /* +0x94 */
    u8 unknown98[0xe8];
};

struct Segments01431450 {   /* derived name */
    Segment01431450 *first; /* +0x0 */
};

/* derived names: an 80-byte curve over the chain's poses (FUN_01445ff0
 * writes one): a cubic's four points from the first pose to the seventh, then
 * the seventh pose's rotation */
struct Curve01445ff0 {   /* derived name */
    Float4A start;       /* +0x0 */
    Float4A control1;    /* +0x10 */
    Float4A control2;    /* +0x20 */
    Float4A end;         /* +0x30 */
    Float4A endRotation; /* +0x40 */
};

/* derived names: a chain of segments: each list's first position is a
 * segment's offset, measured into +0x80; FUN_013e7a70 poses the chain from the
 * root at +0x60; then the first seven lengths against their rest lengths */
struct Chain010efa90 { /* derived name */

    void measure(int segment) /* derived name */
    {
        const Float4A &offset = lists[segment].first->position;
        lengths[segment] = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    }

    /* derived name: each of the first seven lengths over its rest length,
     * and the whole after the first over its rest (1 where a rest is zero) */
    void updateStretches() /* derived name */
    {
        total = 0.0f;
        for (int i = 0; i < 7; ++i) {
            total += lengths[i];
            stretches[i] = restLengths[i] < 1e-10f ? 1.0f : lengths[i] / restLengths[i];
        }
        total -= lengths[0];
        stretch = restTotal < 1e-10f ? 1.0f : total / restTotal;
    }

    u8 unknown0[0x28];
    PoseList010efa90 *lists; /* +0x28 */
    u8 unknown30[0x10];
    Pose010efa90 *restPoses; /* +0x40 */
    u8 unknown48[0x18];
    Pose010efa90 root; /* +0x60 */
    float *lengths;    /* +0x80 */
    u8 unknown88[0x10];
    u32 count;     /* +0x98 */
    float total;   /* +0x9c: the lengths after the first */
    float stretch; /* +0xa0: total over restTotal */
    u8 unknowna4[0x4];
    Curve01445ff0 *curves; /* +0xa8 */
    u8 unknownb0[0x18];
    float *restLengths; /* +0xc8 */
    u8 unknownd0[0x10];
    float restTotal; /* +0xe0 */
    u8 unknowne4[0x1c];
    float *stretches; /* +0x100 */
    u8 unknown108[0xa0];
    Segments01431450 segments; /* +0x1a8 */
};

#endif
