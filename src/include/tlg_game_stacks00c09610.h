/* src/include/tlg_game_stacks00c09610.h: the machine the calls FUN_00c0bc10,
 * FUN_00c0bcb0 and FUN_00c0e720 append are run on (the first argument of a
 * CallFunction583950 there): six stacks of sixteen, each with the index of
 * its top (-1 when empty) after the last, at +0x610 to +0x624. A push past
 * the sixteenth is dropped; a pop reads the top before it lowers the index
 * (`mov rax, [rbx+rdx*8+0x188]` above the store of +0x614 in FUN_00c09610)
 * and of an empty stack gives null, zeros or the identity rotation. Every name here is derived. */
#ifndef TLG_GAME_STACKS00C09610_H
#define TLG_GAME_STACKS00C09610_H

#include "tlg_game_transform00c14000.h"
#include "tlg_math.h"
#include "tlg_types.h"

class Object016b85e0; /* tlg_game_object016b85e0.h */
class Owner05943280;  /* tlg_game_block.h */
struct Body0059d4e0;  /* tlg_game_mover0059d4e0.h */

/* derived names: an object of the first stack: a block of the game's heaps
 * (released through FUN_00ebf3f0): a count and as many entries, the first in
 * the block's own 0x50 bytes (FUN_0059cc80 copies `(count - 1) * 64 + 0x50`
 * bytes) */
struct Transform00c09610 {
    int unknown0;             /* +0x0: the count (FUN_013cd810) */
    Entry00c14000 entries[1]; /* +0x10 */
};

/* derived names: an entry of the second stack: a block that owns another,
 * released before it; FUN_00c07990 reads the owned block as one weight per
 * entry of a blend when the count at +0x8 is not 0 (`cmp dword [r14+8], 0`
 * at 0xc07a3b) */
struct Holder00c09610 {
    /* the weight of entry `index` (a signed index: `sar rax, 0x1e` at
     * 0xc07ace) */
    const float &operator[](int index) const
    {
        return static_cast<const float *>(block)[index];
    }

    void *block;
    u32 count; /* +0x8 */
};

/* derived names: the object at +0xf0, a rotation at +0x20 (FUN_00c09230) */
struct Reference00c09610 {
    u8 unknown0[0x20];
    Float4A rotation; /* +0x20 */
};

/* derived names */
struct Stacks00c09610 {
    enum { DEPTH = 16 };

    Transform00c09610 *topTransform() const
    {
        if (transformTop < 0)
            return 0;
        return transforms[transformTop];
    }

    Transform00c09610 *popTransform()
    {
        if (transformTop < 0)
            return 0;
        Transform00c09610 *transform = transforms[transformTop];
        --transformTop;
        return transform;
    }

    void pushTransform(Transform00c09610 *transform)
    {
        if (transformTop < DEPTH - 1)
            transforms[++transformTop] = transform;
    }

    Holder00c09610 *popHolder()
    {
        if (holderTop < 0)
            return 0;
        Holder00c09610 *holder = holders[holderTop];
        --holderTop;
        return holder;
    }

    void pushHolder(Holder00c09610 *holder)
    {
        if (holderTop < DEPTH - 1)
            holders[++holderTop] = holder;
    }

    Float4A popVector()
    {
        Float4A vector(0.0f, 0.0f, 0.0f, 0.0f);
        if (vectorTop >= 0) {
            vector = vectors[vectorTop];
            --vectorTop;
        }
        return vector;
    }

    /* derived name: the vector at the top, the origin when there is none, read
     * as topRotation() reads its own (`vmovups` at 0x13cdab0 in FUN_013cd810
     * and at 0x59fbe1 in FUN_0059fa50) */
    Float4A topVector() const
    {
        if (vectorTop < 0)
            return Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        return static_cast<const Float4Data &>(vectors[vectorTop]);
    }

    void pushVector(const Float4A &vector)
    {
        if (vectorTop < DEPTH - 1)
            vectors[++vectorTop] = vector;
    }

    /* the rotation at the top, the identity when there is none
     * (FUN_005a5b90, FUN_005a6110), read as four plain floats: `vmovups` at
     * 0x5a5d6f and 0x5a62ad */
    Float4A topRotation() const
    {
        if (rotationTop < 0)
            return Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        return static_cast<const Float4Data &>(rotations[rotationTop]);
    }

    Float4A popRotation()
    {
        Float4A rotation(0.0f, 0.0f, 0.0f, 1.0f);
        if (rotationTop >= 0) {
            rotation = rotations[rotationTop];
            --rotationTop;
        }
        return rotation;
    }

    void pushRotation(const Float4A &rotation)
    {
        if (rotationTop < DEPTH - 1)
            rotations[++rotationTop] = rotation;
    }

    void pushPosition(const Float4A &position)
    {
        if (positionTop < DEPTH - 1)
            positions[++positionTop] = position;
    }

    void pushChange(const Float4A &change)
    {
        if (changeTop < DEPTH - 1)
            changes[++changeTop] = change;
    }

    /* +0x0: the four-character code of the walk the machine runs (the
     * bodies of slot 5 of Base016b4560's classes test it for 'XAAS',
     * `cmp dword [r15], 0x53414158` at 0xfc59c3) */
    unsigned code;
    int mode4; /* +0x4: 2 runs the arrays at +0x48 and +0x60 of a group, else the one at +0x78 */
    u8 unknown8[0x4];
    float step; /* +0xc: the time a call's step takes (FUN_0059d4e0 and its siblings) */
    u8 unknown10[0x8];
    Owner05943280 *heap18; /* +0x18: the heap a call takes its blocks from, the thread's when null
                            * (FUN_0059cc80); copied by FUN_013cd810 */
    u8 unknown20[0x8];
    Object016b85e0 *node; /* +0x28: the node the machine runs for */
    u8 unknown30[0xc0];
    Reference00c09610 *reference; /* +0xf0 */
    u8 unknownf8[0x10];
    Transform00c09610 *transforms[DEPTH]; /* +0x108 */
    Holder00c09610 *holders[DEPTH];       /* +0x188 */
    Float4A vectors[DEPTH];               /* +0x210 */
    Float4A rotations[DEPTH];             /* +0x310 */
    Float4A positions[DEPTH];             /* +0x410: a transform's position kept (FUN_00c09230) */
    Float4A changes[DEPTH];               /* +0x510: a transform's turn kept (FUN_00c09230) */
    int transformTop;                     /* +0x610 */
    int holderTop;                        /* +0x614 */
    int vectorTop;                        /* +0x618 */
    int rotationTop;                      /* +0x61c */
    int positionTop;                      /* +0x620 */
    int changeTop;                        /* +0x624 */
    u8 flags628; /* +0x628: bit 0 set, FUN_0058b540 drops the transform under the top */
    u8 unknown629[0x37];
    Body0059d4e0 *body; /* +0x660: what FUN_0059d4e0 and its siblings move */
};

#endif
