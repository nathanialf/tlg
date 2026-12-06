/* src/include/tlg_game_object016bf260.h: the class whose vtable is at
 * 0x16bf260 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BF260_H
#define TLG_GAME_OBJECT016BF260_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_entry013ceda0.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_object013d2ee0.h"
#include "tlg_game_object013d35e0.h"

/* derived names: one 0x50-byte element of the array at +0x130: a name at
 * +0x0, released when the array is emptied (0xf3df12, 0x13d22b1), a pointer
 * at +0x8 the search compares after the name (`cmp qword [rdi], r13` at
 * 0xf42e35), then four rows of four lanes at +0x10, each written lane by
 * lane when an element is added (0xf438e9 to 0xf43998). The rows are the
 * 16-byte vector type: the element's block is allocated at 16 (`mov ecx,
 * 0x10` at 0xf3dfa3 and 0xf43859). */
struct Element016bf260 { /* derived name */
    Name name;           /* +0x0 */
    void *unknown8;      /* +0x8 */
    Float4A rows[4];     /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16bf260
 * (config/vtables.derived.base.txt; stored by its constructor FUN_00f2c5d0
 * and its destructor FUN_013d1d60). The destructor is written in the class:
 * the complete one, FUN_013d1d50, is a jump to the base-object one,
 * FUN_013d1d60, and the deleting one, FUN_013d2440, calls it (D45). Slot 2,
 * FUN_00f3dc40, is the first virtual function not defined in the class, its
 * key function (func_00f509e0.cpp, which emits the vtable and the
 * destructors with it). The destructor deletes the object at +0x110; then
 * the members go, last first: the member at +0x6a8, the sixteen arrays from
 * +0x440 down to +0x2c0, the name at +0x150, the elements at +0x130 and the
 * entries at +0x118. */
class Object016bf260 /* derived name */
{
  public:
    virtual ~Object016bf260()
    {
        if (owned110) {
            delete owned110;
            owned110 = 0;
        }
    }

    virtual void clear(); /* derived name; slot 2, FUN_00f3dc40 */

    virtual void slot3() {} /* derived name */

    virtual void slot4() {} /* derived name */

    virtual void slot5() {} /* derived name */

    virtual void slot6() {} /* derived name */

    virtual void slot7();            /* derived name; FUN_00f3e070, not traced */
    virtual void slot8();            /* derived name; FUN_00f3fb20, not traced */
    virtual float slot9();           /* derived name; FUN_0007fac0, not traced */
    virtual float slot10();          /* derived name; FUN_0007fac0, not traced */
    virtual int slot11();            /* derived name; FUN_000042d0, not traced */
    virtual float slot12(int index); /* derived name; FUN_013d1b30, not traced */
    virtual void *slot13();          /* derived name; FUN_013d2460 (leaf_013d2460.cpp) */
    virtual void slot14();           /* derived name; FUN_00f40940, not traced */

  private:
    u8 unknown8[0x98];
    int unknowna0[4]; /* +0xa0: cleared by clear() */
    u8 unknownb0[0x10];
    Float4A unknownc0[4]; /* +0xc0: cleared by clear() */
    u8 unknown100[0x10];
    Owned00f71430 *owned110;                    /* +0x110: deleted by the destructor */
    Array05943280<Entry013ceda0> entries118;    /* +0x118 */
    Array05943280<Element016bf260> elements130; /* +0x130 */
    int unknown148;                             /* +0x148: cleared by clear() */
    int unknown14c;                             /* +0x14c: cleared by clear() */
    Name name150;                               /* +0x150 */
    u8 unknown154[0x14c];
    int unknown2a0; /* +0x2a0: made 1 by clear() */
    /* +0x2a4: cleared by clear(); a float, as the word after it is
     * (`vmovss [rcx+0x2a8], xmm4` at 0xf4746c): clear() keeps the stores of
     * +0x148 and +0x14c apart, which a run of int stores from +0x14c back to
     * +0x148 would not (MergeConsecutiveStores stops at another type) */
    float unknown2a4;
    float unknown2a8; /* +0x2a8 */
    u8 unknown2ac[0xc];
    int unknown2b8; /* +0x2b8: cleared by clear() */
    u8 unknown2bc[0x4];
    /* four arrays of each kind, one for each index clear() runs over; the
     * elements are not traced beyond their size and alignment (16 bytes at
     * 16, and 4 at 4: the blocks' reallocation at 0xf3dcc0 and 0xf3ddad) */
    Array05943280<Float4A> arrays2c0[4]; /* +0x2c0 */
    u8 unknown320[0x8];
    Array05943280<Float4A> arrays328[4]; /* +0x328 */
    u8 unknown388[0x8];
    Array05943280<u32> arrays390[4]; /* +0x390 */
    u8 unknown3f0[0x8];
    Array05943280<u32> arrays3f8[4]; /* +0x3f8 */
    u8 unknown458[0x228];
    JointFrame013eb0a0 frame680; /* +0x680: made the identity by clear() */
    int unknown6a0;              /* +0x6a0: cleared by clear() */
    u8 unknown6a4[0x4];
    Object013d2ee0 member6a8; /* +0x6a8 */
};

#endif
