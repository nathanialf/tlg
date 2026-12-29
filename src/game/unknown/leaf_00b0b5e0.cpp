/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00b0a9f0.h"
#include "tlg_game_vector.h"

extern const Type00503fb0
    *D_5814678; /* derived name: the mover's type (tlg_game_mover0059d4e0.h) */

extern Vector4 D_58312b0; /* derived name */

/* derived names: when the reference's owner has its node and the node a
 * component of the type the pointer at 0x5814678 holds, and the limit of
 * the reference's record (the float at +0x48, 0.2 without a record) is not
 * below the component's float at +0x1b4, the object's four values at +0x20
 * become those at 0x58312b0. Called through a pointer only. */
void FUN_00b0b5e0(Object00b0a9f0 *self, Reference00b0a9f0 *reference) /* derived name */
{
    if (const Owner00b0a9f0 *owner = reference->owner) {
        if (Object016b85e0 *body = owner->body) {
            Mover0059d4e0 *mover = static_cast<Mover0059d4e0 *>(body->component(D_5814678));
            if (mover) {
                const float limit = reference->limits ? reference->limits->unknown48 : 0.2f;
                if (limit >= mover->unknown1b4)
                    self->unknown20 = Float4A(D_58312b0);
            }
        }
    }
}
