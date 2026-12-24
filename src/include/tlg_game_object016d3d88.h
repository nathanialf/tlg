/* src/include/tlg_game_object016d3d88.h: the class whose vtable is at
 * 0x16d3d88, a base of game classes (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT016D3D88_H
#define TLG_GAME_OBJECT016D3D88_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_fademodel00f844f0.h"
#include "tlg_game_name.h"
#include "tlg_types.h"

/* derived name: this unit's fade entry: one element type per unit, as the
 * base holds one resize of an array of them per unit */
struct FadeEntry00f84b30 : FadeEntry013d2490 { /* derived name */
};

/* derived names: the class of the vtable at 0x16d3d88
 * (config/vtables.derived.base.txt; made by FUN_00f71bc0), the fading state of
 * tlg_game_fade013d2490.h in this unit's copy: slot 2 (FUN_013d9150) begins a
 * fade in, slot 5 (FUN_013d8910) is one update, slot 6 (FUN_013d89f0) poses the
 * target's entries while it runs; slot 3 is the shared empty body
 * FUN_001af750 and slot 4 is pure (__cxa_pure_virtual). The constructor,
 * inlined into its maker, stores the model, the owner, the entries' array
 * with its lock word, a Name, 16 bytes at +0x40, the class's own word of the
 * model at +0x50, the state 2 and 16 bytes from +0x5c (the level, the int
 * and the two lengths), then sizes the entries to the target's count. Its
 * complete destructor 0x13da020 releases the Name, then the entries' block; the
 * deleting one 0x13da0c0 is the compiler's. */
class Object016d3d88 /* derived name */
{
  public:
    /* FUN_013d6f30 holds it in line, as FUN_00ff6830 holds
     * Object016d5140's (tlg_game_object016d5140.h): the Name copied, four
     * 1.0f at +0x40, the level, the int and the two lengths from one
     * constant each (0x154a5f0, 0x154a600), then the entries sized. The
     * word is each derived class's own (+0x1e4 for FUN_013d6f30, 0x13d6faa;
     * +0x1e0, +0x1e8 and +0x1f0 in FUN_00f71bc0, 0xf74e52, 0xf750d4,
     * 0xf752c1), worked out before the base's members, as an argument */
    Object016d3d88(FadeModel00f844f0 *model, FadeOwner00f844f0 *owner, const Name &name, u32 *word)
        : model(model), owner(owner), unknown30(name), unknown40{1.0f, 1.0f, 1.0f, 1.0f},
          unknown50(word), state(2), level(1.0f), unknown60(1.0f), fadeIn(0.5f), fadeOut(0.5f)
    {
        entries.resize(owner->target->count);
    }

    virtual ~Object016d3d88();
    virtual void slot2();     /* derived name: FUN_013d9150 (func_00f84b30.cpp) */
    virtual void slot3();     /* derived name: FUN_001af750, not traced */
    virtual void slot4() = 0; /* derived name: pure here */
    virtual void slot5();     /* derived name: FUN_013d8910 (leaf_013d8910.cpp) */
    virtual void slot6();     /* derived name: FUN_013d89f0 (func_00f84b30.cpp) */

    /* this unit's copy of the fade's large update (FUN_013d0470's; nonzero
     * when it has run), not written */
    int FUN_013d7580(); /* derived name */

    FadeModel00f844f0 *model;                 /* +0x8 */
    FadeOwner00f844f0 *owner;                 /* +0x10 */
    Array01343a80<FadeEntry00f84b30> entries; /* +0x18 */
    Name unknown30;                           /* +0x30 */
    u8 unknown34[0xc];
    float unknown40[4]; /* +0x40: 1.0f each from the constructor */
    void *unknown50;    /* +0x50: the class's word of the model (the constructor's argument) */
    int state;          /* +0x58: 1 fading in, 2 full, 3 fading out, 0 off */
    float level;        /* +0x5c */
    float unknown60;    /* +0x60: 1.0f from the constructor (0x154a604) */
    float fadeIn;       /* +0x64: the fade-in's length */
    float fadeOut;      /* +0x68: the fade-out's length */
    int unknown6c;      /* +0x6c: cleared by the update */
};

#endif
