/* src/include/tlg_game_object01353b30.h: the class whose destructor is
 * 0x1353b30 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01353B30_H
#define TLG_GAME_OBJECT01353B30_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c70d0.h"

/* derived name: zero, defined with tlg_math.h's constants
 * (float4_points.cpp): FUN_01353730 sets the first point's x, y and z from
 * it (integer stores at stage 1, which the float run after them does not
 * take in; the link folds the value) */
extern const float FLOAT_ZERO;

/* derived name: the class whose vtable is at 0x16cae48
 * (config/vtables.derived.base.txt, stored by FUN_013534f0 and
 * FUN_01353b30): three slots, the destructors and hkReferencedObject's
 * 0x69a0. A member at +0x3a0 of Object016aa8e0 (leaf_004f3df0.cpp),
 * destroyed there by a call of the destructor. 0x140 bytes (the member at
 * +0x3a0 is followed by a field at +0x4e0); its constructor is FUN_013534f0
 * (the member's, 0x4f3d7a; its row named for it, D15), not written. The
 * fields are traced only where the destructor tears them down, the last
 * first: two counted references at +0x130 and +0x128, the second set by an
 * atomic exchange in the constructor (0x1353686) to a new Object016c70d0. */
/* derived names: a block of Object016cae48, two of them at +0x60 and +0xb0,
 * 0x50 bytes: a flag, an aligned vector, two words, two vectors and a word.
 * FUN_01353730 writes the vectors lane by lane: (0,0,0,1) at +0x10 and
 * (0,1,0,0) at +0x28 and +0x38, the two the float stores merge across
 * (`vmovups [r14+0x88], ymm1` between the integer zeros at +0x84 and +0xa8) */
struct Block016cae48 { /* derived name */

    /* made as it is put back: Object016cae48's constructor stores each
     * block's fields in line (0x1353524 to 0x1353598) */
    Block016cae48()
    {
        reset();
    }

    /* derived name: the block put back */
    void reset()
    {
        flag0 = false;
        vector10.set(0.0f, 0.0f, 0.0f, 1.0f);
        word20 = 0;
        word24 = 0;
        vector28.x = 0.0f;
        vector28.y = 1.0f;
        vector28.z = 0.0f;
        vector28.w = 0.0f;
        vector38.x = 0.0f;
        vector38.y = 1.0f;
        vector38.z = 0.0f;
        vector38.w = 0.0f;
        word48 = 0;
    }

    bool flag0;       /* +0x0 */
    Float4A vector10; /* +0x10 */
    u32 word20;       /* +0x20 */
    u32 word24;       /* +0x24 */
    Float4 vector28;  /* +0x28 */
    Float4 vector38;  /* +0x38 */
    u32 word48;       /* +0x48 */
};

/* A counted object (its count at +0x8, its slot 2 hkReferencedObject's
 * 0x69a0, the counted base's release): Object016aa8e0's slot 21
 * (FUN_004f4b80) hands a counted reference to its member at +0x3a0 to the
 * game's manager, the count raised at +0x3a8 unless it holds 0xdeadc0de and
 * the last drop calling slot 2. */
class Object016cae48 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016cae48(); /* FUN_013534f0 */
    virtual ~Object016cae48();

    /* derived name: FUN_01353730, the constructor's tail: every field put
     * back to its first value, the held Object016c70d0 emptied by
     * FUN_01345750 and the reference at +0x130 emptied */
    void reset();

    /* derived names: the first two points set (FUN_004d1bc0) */
    void setPoint10(const Float4Data &point)
    {
        vector10 = point;
    }

    void setPoint20(float x, float y, float z, float w)
    {
        vector20.set(x, y, z, w);
    }

  private:
    bool flagc; /* +0xc */
    /* four points, (0,0,0,1) when reset: FUN_004d1bc0 copies a position to
     * the first and sets the second, FUN_013325c0 reads them as aligned
     * vectors (`vmovaps [r14+0x30]`) */
    Float4A vector10;                          /* +0x10 */
    Float4A vector20;                          /* +0x20 */
    Float4A vector30;                          /* +0x30 */
    Float4A vector40;                          /* +0x40 */
    u32 word50;                                /* +0x50 */
    bool flag54;                               /* +0x54 */
    Block016cae48 block60;                     /* +0x60 */
    Block016cae48 blockb0;                     /* +0xb0 */
    Float4A vectors100[2];                     /* +0x100 */
    int index120;                              /* +0x120: -1 when reset */
    AtomicRef0045c470<Object016c70d0> held128; /* +0x128 */
    Ref00503fb0<Object016b9108> held130;       /* +0x130 */
};

#endif
