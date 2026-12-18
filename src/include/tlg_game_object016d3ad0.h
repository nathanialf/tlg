/* src/include/tlg_game_object016d3ad0.h: the class of the vtable at
 * 0x16d3ad0 and the class of 0x16ca148 derived from it, read from the bytes
 * of their destructors. Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D3AD0_H
#define TLG_GAME_OBJECT016D3AD0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_name.h"
#include "tlg_game_record00217500.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived name: this unit's fade entry: one element type per unit, as the
 * base holds one resize of an array of them per unit */
struct FadeEntry00f6d1a0 : FadeEntry013d2490 { /* derived name */
};

/* derived names: the class of the vtable at 0x16d3ad0
 * (config/vtables.derived.base.txt; made by FUN_00f59e00), the fading state of
 * tlg_game_fade013d2490.h in this unit's copy: slot 2 (FUN_013d4610) begins a
 * fade in, slot 5 (FUN_013d6090) is one update, slot 6 (FUN_013d6170) poses the
 * target's entries while it runs; slot 3 is the shared empty body
 * FUN_001af750 and slot 4 is pure (__cxa_pure_virtual). The constructor,
 * inlined into its maker, stores the model, the owner, the entries' array
 * with its lock word, a Name, 16 bytes at +0x40, the model's address plus
 * 0x1c4 at +0x50, the state 2 and 16 bytes from +0x5c (the level, the int
 * and the two lengths), then sizes the entries to the target's count. Its
 * complete destructor 0x13d65a0 releases the Name, then the entries' block; the
 * deleting one 0x13d6640 is the compiler's. Its destructor is inline here (in the linkonce stretch, emitted with
 * the vtable in slot 2's unit, the key function's) and inlined into the
 * derived destructors of other units. */
class Object016d3ad0 /* derived name */
{
  public:
    virtual ~Object016d3ad0() {}

    virtual void slot2();     /* derived name: FUN_013d4610 (func_00f6d1a0.cpp) */
    virtual void slot3();     /* derived name: FUN_001af750, not traced */
    virtual void slot4() = 0; /* derived name: pure here */
    virtual void slot5();     /* derived name: FUN_013d6090 (leaf_013d6090.cpp) */
    virtual void slot6();     /* derived name: FUN_013d6170 (func_00f6d1a0.cpp) */

    /* this unit's copy of the fade's large update (FUN_013d0470's; nonzero
     * when it has run), not written */
    int FUN_013d4aa0(); /* derived name */

    FadeModel013d4610 *model;                 /* +0x8 */
    FadeOwner013d2490 *owner;                 /* +0x10 */
    Array01343a80<FadeEntry00f6d1a0> entries; /* +0x18 */
    Name unknown30;                           /* +0x30 */
    u8 unknown34[0x1c];
    void *unknown50; /* +0x50: the model's address plus 0x1c4 (the constructor) */
    int state;       /* +0x58: 1 fading in, 2 full, 3 fading out, 0 off */
    float level;     /* +0x5c */
    u32 unknown60;
    float fadeIn;  /* +0x64: the fade-in's length */
    float fadeOut; /* +0x68: the fade-out's length */
    int unknown6c; /* +0x6c: cleared by the update */
};

/* derived names: a record of the table at +0x128 of Object016ca148, 0x2c
 * bytes of data: a position, a rotation and three ints, made zero, the
 * unit's VECTOR_W (copied lane by lane: two 64-bit loads and four 32-bit
 * stores) and zeros (the static fallback of the slot-4 overrides,
 * FUN_00f691a0 and its siblings). The two vectors copy themselves through
 * their own constructors: a copy of the record is one aligned 16-byte move
 * for each, then the three ints as one 12-byte copy (0xf69293..0xf692b4; a
 * record copied whole is two overlapping 32-byte moves, and a rotation
 * copied with the ints an overlapping pair of 16-byte moves, round 2058S) */
struct Record00f691a0 { /* derived name */

