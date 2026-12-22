/* src/include/tlg_game_object016a7be0.h: the class whose vtable is at 0x16a7be0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7BE0_H
#define TLG_GAME_OBJECT016A7BE0_H

#include "tlg_libc.h"

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016b9108.h"
#include "tlg_simd.h"

/* derived names: an element of the array of pointers at +0x220 of
 * Object016a7be0, given back with a plain delete (0x14b0248, no virtual
 * call) after the counted reference at +0x68 is released; the rest is not
 * traced */
struct Entry016a7be0_220 { /* derived name */
    u8 unknown0[0x68];
    Ref00503fb0<Object016b9108> reference68; /* +0x68 */
};

/* derived names: a locked array that is put on another heap while it has no
 * block: the heap its blocks come from, the thread's own for null (slot 9,
 * FUN_0029ce80: `cmp [r14+0x124], 0; jne; test rax, rax; je; mov eax,
 * [rax+0x18]`, stored at the array's +0x10, for eight arrays). Kept beside
 * its only user: which class of the array's line holds the member is not
 * traced. */
template <class T> struct HeapArray0029ce80 : Array01343a80<T> { /* derived name */

    void setHeap(const Owner05943280 *heap) /* derived name */
    {
        if (this->capacity == 0)
            this->allocator = heap ? heap->index : currentHeapIndex();
    }
};

/* derived names: the class whose vtable is at 0x16a7be0
 * (config/vtables.derived.base.txt, stored by FUN_0029b9c0 FUN_0029c360), 0x3b0 bytes
 * (`mov edi, 0x3b0` before operator new in its creator FUN_00297ae0),
 * derived from Object016b9108 (its constructor FUN_0029b9c0 first calls
 * 0xcb6310, that class's constructor; the destructor FUN_0029c360 ends in
 * that class's body, its vptr and the names at +0x10 and +0xc) through the
 * component class: the executable registers it as "Ai2SurfaceAbstractExt"
 * (type record 0x57caf68, 0x3b0 bytes, parent "EntityExt"), and its users
 * find it among a node's components (FUN_00307100). The
 * constructor also makes three members of the Object0134a810 family in
 * line: at +0x240 Object0134a810 itself (vtable 0x16c7328, kind 1, the one
 * the destructor tears down), at +0x2d0 the class of 0x16c7348 (kind 0xc)
 * and at +0x310 the class of 0x16c7368 (kind 2), whose destructors leave
 * nothing; those two are not modelled. Before round 1061C this header was
 * tlg_game_object016c7368.h, named after the third vtable the constructor
 * stores. Its constructor FUN_0029b9c0 is not written; the arrays are
 * Array01343a80 (the constructor stores 0 at +0x14 of each), their
 * elements typed from the destructor (the 16-byte alignment of +0x118's
 * reallocation, 4 for the others); the floats and the ints are traced from
 * the script functions that read them (leaf_002a1b60.cpp). */
class Object016a7be0;

/* the average level of a track between two times (not traced further: it
 * clamps both to [0, length] and answers 0 unless the mode is 1 and the
 * first is below the second) */
int FUN_0029e4a0(int mode, const Array01343a80<float> *levels, float *average, float length,
                 float from, float to, float step); /* derived name */

/* the lowest and the highest level of a track between two times (not
 * traced further) */
int FUN_0029e280(Object016a7be0 *track, const Array01343a80<float> *levels, float *minimum,
                 float *maximum, int mode, float from, float to, float step); /* derived name */

class Object016a7be0 : public Object01343880 /* derived name */
{
  public:
    Object016a7be0(const Name &name); /* FUN_0029b9c0 */
    virtual ~Object016a7be0();

    /* once: another surface made for the reference at +0x238, of this one's
     * asset, and the eight arrays emptied and put on the AI's heap */
    virtual void slot9(); /* derived name; FUN_0029ce80 */

    Name assetName; /* +0x34: "assetName" */

  private:
    Name name38; /* +0x38 */
    Name name3c; /* +0x3c */
    u8 unknown40[0x30];

  public:
    float step70; /* +0x70: the time of one level of the second track (FUN_002a1b60) */
    u8 unknown74[0x4];
    float step78; /* +0x78: the time of one level of the first track (FUN_002a2030) */
    u8 unknown7c[0x4];
    int flags80; /* +0x80: bit 3 tested by FUN_002a1b60, bit 2 by FUN_002a1e10 */

