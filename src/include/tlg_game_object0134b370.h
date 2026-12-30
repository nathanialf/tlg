/* src/include/tlg_game_object0134b370.h: the class whose vtable is at
 * 0x16c7438, the sibling of the one at 0x16c7328 (tlg_game_object0134a810.h)
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0134B370_H
#define TLG_GAME_OBJECT0134B370_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16c7438
 * (config/vtables.derived.base.txt): its complete destructor 0x134b370
 * (leaf_0134b370.cpp, the key function's file) stores the vtable and
 * releases the block of its array at +0xa8; the deleting one is the
 * compiler's. The base's int at +0x8 is 4. The layout to +0x40 is the
 * sibling's: two points, a pointer. */
class Object0134b370 : public Request00912740 /* derived name */
{
  public:
    /* FUN_0134b220 (4 callers): everything to +0x44 zero, the two
     * points after it (5, 5, 5, 1), the array emptied with a capacity
     * of 32 (clear(32) in line) */
    Object0134b370();

    /* FUN_0134b600 (18 callers): the sibling's constructor
     * (FUN_0134b4e0): two points copied lane by lane and a pointer */
    Object0134b370(const Float4Data &first, const Float4Data &second, void *pointer);

    virtual ~Object0134b370();

    /* the pointer at +0x30 set after the construction (FUN_0031d620:
     * `mov [rbp-0x120], rax` after the constructor's call) */
    void setPointer(void *pointer) /* derived name */
    {
        unknown30 = pointer;
    }

    /* the two points as vectors, read where they are copied
     * (FUN_0031d620: `vmovaps xmm0, [r15]` after the guide path's growth) */
    const Vec4 &first() const /* derived name */
    {
        return *reinterpret_cast<const Vec4 *>(&unknown10);
    }

    const Vec4 &second() const /* derived name */
    {
        return *reinterpret_cast<const Vec4 *>(&unknown20);
    }

    /* the ints at +0xf0 and +0xf4, compared for equality by FUN_0031d620 */
    int unknownF0Value() const /* derived name */
    {
        return unknownf0;
    }

    int unknownF4Value() const /* derived name */
    {
        return unknownf4;
    }

    const Array01343a80<Vector4> &points() const /* derived name */
    {
        return vectors;
    }

    /* the same to write: FUN_002ee7a0 puts the two ends asked for back over
     * the path's first and last points (0x2ee868, 0x2ee887) */
    Array01343a80<Vector4> &points() /* derived name */
    {
        return vectors;
    }

    /* the radius of the search, 0.2 where it is set (0x2ee82a,
     * FUN_003e4f00) */
    void setRadius(float radius) /* derived name */
    {
        unknown70 = radius;
    }

    /* the pointer at +0x100, null from the constructors: FUN_0041c7c0 reads the two nodes of an edge
     * (Object016aeab0) behind it (0x41d147 to 0x41d173) */
    void *unknown100Value() const /* derived name */
    {
        return unknown100;
    }

    /* FUN_003e4f00 (leaf_003e4f00.cpp): the query set up from two ends
     * and the mesh, then handed to the mesh's search (FUN_00912740) */
    static void search(Mesh00912740 *mesh, Object0134b370 *query, const Float4A &from,
                       const Float4A &to); /* derived name */

    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    void *unknown30;   /* +0x30 */
    /* +0x38: a mask of 64 bits, one 8-byte store; FUN_00b36600 sets the bit
     * of an area in it (`or qword [rbp-0x118], rax` at 0xb36cad) */
    u64 unknown38;
    int unknown40;     /* +0x40 */
    int unknown44;     /* +0x44: 1 from the constructors */
    u8 unknown48[0x8]; /* +0x48: not traced */
    Float4A unknown50; /* +0x50: (5, 5, 5, 1) */
    Float4A unknown60; /* +0x60: (5, 5, 5, 1) */

  private:
    float unknown70;                /* +0x70: 0.2f stored by FUN_003e4f00 */
    int unknown74;                  /* +0x74: zero from the constructors (one store with +0x70) */
    void *unknown78;                /* +0x78 */
    u8 unknown80[0x20];             /* +0x80: not traced */
    void *unknowna0;                /* +0xa0 */
    Array01343a80<Vector4> vectors; /* +0xa8: its block released by the destructor */
    u8 unknownc0[0x30];             /* +0xc0: not traced */
    int unknownf0;                  /* +0xf0 */
    int unknownf4;                  /* +0xf4 */
    int unknownf8;                  /* +0xf8 */
    void *unknown100;               /* +0x100 */
    int unknown108;                 /* +0x108 */
    int unknown10c;                 /* +0x10c: -1 from the constructors */
    int unknown110;                 /* +0x110 */
};

#endif
