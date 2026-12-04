/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_002359b0: the type walk's ending flag (`mov sil, 1 ... cmovne`, cookbook 11750, an open class) and the order of the two kindOf walks. */
#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016aad98.h"
#include "tlg_game_target002359b0.h"

extern Type00503fb0 *D_57da568; /* derived name: Object016aad98's type */
extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */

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
 * +0x52c set. The object is taken as of its class unchecked (kindOf's
 * null not tested: `cmovne rsi, rax; mov rbx, [rsi+0x128]`). */
void FUN_002359b0(Owner002359b0 *owner, Object002359b0 *object, const Pair002359b0 &pair, float x,
                  float y) /* derived name */
{
    if (!object)
        return;
    Target002359b0 *target;
    if (object->kind == 8)
        target = static_cast<Object016aad98 *>(kindOf(object, D_57da568))->target();
    else if (object->kind == 2)
        target = static_cast<Object016a8430 *>(kindOf(object, D_57cc6c8))->target().get();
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
