/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object00b0a9f0.h"

extern const Type00503fb0
    *D_5814678; /* derived name: the mover's type (tlg_game_mover0059d4e0.h) */

/* derived names: the mover's mark at +0xf0, as this function reads it */
struct Mover00b0ac30 : Object01343880 { /* derived name */
    u8 unknown34[0xbc];
    Mark00b0a9f0 unknownf0; /* +0xf0 */
};

/* derived names: the third entry of the tables (0x16b4930, 0x5802f98): when
 * the reference's owner has its node and the node a component of the type
 * the pointer at 0x5814678 holds, the object's offset becomes that
 * component's mark at +0xf0 and FUN_00b0a9f0 runs on the object (a tail
 * call). */
void FUN_00b0ac30(Object00b0a9f0 *self, const Reference00b0a9f0 *reference) /* derived name */
{
    if (const Owner00b0a9f0 *owner = reference->owner) {
        if (Object016b85e0 *body = owner->body) {
            Mover00b0ac30 *mover = static_cast<Mover00b0ac30 *>(body->component(D_5814678));
            if (mover) {
                self->offset = mover->unknownf0;
                FUN_00b0a9f0(self, reference);
            }
        }
    }
}
