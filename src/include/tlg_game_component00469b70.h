/* src/include/tlg_game_component00469b70.h: the component of the type
 * D_57d4a68 points to, as the script function FUN_00469b70 and the lookup
 * FUN_0045cb70 read it (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_COMPONENT00469B70_H
#define TLG_GAME_COMPONENT00469B70_H

#include "tlg_math.h"
#include "tlg_game_counted004b5ff0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00abc3b0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the record at +0x390 of the component, its kind at +0x10
 * (10: a weapon given to it is not put under a named holder, FUN_00467c20) */
struct Record00469b70 { /* derived name */
    u8 unknown0[0x10];
    int kind; /* +0x10 */
};

/* derived names: the component of the type D_57d4a68 points to: its
 * position at +0x240, the counted reference FUN_0045c470 sets at +0x358,
 * the node at +0x360, the part at +0x378, the record at +0x390 and the name
 * at +0xa78 of the component whose node takes its weapon (FUN_00467c20) */
struct Component00469b70 : Object01343880 { /* derived name */
    u8 unknown34[0x208];
    Float4A position; /* +0x240 */
    u8 unknown250[0x108];
    AtomicRef0045c470<Object016b9108> unknown358; /* +0x358 */
    Object016b85e0 *unknown360;                   /* +0x360 */
    u8 unknown368[0x10];
    Object00abc3b0 *part; /* +0x378 */
    u8 unknown380[0x10];
    Record00469b70 *unknown390; /* +0x390 */
    u8 unknown398[0x47c - 0x398];
    /* +0x47c: how it died, 0 while it lives (as the soldiers FUN_00ab0250 lists,
     * 0xab058e; leaf_00ad11a0.cpp's deadType). volatile:
     * every read is made, FUN_00ac2b90 reads it twice with nothing between (0xac2bcf) */
    volatile int unknown47c;
    u8 unknown480[0x4];
    /* +0x484: set once FUN_0046eed0 has chosen the point at +0xa5c */
    bool pointChosen; /* derived name */
    u8 unknown485[0xa5c - 0x485];
    /* +0xa5c: which of the condor's eight points (D_57d54f0) is nearest the
     * node, -1 for none (FUN_0046eed0) */
    int nearestPoint; /* derived name */
    u8 unknowna60[0xa78 - 0xa60];
    Name holderName; /* +0xa78 */
};

static_assert(__builtin_offsetof(Component00469b70, unknown47c) == 0x47c, "the field's offset");

/* the object FUN_0045c470 sets the component's reference to: a class of its
 * own over the counted one (the pointer is converted before the exchange:
 * AtomicRef0045c470's set) */
class Value0045c470 : public Object016b9108 /* derived name */
{
};

/* derived name: sets the counted reference at +0x358 of the component, by
 * compare-and-swap (leaf_0045c470.cpp) */
void FUN_0045c470(Component00469b70 *self, Value0045c470 *value);

/* derived name: the object of the source held by the part's slot of the
 * ended index, when the source is named `name` (any for 0), of the type
 * D_57d8258 points to, passes its check and is within 0.5 of the component
 * (leaf_0045cb70.cpp) */
Object016b9108 *FUN_0045cb70(Component00469b70 *component, unsigned name);

#endif
