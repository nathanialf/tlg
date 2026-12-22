/* src/include/tlg_game_object016d7eb0.h: the two members at +0x220 and
 * +0x390 of the class whose destructor is 0x12ec7e0 and their base (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D7EB0_H
#define TLG_GAME_OBJECT016D7EB0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_math.h"
#include "tlg_game_vector.h"
#include "tlg_game_frame.h"
#include "tlg_game_frames013fb310.h"

struct FadeModel013d4610; /* tlg_game_fade013d2490.h */

/* derived names: the class whose vtable is at 0x16d7eb0
 * (config/vtables.derived.base.txt): three slots (FUN_013e7660,
 * FUN_01495b90, FUN_001af750), no destructor among them. Its destructor,
 * inlined in FUN_012ec7e0 (the vtable kept in r13), stores the vtable and
 * releases the arrays at +0x80 and +0x40, the array of lists at +0x28
 * (24-byte elements, each a list) and the array at +0x10. Its constructor
 * FUN_013ef390 (out of line, not written) takes the number of keys, stores
 * it at +0x98 and makes each array that many elements exactly: 4-byte
 * values at +0x10 and +0x80, pairs at +0x40 (a zero vector and the vector
 * at 0x5acf2c0), lists at +0x28 (FUN_013e71b0). The elements of +0x10,
 * +0x40 and +0x80 have no destructor, so the arrays give their blocks back
 * through FUN_00ebf3f0 (tlg_game_array.h). The slots are not written; the
 * rest is not traced. */
/* the lists at +0x28 hold frames (tlg_game_frame.h's Frame016c1128: two
 * aligned four-float values, 32 bytes, made zero and the including unit's
 * VECTOR_W, FUN_01496290, and assigned one value at a time: two `vmovaps`
 * pairs from one source address, 0x14715f3) */

/* derived names: the lists at +0x28 and at +0xa0: a list made with two
 * elements, its capacity made 2 exactly and both default-constructed: the
 * constructors FUN_013e72e0 (pairs, a 0x40-byte block: the zero vector and
 * the vector at 0x5acf2c0) and FUN_013fcc20 (vectors, a 0x20-byte block:
 * zero), of the same shape, out of line in the stretch of inline functions,
 * called for each list by the outer arrays' resize (FUN_013e71b0,
 * FUN_0108d540). An array whose own constructor makes two elements (the
 * array template's starts empty). Its elements need no destructor, so it
 * gives its block back through FUN_00ebf3f0 (tlg_game_array.h); with that
 * the destructors of the classes that hold these lists are inlined whole
 * where the base has them (FUN_01016ab0, FUN_010351b0, FUN_01281820); with
 * the inline release they stay calls. The slot 1 copies
 * (FUN_013f0120 and five of the same bytes) store the pairs at a stride of
 * 32 (`shl rcx, 5`) in lists 24 bytes apart. Both constructors are
 * written over the frame records' classes of tlg_game_frames013fb310.h, the
 * lists' arrays with their locks: FUN_013e72e0 as FrameSet00fda5c0's
 * (func_00fda5c0.cpp), FUN_013fcc20 as VectorSet01404660's
 * (leaf_013fcc20.cpp). */
template <class T> class List013e72e0 : public Array05943280<T> /* derived name */
{
  public:
    List013e72e0();
};

class Object016d7eb0 /* derived name */
{
  public:
    virtual void slot0(); /* derived name: slot 0, FUN_013e7660 here; not traced */
    /* slot 1, FUN_01495b90 (leaf_01495b90.cpp): Object016d4d28's toLocal, the
     * same bytes over the same fields */
    virtual void toLocal(int index); /* derived name */
    virtual void FUN_001af750();     /* slot 2; not traced */

  protected:
    FadeModel013d4610 *model; /* +0x8: set by slot 3 (Object016d6178's) */
    Array05943280<u32>
        values10; /* +0x10: 4-byte values, made one for each key (the count at +0x98) */
    /* +0x28: five lists (at least: slot 5 of 0x16d7e68 copies within five),
     * one for each key; their elements are 32 bytes */
    Array05943280<List013e72e0<Frame016c1128>> lists28;
    Array05943280<Frame016c1128> pairs40; /* +0x40: made one for each key */
    u8 unknown58[0x8];
    Frame016c1128 frame60;       /* +0x60: the frame the first key is taken relative to (slot 1) */
    Array05943280<u32> values80; /* +0x80: 4-byte values, made one for each key */
    unsigned count;              /* +0x98: the number of keys */
};

/* derived names: the class over it whose vtable is at 0x16d7e68
 * (config/vtables.derived.base.txt): slot 1 is its own (FUN_01495e30), slot
 * 3 too (FUN_01496290). Its destructor, inlined twice in FUN_012ec7e0
 * (`mov [r14+0x390], rax` and `mov [r14+0x220], rax`), stores that vtable and releases the block at +0xb8 and the
 * array at +0xa0 (24-byte elements, each a block) before its base's. Slot
 * 6 is not written; the rest is not traced. */
class Object016d7e68 : public Object016d7eb0 /* derived name */
{
  public:
    /* FUN_01495350 (out of line, not written): five keys */
    Object016d7e68();

    /* slot 1, FUN_01495e30 (leaf_01495e30.cpp): Object016d5668's toLocal
     * (leaf_01404020.cpp) over these fields, the same bytes */
    virtual void toLocal(int index); /* derived name */
    /* slot 3, FUN_01496290: Object016d6130's slot 3 (FUN_01448740) over
     * these fields, in func_012f51e0.cpp, the unit of the VECTOR_W its pairs
     * are made with */
    virtual void FUN_01496290(FadeModel013d4610 *model, int value, unsigned count);
    /* slot 4, FUN_014965f0 (func_012f51e0.cpp): Object016d5668's slot 4
     * (FUN_01404660) over these fields, the same bytes */
    virtual void slot4(int frame); /* derived name */
    /* slot 5, FUN_014715d0: the element `from` of each of the five lists at
     * +0x28 and at +0xa0 copied over the element `to` */
    virtual void slot5(int to, int from); /* derived name */

  private:
    int unknown9c; /* +0x9c: in the base's tail padding, set by slot 3 */
    /* +0xa0: five lists (at least) of vectors, each made zero by its
     * constructor */
    Array05943280<List013e72e0<Vector4>> listsa0;
    /* +0xb8: five sizes, the keys' divisors in slot 1 (Object016d5668's
     * vectorsb8: the elements' destructor trivial, so the array's is the
     * block's release the destructor holds) */
    Array05943280<ZeroVector013ef6b0> vectorsb8;
    Vec4 unknownd0; /* +0xd0: the first key's divisors in slot 1 */
    /* +0xe0 to +0x15f: each made by the constructor (0x1495733) */
    Frame016c1128 framee0;
    Frame016c1128 frame100;
    Frame016c1128 frame120;
    Frame016c1128 frame140;
};

#endif
