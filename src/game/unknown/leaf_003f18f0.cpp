/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016a9518.h"

struct Owner00c57870;  /* derived name */
struct Record002c4210; /* derived name: leaf_002c4210.cpp */

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00ad11a0.cpp) */
extern Type00503fb0 *D_57cb390; /* derived name: the volume's type (leaf_002b0b70.cpp) */
extern u64 D_57cb848;           /* derived name: the key looked up (leaf_002c4210.cpp) */

Record002c4210 *FUN_00c57870(Owner00c57870 *owner, u64 key, int unknown2); /* derived name */
/* derived names: whether the object may take the node a name names
 * (0x24f bytes, not written); the object made to take it with the state
 * (0x50a bytes, not written); the node handed to the object at +0x138
 * with a name (0x154 bytes, not written) */
int FUN_00abb480(Object003319f0 *object, const Name *name);
void FUN_00abb6d0(Object003319f0 *object, Object016b85e0 *target, State003f4010 *state);
void FUN_00aaac60(void *owner, Object016b85e0 *node, const Name *name, int unknown3,
                  float unknown4);

// NONMATCHING: 8/251 in the module, 924 bytes against 978: the base reads the type D_5939080
// before the argument's fields, keeps `this` in r13, and has the holder's test and the call of
// FUN_00abbfd0 twice, once after the walk found the target and once after it did not; here the
// target is merged first (one test, one call) and `this` is spilled
int Object016a9518::slot7(void *argument)
{
    const Argument003f4010 *context = static_cast<Argument003f4010 *>(argument);
    Object003319f0 *object = context->object;
    IdHolder00abbfd0 *holder = context->holder;
    State003f4010 *state = context->state;
    Object016b85e0 *target = findNamed<Object016b85e0>(state->target28, D_5939080);
    if (!holder || !FUN_00abbfd0(holder, names28.begin(), names28.size(), 1))
        return 1;
    if (target) {
        int listed = 0;
        if (object && object->unknown28 && FUN_00c57870(object->unknown28, D_57cb848, 0)) {
            Holder003319f0 *children = object->holder;
            for (unsigned i = 0; i < children->children.size(); ++i) {
                Object016b85e0 *child = children->children.at(i);
                if (!child->isKindOf(D_57cb390))
                    continue;
                Object016a7ea8 *volume = static_cast<Object016a7ea8 *>(child);
                if (volume->name210 == name40) {
                    if (!volume->unknown29c || (volume->flags288 & 0x20))
                        listed = volume->names250.find(state->target28) >= 0;
                    break;
                }
            }
        }
        const int takes = FUN_00abb480(object, &target->name);
        if (listed && takes) {
            FUN_00abb6d0(object, target, state);
            object->target5b0 = state->target28;
            object->value5bc = state->value2c;
            state->unknown94 = 0;
            return 0;
        }
        object->names.add(name44);
        if (state->name24.index) {
            if (Object016b85e0 *node = findNamed<Object016b85e0>(state->name24, D_5939080))
                FUN_00aaac60(object->unknown138, node, &name48, 0, 0.0f);
            state->name24.release();
        }
    } else {
        object->names.add(name44);
    }
    state->unknown94 = 0;
    return 0;
}
