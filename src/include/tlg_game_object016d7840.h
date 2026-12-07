/* src/include/tlg_game_object016d7840.h: the class whose vtable is at
 * 0x16d7840, the fading state of one unit of the game region
 * (tlg_game_fade013d2490.h; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D7840_H
#define TLG_GAME_OBJECT016D7840_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_name.h"

/* derived name: this unit's fade entry: one element type per unit, as the
 * base holds one resize of an array of them per unit */
struct FadeEntry0126c7f0 : FadeEntry013d2490 { /* derived name */
};

/* derived names: the class of the vtable at 0x16d7840
 * (config/vtables.derived.base.txt; made by FUN_01262f00), the fading state of
 * tlg_game_fade013d2490.h in this unit's copy: slot 2 (FUN_01480760) begins a
 * fade in, slot 5 (FUN_01482d70) is one update, slot 6 (FUN_01482e50) poses the
 * target's entries while it runs; slot 3 is the shared empty body
 * FUN_001af750 and slot 4 is pure (__cxa_pure_virtual). The constructor,
 * inlined into its maker, stores the model, the owner, the entries' array
 * with its lock word, a Name, 16 bytes at +0x40, the address of the
 * class's own word of the model at +0x50 (0x1e4 for FUN_01262f00, 0x1e8 for
 * FUN_01264e10), the state 2 and 16 bytes from +0x5c (the level, the int
 * and the two lengths), then sizes the entries to the target's count. Its
 * complete destructor 0x1263020 releases the Name, then the entries' block; the
 * deleting one 0x12630c0 is the compiler's. */
class Object016d7840 /* derived name */
{
  public:
    /* FUN_01262f00 holds it in line, as FUN_00ff6830 holds
     * Object016d5140's (tlg_game_object016d5140.h): the Name copied, four
     * 1.0f at +0x40, the level, the int and the two lengths from one
     * constant each (0x1554150, 0x1554160), then the entries sized */
    Object016d7840(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name, u32 *word)
        : model(model), owner(owner), unknown30(name), unknown40{1.0f, 1.0f, 1.0f, 1.0f},
          unknown50(word), state(2), level(1.0f), unknown60(1.0f), fadeIn(0.5f), fadeOut(0.5f)
    {
        entries.resize(owner->target->count);
    }

    virtual ~Object016d7840();
    virtual void slot2();     /* derived name: FUN_01480760 (func_0126c7f0.cpp) */
    virtual void slot3();     /* derived name: FUN_001af750, not traced */
    virtual void slot4() = 0; /* derived name: pure here */
    virtual void slot5();     /* derived name: FUN_01482d70 (leaf_01482d70.cpp) */
    virtual void slot6();     /* derived name: FUN_01482e50 (func_0126c7f0.cpp) */

    /* this unit's copy of the fade's large update (FUN_013d0470's; nonzero
     * when it has run), not written */
    int FUN_01481a90(); /* derived name */

    FadeModel013d4610 *model;                 /* +0x8 */
    FadeOwner013d2490 *owner;                 /* +0x10 */
    Array01343a80<FadeEntry0126c7f0> entries; /* +0x18 */
    Name unknown30;                           /* +0x30 */
    u8 unknown34[0xc];
    float unknown40[4]; /* +0x40: 1.0f each from the constructor */
    void *
        unknown50; /* +0x50: the class's word of the model (0x1262f5c: +0x1e4, 0x1264e6c: +0x1e8) */
    int state;     /* +0x58: 1 fading in, 2 full, 3 fading out, 0 off */
    float level;   /* +0x5c */
    float unknown60; /* +0x60: 1.0f from the constructor (0x1554164) */
    float fadeIn;    /* +0x64: the fade-in's length */
    float fadeOut;   /* +0x68: the fade-out's length */
    int unknown6c;   /* +0x6c: cleared by the update */
};

/* derived names: the class whose vtable is at 0x16c2870
 * (config/vtables.derived.base.txt), derived from Object016d7840: slot 2 is
 * its own (FUN_01263160: the base's slot 2 alone, a tail call), slot 3
 * FUN_01263170 and slot 4 FUN_01263180 (not traced), the rest the base's. Its
 * destructor is the implicit one (slots 0 and 1 hold the base's pair): slot 2
 * is the key function, so leaf_01263160.cpp emits the vtable. */
class Object016c2870 : public Object016d7840 /* derived name */
{
  public:
    /* FUN_01262f00 (its maker 0x124f080 calls it): the base's constructor
     * in line with the Name "MoveItemStage" made from the literal and
     * released after it, then the vptr stored. Not defined: written as
     * `: Object016d7840(model, owner, Name("MoveItemStage"), ...) {}` (round
     * 724B), the whole module inlines the entries' resize (FUN_01480670,
     * a matched row) into it and drops the resize's own copy. */
    Object016c2870(FadeModel013d4610 *model, FadeOwner013d2490 *owner);

    virtual void slot2(); /* derived name */
};

/* derived names: the goals' names of the class whose vtable is at 0x16c28b8
 * (its constructor FUN_01264e10 makes it with new, 0x18 bytes, and keeps it
 * at +0x78), the same table and body as GoalNames00fe9ad0
 * (tlg_game_object016d5140.h); its constructor FUN_012561a0 is in
 * leaf_012561a0.cpp */
class GoalNames012561a0 : public Array01343a80<Name> /* derived name */
{
  public:
    GoalNames012561a0();
};

/* derived names: the class whose vtable is at 0x16c28b8
 * (config/vtables.derived.base.txt), derived from Object016d7840: slot 2 is
 * its own (FUN_012650f0: the base's slot 2, then +0x80 set to 1), slot 3
 * FUN_01265110 and slot 4 FUN_01267180 (not traced), the rest the base's. Its
 * destructor FUN_01264f50 (slot 0) is the class's key function, defined in
 * leaf_01263020.cpp with the base's, which it holds in line, so that file
 * emits the vtable; the deleting one FUN_012650d0 is the compiler's.
 * The names at +0x78 are an array the object owns, deleted by the
 * destructor. */
class Object016c28b8 : public Object016d7840 /* derived name */
{
  public:
    /* FUN_01264e10: the base's constructor in line with the Name
     * "LiftStage" made from the literal and released after it, then the
     * vptr stored and the goals' names made */
    Object016c28b8(FadeModel013d4610 *model, FadeOwner013d2490 *owner);

    virtual ~Object016c28b8();
    virtual void slot2(); /* derived name */

  private:
    u8 unknown70[0x8];
    GoalNames012561a0 *names78; /* +0x78: owned (derived name) */
    int unknown80;              /* +0x80 */
};

#endif
