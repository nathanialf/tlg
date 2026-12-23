/* src/include/tlg_game_object016d3908.h: the class whose vtable is at
 * 0x16d3908, the fading state of one unit of the game region
 * (tlg_game_fade013d2490.h; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D3908_H
#define TLG_GAME_OBJECT016D3908_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived name: this unit's fade entry: one element type per unit, as the
 * base holds one resize of an array of them per unit */
struct FadeEntry00f509e0 : FadeEntry013d2490 { /* derived name */
};

/* derived names: the class of the vtable at 0x16d3908
 * (config/vtables.derived.base.txt; made by FUN_00f2c5d0), the fading state of
 * tlg_game_fade013d2490.h in this unit's copy: slot 2 (FUN_013cf950) begins a
 * fade in, slot 5 (FUN_013d2490) is one update, slot 6 (FUN_013d2570) poses the
 * target's entries while it runs; slot 3 is the shared empty body
 * FUN_001af750 and slot 4 is pure (__cxa_pure_virtual). The constructor,
 * inlined into its maker, stores the model, the owner, the entries' array
 * with its lock word, a Name, 16 bytes at +0x40, the model's address plus
 * 0x1c4 at +0x50, the state 2 and 16 bytes from +0x5c (the level, the int
 * and the two lengths), then sizes the entries to the target's count. Its
 * complete destructor 0x13d2b70 releases the Name, then the entries' block; the
 * deleting one 0x13d2c10 is the compiler's. */
class Object016d3908 /* derived name */
{
  public:
    virtual ~Object016d3908();
    virtual void slot2();     /* derived name: FUN_013cf950 (func_00f509e0.cpp) */
    virtual void slot3();     /* derived name: FUN_001af750, not traced */
    virtual void slot4() = 0; /* derived name: pure here */
    virtual void slot5();     /* derived name: FUN_013d2490 (leaf_013d2490.cpp) */
    virtual void slot6();     /* derived name: FUN_013d2570 (func_00f509e0.cpp) */

    /* this unit's copy of the fade's large update (FUN_013d0470's; nonzero
     * when it has run), not written */
    int FUN_013d0470(); /* derived name */
    /* bit 1 of it for one entry (func_00f509e0.cpp) */
    void blendRotation(int index, int parent, const FadeEntry00f509e0 &entry,
                       float w); /* derived name */

    FadeModel013d4610 *model;                 /* +0x8 */
    FadeOwner013d2490 *owner;                 /* +0x10 */
    Array01343a80<FadeEntry00f509e0> entries; /* +0x18 */
    Name unknown30;                           /* +0x30 */
    u8 unknown34[0x1c];
    void *unknown50; /* +0x50: the model's address plus 0x1c4 (the constructor) */
    int state;       /* +0x58: 1 fading in, 2 full, 3 fading out, 0 off */
    float level;     /* +0x5c */
    float unknown60; /* +0x60: a factor of the update's weight (FUN_013d0470) */
    float fadeIn;    /* +0x64: the fade-in's length */
    float fadeOut;   /* +0x68: the fade-out's length */
    int unknown6c;   /* +0x6c: cleared by the update */
};

/* derived name: the fade's target entry of a joint, its position (+0x50)
 * and rotation (+0x60) computed from the model's pose on first use (joint()
 * of func_00fba4b0.cpp over this unit's fading state) */
static inline FadeTargetEntry013d2490 &joint(Object016d3908 *fade, const int &i) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[i];
    if (!entry.unknown90) {
        Object013cd320 &skeleton = *fade->model;
        const int index = target->unknown28[i];
        skeleton.FUN_013ce2d0(&entry.unknown50.unknown0, index, skeleton.poses);
        skeleton.FUN_013ce660(&entry.unknown50.unknown10, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

/* derived name: the lengths of a two-bone limb and its reach
 * (leaf_00f51a70.cpp) */
float FUN_00f51a70(Float4A &out, const Float4 &point, int lower, int upper, int root,
                   Object016d3908 *fade); /* derived name */

#endif
