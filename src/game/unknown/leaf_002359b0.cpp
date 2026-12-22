/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object002359b0.h"
#include "tlg_game_object016a7978.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016aad98.h"
#include "tlg_game_target002359b0.h"

/* derived name: the target of an object of kind 8 (Object016aad98's, read
 * as it is) or of kind 2 (the condor's, read through a counted reference)
 * given the pair and the two floats and its state made 2, and the owner's
 * +0x52c set. The object is taken as of its class unchecked (the cast's
 * null not tested: `cmovne rsi, rax; mov rbx, [rsi+0x128]`). */
void FUN_002359b0(Object016a7978 *owner, Object002359b0 *object, const Pair002359b0 &pair, float x,
                  float y) /* derived name */
{
    if (!object)
        return;
    Target002359b0 *target;
    if (object->kind == 2)
        target = Object016a8430::cast(object)->target().get();
    else if (object->kind == 8)
        target = Object016aad98::cast(object)->target();
    else
        return;
    if (target) {
        target->record->color = pair;
        target->record->colorShiftTime = Float2(x, y);
        target->state = 2;
        owner->unknown52c = 1;
    }
}

/* derived name: the target of an object of kind 8 or 2 (as FUN_002359b0
 * finds it) has its state made 0 and the owner's +0x52c cleared */
void FUN_00230ed0(Object016a7978 *owner, Object002359b0 *object) /* derived name */
{
    if (!object)
        return;
    Target002359b0 *target;
    if (object->kind == 2)
        target = Object016a8430::cast(object)->target().get();
    else if (object->kind == 8)
        target = Object016aad98::cast(object)->target();
    else
        return;
    if (target) {
        target->state = 0;
        owner->unknown52c = 0;
    }
}
