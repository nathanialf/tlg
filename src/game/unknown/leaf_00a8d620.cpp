/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"

/* derived name: the messages queued in the controller's receiver released,
 * when the controller and its receiver are there */
static inline void releaseTarget(Object016b2930 *self) /* derived name */
{
    if (Controller00471a40 *controller = self->controller.get()) {
        if (Object016bdb18 *target = controller->target())
            FUN_01367fa0(target);
    }
}

void FUN_0042d100(Object016a9990 *self); /* derived name */

/* slot 7 (the vtables at 0x16a9ba8 and 0x16b2930): the receiver's messages,
 * then the base class's slot 7 (FUN_0042d100, 629 bytes, not written) as a
 * tail call. A free function: the slot's own name, Object01343880's,
 * resolves to 0x1af750 */
void FUN_00a8d620(Object016b2930 *self) /* derived name */
{
    releaseTarget(self);
    FUN_0042d100(self);
}

/* slot 8 (FUN_00a8d6f0): the same before the base class's slot 8 */
void Object016b2930::slot8()
{
    releaseTarget(this);
    Object016a9990::slot8();
}
