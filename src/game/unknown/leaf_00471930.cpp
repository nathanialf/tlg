/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_value004af700.h"

/* derived names: a virtual slot (its address at 0x16a9c08 in a vtable not
 * named yet) of a component: on its node's first component of the type
 * D_5814678 points to (found under the node's read lock, component()), the pointer at +0xc00 is cleared, the two values at
 * +0xc10 and +0xc20 set from the one at 0x5814ca0 (member by member, as
 * Value004af700::set copies) and the int at +0xc30 cleared; then the
 * component and the float are handed on to FUN_00a8e090 (a tail call). */
struct Component00471930 : Component00503fb0 { /* derived name */
    u8 unknown34[0xbcc];
    void *unknownc00; /* +0xc00 */
    u8 unknownc08[0x8];
    Value004af700 unknownc10; /* +0xc10 */
    Value004af700 unknownc20; /* +0xc20 */
    int unknownc30;           /* +0xc30 */
};

extern Type00503fb0 *D_5814678; /* derived name: the component's type */
extern Value004af700 D_5814ca0; /* derived name */

void FUN_00a8e090(Component00503fb0 *self, float value); /* derived name */

void FUN_00471930(Component00503fb0 *self, float value) /* derived name */
{
    if (Object016b85e0 *node = self->node) {
        if (Component00471930 *component =
                static_cast<Component00471930 *>(node->component(D_5814678))) {
            component->unknownc00 = 0;
            component->unknownc10.set(D_5814ca0);
            component->unknownc20.set(D_5814ca0);
            component->unknownc30 = 0;
        }
    }
    FUN_00a8e090(self, value);
}
