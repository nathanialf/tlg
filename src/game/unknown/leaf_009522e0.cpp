/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00952820.h"
#include "tlg_game_object016b85e0.h"

extern const Type00503fb0 *D_581fa40; /* derived name: a second type of the object */

/* derived name: FUN_00952820 appends a reference to the array (tlg_game_array.h's
 * push; the growth is the header's); the body is FUN_001b59d0's byte for byte.
 * Never inlined (D106): the base's two call sites are calls in FUN_009522e0
 * (0x9523d6, 0x952443), its only references (xref.py) */
NOINLINE void FUN_00952820(Array05943280<Ref00503fb0<Object016b8db8>> *array,
                           const Ref00503fb0<Object016b8db8> &value)
{
    array->push(value);
}

/* FUN_009522e0: the object as one of the type at 0x5945418 (null when it
 * is not one): when what its +0x38 points to is set, has a count at +0x30,
 * neither bit 0 nor bit 8 of its flags at +0x38 and a node whose int at
 * +0x21c is not zero, and the object is also of the type at 0x581fa40, a
 * reference to it is appended to the array (FUN_00952820, called with a
 * temporary reference); returns 1. Its callers are not traced. */
int FUN_009522e0(Object016b9108 *object, Array00952820 *objects) /* derived name */
{
    Object016b8db8 *typed = Object016b8db8::cast(object);
    Target016b8db8 *owner = typed->unknown38;
    if (owner && owner->unknown30 != 0 && !(owner->flags38 & 0x101)) {
        Object016b85e0 *node = owner->node;
        if (node && node->unknown21c != 0 && object && object->isKindOf(D_581fa40))
            FUN_00952820(objects, Ref00503fb0<Object016b8db8>(typed));
    }
    return 1;
}
