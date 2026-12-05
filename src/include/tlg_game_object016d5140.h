/* src/include/tlg_game_object016d5140.h: the class whose vtable is at
 * 0x16d5140, the fading state of one unit of the game region
 * (tlg_game_fade013d2490.h; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D5140_H
#define TLG_GAME_OBJECT016D5140_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_name.h"

/* derived name: this unit's fade entry: one element type per unit, as the
 * base holds one resize of an array of them per unit */
struct FadeEntry01000ba0 : FadeEntry013d2490 { /* derived name */
};

/* derived names: the class of the vtable at 0x16d5140
 * (config/vtables.derived.base.txt; made by FUN_00ff6830), the fading state of
 * tlg_game_fade013d2490.h in this unit's copy: slot 2 (FUN_013ea8a0) begins a
 * fade in, slot 5 (FUN_013ecff0) is one update, slot 6 (FUN_013ed0d0) poses the
 * target's entries while it runs; slot 3 is the shared empty body
 * FUN_001af750 and slot 4 is pure (__cxa_pure_virtual). The constructor,
 * inlined into the three derived ones (FUN_00ff6830, FUN_00ff8740,
 * FUN_00ffde40, func_01000ba0.cpp), stores the model, the owner, the entries' array
 * with its lock word, a Name, 16 bytes at +0x40, the address of one of the
 * model's words at +0x50 (0xff688c: `add r12, 0x1e4`), the state 2 and 16 bytes from +0x5c (the level, the int
 * and the two lengths), then sizes the entries to the target's count. Its
 * complete destructor 0xff6950 releases the Name, then the entries' block; the
 * deleting one 0xff69f0 is the compiler's. */
class Object016d5140 /* derived name */
{
  public:
    /* FUN_00ff6830 holds it in line: the Name copied (its count raised
     * before the index is stored, 0xff68dc), four 1.0f at +0x40 and the
     * level, the int and the two lengths from one constant each
     * (0x154be50, 0x154be60), then the entries sized to the target's count */
    Object016d5140(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name, u32 *word)
        : model(model), owner(owner), unknown30(name), unknown40{1.0f, 1.0f, 1.0f, 1.0f},
          unknown50(word), state(2), level(1.0f), unknown60(1.0f), fadeIn(0.5f), fadeOut(0.5f)
    {
        entries.resize(owner->target->count);
    }

    virtual ~Object016d5140();
    virtual void slot2();     /* derived name: FUN_013ea8a0 (func_01000ba0.cpp) */
    virtual void slot3();     /* derived name: FUN_001af750, not traced */
    virtual void slot4() = 0; /* derived name: pure here */
    virtual void slot5();     /* derived name: FUN_013ecff0 (leaf_013ecff0.cpp) */
    virtual void slot6();     /* derived name: FUN_013ed0d0 (func_01000ba0.cpp) */

    /* this unit's copy of the fade's large update (FUN_013d0470's; nonzero
     * when it has run), not written */
    int FUN_013ebd10(); /* derived name */

    FadeModel013d4610 *model;                 /* +0x8 */
    FadeOwner013d2490 *owner;                 /* +0x10 */
    Array01343a80<FadeEntry01000ba0> entries; /* +0x18 */
    Name unknown30;                           /* +0x30 */
    u8 unknown34[0xc];
    float unknown40[4]; /* +0x40: 1.0f each from the constructor */
    u32 *unknown50;  /* +0x50: the address of the model's word of this state (FadeModel013d4610) */
    int state;       /* +0x58: 1 fading in, 2 full, 3 fading out, 0 off */
    float level;     /* +0x5c */
    float unknown60; /* +0x60: 1.0f from the constructor (0x154be64) */
    float fadeIn;    /* +0x64: the fade-in's length */
    float fadeOut;   /* +0x68: the fade-out's length */
    int unknown6c;   /* +0x6c: cleared by the update */
};

/* derived names: the class whose vtable is at 0x16c06c8
 * (config/vtables.derived.base.txt), derived from Object016d5140: slot 2 is
 * its own (FUN_00ff6a90: the base's slot 2 alone, a tail call), slot 3
 * FUN_00ff6aa0 and slot 4 FUN_00ff6ab0 (not traced), the rest the base's. Its
 * destructor is the implicit one (slots 0 and 1 hold the base's pair): slot 2
 * is the key function (leaf_00ff6a90.cpp), so that file emits the vtable. Its
 * constructor FUN_00ff6830 is in func_01000ba0.cpp, the unit whose fade
 * entries' resize (FUN_013ea7b0) it calls and whose string run holds its
 * name (0x15c9cb7, beside 0x15c9cc5 and 0x15c9cfb). */
