/* src/include/tlg_game_object016d5328.h: the class whose vtable is at
 * 0x16d5328, the fading state of one unit of the game region
 * (tlg_game_fade013d2490.h; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D5328_H
#define TLG_GAME_OBJECT016D5328_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_name.h"

/* derived name: this unit's fade entry: one element type per unit, as the
 * base holds one resize of an array of them per unit */
struct FadeEntry01025ef0 : FadeEntry013d2490 { /* derived name */
};

/* derived names: the class of the vtable at 0x16d5328
 * (config/vtables.derived.base.txt; made by FUN_013f18d0), the fading state of
 * tlg_game_fade013d2490.h in this unit's copy: slot 2 (FUN_013f2ea0) begins a
 * fade in, slot 5 (FUN_013f2ff0) is one update, slot 6 (FUN_013f30d0) poses the
 * target's entries while it runs; slot 3 is the shared empty body
 * FUN_001af750 and slot 4 is pure (__cxa_pure_virtual). The constructor,
 * inlined into its maker, stores the model, the owner, the entries' array
 * with its lock word, a Name, 16 bytes at +0x40, the model's address plus
 * 0x1c4 at +0x50, the state 2 and 16 bytes from +0x5c (the level, the int
 * and the two lengths), then sizes the entries to the target's count. Its
 * complete destructor 0x13f3260 releases the Name, then the entries' block; the
 * deleting one 0x13f3300 is the compiler's. */
class Object016d5328 /* derived name */
{
  public:
    /* inlined into the constructors of the classes over it (FUN_013f18d0):
     * the four ones at +0x40 and the level, the one after it and the two
     * lengths of a half are stored as two vectors; the entries sized
     * through the owner their block's header names (`movzx edx, byte
     * [rsi-0x10]; xor edi, edi; cmp edx, 0xa` at 0x13f19ea) */
    Object016d5328(FadeModel013d4610 *model, FadeOwner013d2490 *owner, const Name &name,
                   void *unknown50)
        : model(model), owner(owner), unknown30(name), unknown40(1.0f), unknown44(1.0f),
          unknown48(1.0f), unknown4c(1.0f), unknown50(unknown50), state(2), level(1.0f),
          unknown60(1.0f), fadeIn(0.5f), fadeOut(0.5f)
    {
        entries.resizeOwned(owner->target->count);
    }

    virtual ~Object016d5328();
    virtual void slot2();     /* derived name: FUN_013f2ea0 (func_01025ef0.cpp) */
    virtual void slot3();     /* derived name: FUN_001af750, not traced */
    virtual void slot4() = 0; /* derived name: pure here */
    virtual void slot5();     /* derived name: FUN_013f2ff0 (leaf_013f2ff0.cpp) */
    virtual void slot6();     /* derived name: FUN_013f30d0 (func_01025ef0.cpp) */

    /* this unit's copy of the fade's large update (FUN_013d0470's; nonzero
     * when it has run), not written */
    int FUN_013f1bc0(); /* derived name */

    FadeModel013d4610 *model;                 /* +0x8 */
    FadeOwner013d2490 *owner;                 /* +0x10 */
    Array01343a80<FadeEntry01025ef0> entries; /* +0x18 */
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