  private:
    u8 unknown84[0x4];
    Array01343a80<u32> values88; /* +0x88: elements not traced */
    Array01343a80<u32> valuesa0; /* +0xa0: elements not traced */
    Array01343a80<u32> valuesb8; /* +0xb8: elements not traced */
    Array01343a80<u32> valuesd0; /* +0xd0: elements not traced */
    Array01343a80<u32> valuese8; /* +0xe8: elements not traced */
    u8 unknown100[0x10];

  public:
    int unknown110; /* +0x110: FUN_002a1b60 answers nothing while it is 0 */

  private:
    u8 unknown114[0x4];
    HeapArray0029ce80<Vec4> vectors118; /* +0x118 */
    Array01343a80<u32> values130;       /* +0x130: elements not traced */
    HeapArray0029ce80<u32> values148;   /* +0x148: elements not traced */
    HeapArray0029ce80<u32> values160;   /* +0x160: elements not traced */
    HeapArray0029ce80<u32> values178;   /* +0x178: elements not traced */
    HeapArray0029ce80<u32> values190;   /* +0x190: elements not traced */
    HeapArray0029ce80<u32> values1a8;   /* +0x1a8: elements not traced */

  public:
    /* +0x1c0 and +0x1d8: two tracks of levels, one per step (FUN_002a2030,
     * FUN_002a1b60); indexed through at(int) under an unsigned counter
     * (`movsxd` at 0x2a21c0 and 0x2a1d6e) */
    HeapArray0029ce80<float> levels1c0;
    HeapArray0029ce80<float> levels1d8;

    /* the lowest level of the first track between two times, the highest
     * one left (its own slot beside the readers', 0x2a163d: an inlined
     * local) */
    int lowestLevel(float from, float to, float *minimum) /* derived name */
    {
        float maximum = 0.0f;
        return FUN_0029e280(this, &levels1c0, minimum, &maximum, 1, from, to, step78);
    }

    /* the highest level of the first track between two times, the lowest
     * one left (its own slot beside the readers', 0x2a185d: an inlined
     * local) */
    int highestLevel(float from, float to, float *maximum) /* derived name */
    {
        float minimum = 0.0f;
        return FUN_0029e280(this, &levels1c0, &minimum, maximum, 1, from, to, step78);
    }

    /* the average level of the first track between two times at a step: the
     * caller reads the step with the times, before the mode and the length
     * read here (0x2a1f7f, then 0x2a1f84 and 0x2a1f8a; FUN_002a1e10) */
    int averageLevel(const Array01343a80<float> &levels, float from, float to, float step,
                     float *average) /* derived name */
    {
        return FUN_0029e4a0(unknown110, &levels, average, length1f0, from, to, step);
    }

    /* the lowest level of the second track between two times floored to a
     * whole gear, whether there is one: both levels in its own slots, ahead
     * of the caller's (0x2a1a73: the inlined locals at -0x8c and -0x90, the
     * object's at -0x98); converted as an unsigned (`vcvttss2si r14`, 64
     * bits; FUN_002a1920) */
    int lowestGear(float from, float to, unsigned *gear) /* derived name */
    {
        float minimum = 0.0f;
        float maximum = 0.0f;
        if (!FUN_0029e280(this, &levels1d8, &minimum, &maximum, 0, from, to, step70))
            return 0;
        *gear = floorf(minimum);
        return 1;
    }

    float length1f0; /* +0x1f0: the first track's length, handed to FUN_0029e4a0 (FUN_002a1e10) */
    u8 unknown1f4[0x8];
    int flags1fc; /* +0x1fc: bit 4 tested by FUN_002a1e10 */

  private:
    u8 unknown200[0x8];
    Array01343a80<Ref00503fb0<Object016b9108>> references208; /* +0x208 */
    Array01343a80<Entry016a7be0_220 *> entries220;            /* +0x220 */

  public:
    /* +0x238: "Ai2SurfaceAbstractExt", a reference to another surface,
     * whose first track and length FUN_00307100 reads */
    Ref00503fb0<Object016a7be0> Ai2SurfaceAbstractExt;

  private:
    Object0134a810 member240; /* +0x240 */
    u8 unknown2d0[0xe0];
};

static_assert(sizeof(Object016a7be0) == 0x3b0 &&
                  __builtin_offsetof(Object016a7be0, assetName) == 0x34 &&
                  __builtin_offsetof(Object016a7be0, levels1c0) == 0x1c0 &&
                  __builtin_offsetof(Object016a7be0, length1f0) == 0x1f0 &&
                  __builtin_offsetof(Object016a7be0, Ai2SurfaceAbstractExt) == 0x238,
              "Ai2SurfaceAbstractExt's registered layout");

#endif