    Record00f691a0()
    {
        position.set(0.0f, 0.0f, 0.0f, 0.0f);
        rotation.set(lane(VECTOR_W.v, 0), lane(VECTOR_W.v, 1), lane(VECTOR_W.v, 2),
                     lane(VECTOR_W.v, 3));
        unknown20 = 0;
        unknown24 = 0;
        unknown28 = 0;
    }

    Vector00217500 position; /* +0x0 */
    Vector00217500 rotation; /* +0x10 */
    int unknown20;           /* +0x20 */
    int unknown24;           /* +0x24 */
    int unknown28;           /* +0x28 */
};

/* derived names: an entry of that table, 0x70 bytes: its kind at +0x0 (the
 * slot-4 overrides look the entry of their kind up) and its record at +0x10 */
struct Entry00f691a0 { /* derived name */
    int kind;          /* +0x0 */
    u8 unknown4[0xc];
    Record00f691a0 record; /* +0x10 */
    u8 unknown40[0x30];
};

/* derived names: what +0x80 of Object016ca148 points to: two floats whose
 * product is a time between 0 and 1 (FUN_00f66cb0) */
struct Timer00f66cb0 { /* derived name */
    u8 unknown0[0x18];
    float unknown18; /* +0x18 */
    float unknown1c; /* +0x1c */
};

/* derived names: the class of the vtable at 0x16ca148
 * (config/vtables.derived.base.txt; made by FUN_00f59e00): a vector at
 * +0x110, an int at +0x124 and a table at +0x128 (its block released by
 * the destructor, its count at +0x130) after its base's members. Slot 2,
 * FUN_00f66fd0, is its key function: the vtable and the implicit destructor
 * are emitted with it, the complete one 0xf66e00 releasing the block, then
 * running its base's (inlined), the deleting one 0xf66ef0 the complete one
 * inlined (the implicit destructor carries the inline hint). The other
 * members are not traced. */
class Object016ca148 : public Object016d3ad0 /* derived name */
{
  public:
    virtual void slot2(); /* derived name: FUN_00f66fd0 */
    /* derived name: pure here (the vtable's slot 4 holds __cxa_pure_virtual);
     * each class derived from this one gives its own */
    virtual void slot4() = 0;

    /* FUN_00f66cb0: the source's value the mode picks, 1 while the source
     * holds it at +0x1cfc, times the eased time (leaf_00f66e00.cpp) */
    float FUN_00f66cb0() const; /* derived name */

  protected:
    /* the record of a kind from the table, or the static record when the
     * table has none (one object for every override: 0x5ace970, its guard
     * 0x5ace960) */
    const Record00f691a0 &recordOf(int kind) const /* derived name */
    {
        for (unsigned i = 0; i < entries128.size(); ++i) {
            if (entries128.at(i).kind == kind)
                return entries128.at(i).record;
        }
        static const Record00f691a0 D_5ace970;
        return D_5ace970;
    }

    u8 unknown70[0x8];
    int mode78; /* +0x78: which of the source's values weighs the eased time (FUN_00f66cb0) */
    u8 unknown7c[0x4];
    const Timer00f66cb0 *timer80; /* +0x80: the time, its +0x1c times its +0x18 */
    u8 unknown88[0x88];
    Vec4 unknown110; /* +0x110: cleared by slot 2 */
    u8 unknown120[4];
    int unknown124;                          /* +0x124: cleared by slot 2 */
    Array05943280<Entry00f691a0> entries128; /* +0x128 */
};

/* derived names: the base of the classes of the vtables at 0x16bf850 to
 * 0x16bf9e0 (made by FUN_00f59e00; their slots 4 in leaf_00f6b880.cpp and
 * func_00f6d1a0.cpp) */
class FadeState013d4610 : public Object016d3ad0 /* derived name */
{
  public:
    virtual void slot4();
};

class FadeState00f6a330 : public FadeState013d4610 /* derived name */
{
  public:
    /* FUN_00f6a330: nonzero when the blend goes on (FUN_00f6b4a0 tests it) */
    virtual int slot7(int, int, float);
};

#endif
