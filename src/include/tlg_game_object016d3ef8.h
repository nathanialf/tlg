/* src/include/tlg_game_object016d3ef8.h: the class whose vtable is at
 * 0x16d3ef8, a base of game classes (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016D3EF8_H
#define TLG_GAME_OBJECT016D3EF8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_name.h"
#include "tlg_game_object016bfea0.h"
#include "tlg_types.h"

/* derived name: this unit's fade entry: one element type per unit, as the
 * base holds one resize of an array of them per unit */
struct FadeEntry00fba4b0 : FadeEntry013d2490 { /* derived name */
};

/* derived name: the owner of this unit's fading states (FUN_00f9ab50, 0xfa0581) */
struct FadeOwner00fba4b0 : FadeOwnerOf<Object016bfea0> { /* derived name */
};

/* derived names: the class of the vtable at 0x16d3ef8
 * (config/vtables.derived.base.txt; made by FUN_00f9ab50), the fading state of
 * tlg_game_fade013d2490.h in this unit's copy: slot 2 (FUN_013dfda0) begins a
 * fade in, slot 5 (FUN_013e15f0) is one update, slot 6 (FUN_013e16d0) poses the
 * target's entries while it runs; slot 3 is the shared empty body
 * FUN_001af750 and slot 4 is pure (__cxa_pure_virtual). The constructor,
 * inlined into its maker, stores the model, the owner, the entries' array
 * with its lock word, a Name, 16 bytes at +0x40, the model's address plus
 * 0x1c4 at +0x50, the state 2 and 16 bytes from +0x5c (the level, the int
 * and the two lengths), then sizes the entries to the target's count. Its
 * complete destructor 0x13e3c00 releases the Name, then the entries' block; the
 * deleting one 0x13e3ca0 is the compiler's. */
class Object016d3ef8 /* derived name */
{
  public:
    /* inlined into the constructors of the classes over it (FUN_013e2990):
     * the four ones at +0x40 and the level, the one after it and the two
     * lengths of a half are stored as two vectors */
    Object016d3ef8(Object016bfea0 *model, FadeOwner00fba4b0 *owner, const Name &name,
                   void *unknown50)
        : model(model), owner(owner), unknown30(name), unknown40(1.0f), unknown44(1.0f),
          unknown48(1.0f), unknown4c(1.0f), unknown50(unknown50), state(2), level(1.0f),
          unknown60(1.0f), fadeIn(0.5f), fadeOut(0.5f)
    {
        entries.resize(owner->target->count);
    }

    virtual ~Object016d3ef8();
    virtual void slot2();     /* derived name: FUN_013dfda0 (func_00fba4b0.cpp) */
    virtual void slot3();     /* derived name: FUN_001af750, not traced */
    virtual void slot4() = 0; /* derived name: pure here */
    virtual void slot5();     /* derived name: FUN_013e15f0 (leaf_013e15f0.cpp) */
    virtual void slot6();     /* derived name: FUN_013e16d0 (func_00fba4b0.cpp) */

    /* this unit's copy of the fade's large update (FUN_013d0470's; nonzero
     * when it has run), not written */
    int FUN_013e0310(); /* derived name */

    /* +0x8: the unit's own model (FUN_00f96d50 hands its own object to the
     * maker, 0xf974d0) */
    Object016bfea0 *model;
    FadeOwner00fba4b0 *owner;                 /* +0x10 */
    Array01343a80<FadeEntry00fba4b0> entries; /* +0x18 */
    Name unknown30;                           /* +0x30 */
    u8 unknown34[0xc];
    float unknown40; /* +0x40: 1.0f from the constructor */
    float unknown44; /* +0x44: 1.0f from the constructor */
    float unknown48; /* +0x48: 1.0f from the constructor */
    float unknown4c; /* +0x4c: 1.0f from the constructor */
    void *unknown50; /* +0x50: the model's address plus 0x1c4 (the constructor) */
    int state;       /* +0x58: 1 fading in, 2 full, 3 fading out, 0 off */
    float level;     /* +0x5c */
    float unknown60; /* +0x60: 1.0f from the constructor */
    float fadeIn;    /* +0x64: the fade-in's length */
    float fadeOut;   /* +0x68: the fade-out's length */
    int unknown6c;   /* +0x6c: cleared by the update */
};

#endif