class Object016c06c8 : public Object016d5140 /* derived name */
{
  public:
    Object016c06c8(FadeModel013d4610 *model, FadeOwner013d2490 *owner); /* FUN_00ff6830 */

    virtual void slot2(); /* derived name */
};

/* derived names: the class whose vtable is at 0x16c0710
 * (config/vtables.derived.base.txt), derived from Object016d5140: slot 2 is
 * its own (FUN_00ff8a20: the base's slot 2, then +0x80 set to 1), slot 3
 * FUN_00ff8a40 and slot 4 FUN_00ffaab0 (not traced), the rest the base's. Its
 * destructor FUN_00ff8880 (slot 0) is the class's key function, defined in
 * leaf_00ff6950.cpp with the base's, which it holds in line, so that file
 * emits the vtable; the deleting one FUN_00ff8a00 is the compiler's.
 * The names at +0x78 are an array the object owns, deleted by the
 * destructor. */
class Object016c0710 : public Object016d5140 /* derived name */
{
  public:
    Object016c0710(FadeModel013d4610 *model, FadeOwner013d2490 *owner); /* FUN_00ff8740 */

    virtual ~Object016c0710();
    virtual void slot2(); /* derived name */

  private:
    u8 unknown70[0x8];
    Array01343a80<Name> *names78; /* +0x78: owned (derived name) */
    int unknown80;                /* +0x80 */
};

/* derived names: the class whose vtable is at 0x16c0908
 * (config/vtables.derived.base.txt), the member at +0x110 of Object016c0758,
 * its vptr and the model stored by that class's constructor (0xffe02c,
 * 0xffe033). Slot 0 is the shared empty body FUN_001af750 and slot 1 the
 * shared deleting body FUN_00021a00: its destructor is empty, so the
 * holder's destructor leaves it (FUN_00ffe050). Slots 2 and 3 are
 * FUN_00ffe820 and FUN_00ffe870 (leaf_00ffe820.cpp), the first declared one
 * the key function, emitted in no file. */
class Object016c0908 /* derived name */
{
  public:
    explicit Object016c0908(FadeModel013d4610 *model) : model(model) {}

    virtual ~Object016c0908() {}

    virtual void slot2(); /* derived name */
    virtual void slot3(); /* derived name */

  private:
    u8 unknown8[0x8];
    FadeModel013d4610 *model; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16c0758
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00ffde40,
 * func_01000ba0.cpp), derived from Object016d5140: slot 2 is its own
 * (FUN_00ffe1e0: the base's slot 2 alone, a tail call), slot 4 FUN_00ffe1f0
 * (not traced), the rest the base's. Its complete destructor FUN_00ffe050
 * (the key function, leaf_00ff6950.cpp) releases the three arrays' blocks
 * last first, then runs the base's, in line; its deleting destructor
 * FUN_00ffe1c0 calls the complete one, where this build inlines it. The
 * arrays' elements and the words at +0x70 are not traced. */
class Object016c0758 : public Object016d5140 /* derived name */
{
  public:
    Object016c0758(FadeModel013d4610 *model, FadeOwner013d2490 *owner); /* FUN_00ffde40 */

    virtual ~Object016c0758();
    virtual void slot2(); /* derived name */

  private:
    u8 unknown70[0x18];
    Array01343a80<void *> array88; /* +0x88 */
    Array01343a80<void *> arraya0; /* +0xa0 */
    Array01343a80<void *> arrayb8; /* +0xb8 */
    u8 unknownd0[0x10];
    Frame016c1128 framee0; /* +0xe0 */
    u8 unknown100[0x10];
    Object016c0908 member110; /* +0x110 */
};

/* derived names: the five names of the lift's goals, each at its slot (0x18
 * bytes: FUN_00fe9ad0, leaf_00fe9ad0.cpp, its copy at 0x12561a0), made with
 * new by FUN_00ff8740 and kept at its +0x78: the array's lock word made free
 * after the index (0xfe9b1f) */
class GoalNames00fe9ad0 : public Array01343a80<Name> /* derived name */
{
  public:
    GoalNames00fe9ad0();
};

#endif
