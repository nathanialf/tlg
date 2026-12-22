/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"

/* derived names: Object016a8b00 (tlg_game_object016a8b00.h) as FUN_00367980
 * reads it: the node at +0x28 (Object01343880's), a word at +0x30 and the
 * counted reference at +0x38; FUN_003672f0 is its slot 7's body */
struct Object003672f0 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Object016b85e0 *node; /* +0x28 */
    int unknown30;        /* +0x30 */
    u8 unknown34[0x4];
    Object016b9108 *held38; /* +0x38 */
};

int FUN_003672f0(
    Object003672f0 *self); /* derived name: nonzero when it ran (FUN_00367980 tests it) */

extern Type00503fb0 *D_57db6d8; /* derived name: the component's type */

/* derived name: the step handed on to the object at +0x38 with the node's
 * component of the type at 0x57db6d8, not traced */
void FUN_00365d90(Object016b9108 *object, Object01343880 *component, float step);

/* derived name: while the word at +0x30 is set and slot 7's body ran, the
 * object at +0x38 is stepped with the node's component of the type at
 * 0x57db6d8 (none without a node); always 1 */
int FUN_00367980(Object016b9108 *object, void *argument) /* derived name */
{
    Object003672f0 *self = static_cast<Object003672f0 *>(object);
    if (self->unknown30) {
        float time = *static_cast<const float *>(argument);
        if (FUN_003672f0(self) && self->held38) {
            Object01343880 *component = self->node ? self->node->component(D_57db6d8) : 0;
            FUN_00365d90(self->held38, component, time);
        }
    }
    return 1;
}
