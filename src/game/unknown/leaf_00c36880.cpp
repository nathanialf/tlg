/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_value00c36880.h"

extern Type00503fb0 *D_59488e8; /* derived name: RenderViewport's type (leaf_00e10cd0.cpp) */

/* derived name: set up with the mode, the sizes, the int and the reference,
 * then kept in the owner's next slot and returned; in the module the link
 * knows FUN_00d42e00 only reads the reference, so the copy's pointer is not
 * read again after it */
Value00c36880 *FUN_00c36880(Object00c324b0 *owner, const Name &name, int mode, int width,
                            int height, int unknown54, AtomicRef0045c470<Object016b9108> reference)
{
    Value00c36880 *value =
        static_cast<Value00c36880 *>(FUN_00cbc5a0(D_5945a38, D_59488e8, name, 0));
    FUN_00d42e00(value, mode, width, height, unknown54, reference);
    owner->viewports[owner->viewportCount++].set(value);
    return value;
}
