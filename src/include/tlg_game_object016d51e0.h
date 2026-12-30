/* src/include/tlg_game_object016d51e0.h: the class whose vtable is at
 * 0x16d51e0 and the class at 0x16c0bc0 built on it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D51E0_H
#define TLG_GAME_OBJECT016D51E0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_name.h"
#include "tlg_types.h"

/* derived name: this unit's fade entry: one element type per unit, as the
 * base holds one resize of an array of them per unit */
struct FadeEntry01015800 : FadeEntry013d2490 { /* derived name */
};

/* derived names: the model of this unit's fading states, the class whose
 * vtable is at 0x16c0b40 (its maker FUN_01006780 is the update of
 * tlg_game_object016c0b40.h's object): the node it moves with, null from the
 * constructor, and its frame from that node (zero and VECTOR_W from the
 * constructor) */
struct FadeModel01006780 : FadeModelBase013d4610 { /* derived name */
    u8 unknown194[0x1c0 - 0x194]; /* +0x194: in the tail padding of Object013cd320 */
    u8 unknown1c0[0x70];
    const Node013eb0a0 *node; /* +0x230 */
    u8 unknown238[0x68];
    /* +0x2a0: a point FUN_0100e910 reads (0x100e9ca) */
    Float4A unknown2a0;
    u8 unknown2b0[0x30];
    Frame016c1128 frame2e0; /* +0x2e0 */
};

/* derived names: the class of the vtable at 0x16d51e0
 * (config/vtables.derived.base.txt; made by FUN_01006780), the fading state of
 * tlg_game_fade013d2490.h in this unit's copy: slot 2 (FUN_013ed810) begins a
 * fade in, slot 5 (FUN_013eec60) is one update, slot 6 (FUN_013eed40) poses the
 * target's entries while it runs; slot 3 is the shared empty body
 * FUN_001af750 and slot 4 is pure (__cxa_pure_virtual). The constructor,
 * inlined into its maker, stores the model, the owner, the entries' array
 * with its lock word, a Name, 16 bytes at +0x40, the model's address plus
 * 0x1c4 at +0x50, the state 2 and 16 bytes from +0x5c (the level, the int
 * and the two lengths), then sizes the entries to the target's count. Its
 * complete destructor 0x13ef1a0 releases the Name, then the entries' block; the
 * deleting one 0x13ef240 is the compiler's. */
class Object016d51e0 /* derived name */
{
  public:
    virtual ~Object016d51e0();
    virtual void slot2();     /* derived name: FUN_013ed810 (func_01015800.cpp) */
    virtual void slot3();     /* derived name: FUN_001af750, not traced */
    virtual void slot4() = 0; /* derived name: pure here */
    virtual void slot5();     /* derived name: FUN_013eec60 (leaf_013eec60.cpp) */
    virtual void slot6();     /* derived name: FUN_013eed40 (func_01015800.cpp) */

    /* this unit's copy of the fade's large update (FUN_013d0470's; nonzero
     * when it has run), not written */
    int FUN_013ed980(); /* derived name */

    FadeModel01006780 *model;                 /* +0x8 */
    FadeOwner013d2490 *owner;                 /* +0x10 */
    Array01343a80<FadeEntry01015800> entries; /* +0x18 */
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

/* derived names: the class whose vtable is at 0x16c0bc0
 * (config/vtables.derived.base.txt; made by FUN_01006780 after
 * Object016d51e0's constructor), derived from Object016d51e0 with a Name at
 * +0x70. Its complete destructor FUN_013eeff0 (leaf_013ef1a0.cpp) releases
 * the Name, then runs the base's destructor; FUN_013ef0d0, slot 1, is the
 * deleting one. */
class Object016c0bc0 : public Object016d51e0 /* derived name */
{
  public:
    virtual ~Object016c0bc0();
    virtual void slot4(); /* derived name: FUN_0100e910 (leaf_01015a70.cpp) */

  private:
    Name unknown70; /* +0x70 */
};

#endif
