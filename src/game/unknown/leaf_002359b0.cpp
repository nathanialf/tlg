/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_002359b0: the two kinds' tests: the base tests 8 first, then 2 (no switch formed);
 * this build makes them a switch and tests 2 first, the blocks laid out after it (427 bytes for 396).
 * The walks and their flags are the base's (selnull-01, D98). */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016aad98.h"
#include "tlg_game_target002359b0.h"

/* derived names: the object FUN_002359b0 is given: its kind at +0x48
 * (8 an Object016aad98, 2 the condor) */
class Object002359b0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x24];
    int kind; /* +0x48 */
};

/* derived names: the caller's object: +0x52c set when a target is set */
struct Owner002359b0 { /* derived name */
    u8 unknown0[0x52c];
    int unknown52c; /* +0x52c */
};

/* derived name: the target of an object of kind 8 (Object016aad98's, read
 * as it is) or of kind 2 (the condor's, read through a counted reference)
 * given the pair and the two floats and its state made 2, and the owner's
 * +0x52c set. The object is taken as of its class unchecked (the cast's
 * null not tested: `cmovne rsi, rax; mov rbx, [rsi+0x128]`). */
void FUN_002359b0(Owner002359b0 *owner, Object002359b0 *object, const Pair002359b0 &pair, float x,
                  float y) /* derived name */
{
    if (!object)
        return;
    Target002359b0 *target;
    if (object->kind == 8)
        target = Object016aad98::cast(object)->target();
    else if (object->kind == 2)
        target = Object016a8430::cast(object)->target().get();
    else
        return;
    if (target) {
        target->record->pair = pair;
        target->record->unknown30 = x;
        target->record->unknown34 = y;
        target->state = 2;
        owner->unknown52c = 1;
    }
}

/* derived name: the target of an object of kind 8 or 2 (as FUN_002359b0
 * finds it) has its state made 0 and the owner's +0x52c cleared */
// NONMATCHING: mini (with func_00503fb0.cpp) 316 bytes against 322: FUN_002359b0's residual, the
// two kinds' tests made a switch that tests 2 first.
void FUN_00230ed0(Owner002359b0 *owner, Object002359b0 *object) /* derived name */
{
    if (!object)
        return;
    Target002359b0 *target;
    if (object->kind == 8)
        target = Object016aad98::cast(object)->target();
    else if (object->kind == 2)
        target = Object016a8430::cast(object)->target().get();
    else
        return;
    if (target) {
        target->state = 0;
        owner->unknown52c = 0;
    }
}
