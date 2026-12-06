/* src/include/tlg_game_object016bfe58.h: the class whose vtable is at
 * 0x16bfe58 and its four members (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016BFE58_H
#define TLG_GAME_OBJECT016BFE58_H

#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_node.h"
#include "tlg_game_object016d3e80.h"

/* derived names: a zero vector and an axis side by side in Collection013dc4f0
 * (three of them), set together: the axis is read before the vector is
 * stored (0x13dc0fc: the two loads of VECTOR_W above the `vmovaps` of zero) */
struct Pair013dc4f0 { /* derived name */

    void set(const Vec4 &vector, const Float4Data &axis) /* derived name */
    {
        unknown0 = vector;
        unknown10 = axis;
    }

    Vec4 unknown0;     /* +0x0 */
    Float4A unknown10; /* +0x10 */
};

/* derived names: a 0x3e0-byte member of Object016bfe58: its destructor clears
 * the count at +0x0 and resets the object at +0x10 before that object's
 * destructor runs (0x13dc589: `mov dword [r15+0xc10], 0`, then FUN_00214e10
 * and FUN_002150c0 on +0xc20), the shape of Collection012ec7e0 at other
 * offsets. Only what the destructor and reset() touch is named. */
struct Collection013dc4f0 { /* derived name */

    ~Collection013dc4f0()
    {
        count0 = 0;
        FUN_00214e10(&unknown10);
    }

    /* inlined in FUN_013dc0d0: defined in func_00f909f0.cpp, over that
     * unit's VECTOR_W */
    void reset(); /* derived name */

    int count0; /* +0x0 */
    u8 unknown4[0xc];
    Object00214e10 unknown10; /* +0x10 */
    u8 unknown2d0[0x60];
    void *unknown330; /* +0x330: cleared by reset() */
    u8 unknown338[0x8];
    Pair013dc4f0 pair340; /* +0x340 */
    int unknown360;       /* +0x360 */
    u8 unknown364[0xc];
    Pair013dc4f0 pair370; /* +0x370 */
    Pair013dc4f0 pair390; /* +0x390 */
    u8 unknown3b0[0x20];
    int unknown3d0;   /* +0x3d0 */
    float unknown3d4; /* +0x3d4: zero from reset(), a store of its own beside +0x3d0's */
    u8 unknown3d8[0x8];
};

/* derived names: the class whose vtable is at 0x16bfe58
 * (config/vtables.derived.base.txt, stored by FUN_00f871d0 FUN_013dc4f0),
 * over Object016d3e80: its destructor stores its own vtable, releases the
 * counted reference at +0x1008, destroys the four members from +0x70 last
 * first, then runs the base's in line. The rest is not traced. */
class Object016bfe58 : public Object016d3e80 /* derived name */
{
  public:
    virtual ~Object016bfe58();

    /* FUN_013dc0d0 (func_00f909f0.cpp): the base's slot 2, each member reset,
     * the reference emptied */
    virtual void slot2();

  private:
    Collection013dc4f0 collections[4]; /* +0x70 */
    u8 unknownff0[0x18];
    Ref00503fb0<Object016b9108> held1008; /* +0x1008: released by the destructor */
};

#endif
