/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016aa5d8.h"
#include "tlg_math.h"

/* the butterfly's flying states (func_004e7580.cpp) */
extern Name D_57d92c0; /* "BUTTERFLY_fly_start" */
extern Name D_57d92f0; /* "BUTTERFLY_fly_loop" */
extern Name D_57d92f4; /* "BUTTERFLY_fly_rest" */
extern Name D_57d92c4; /* "BUTTERFLY_fly_end" */

/* the product of two rotations (tlg_game_object00774560.h) */
void FUN_013439c0(Float4A *product, const Float4A *first, const Float4A *second); /* derived name */

/* derived names: slot 22 of the vtable at 0x16aa5d8: the base class's
 * position and rotation, then, in any of the four flying states (the name
 * at +0x11c), the position moved by the member's offset (its w the
 * offset's) and the rotation turned by the member's. */
void Object016aa5d8::slot22(void *argument, Float4A *position, Float4A *rotation, float step)
{
    Object016aaa40::slot22(argument, position, rotation, step);
    if (unknown11c == D_57d92c0 || unknown11c == D_57d92f0 || unknown11c == D_57d92f4 ||
        unknown11c == D_57d92c4) {
        *position = Float4A(position->x + member260.offset.x, position->y + member260.offset.y,
                            position->z + member260.offset.z, member260.offset.w);
        Float4A product;
        FUN_013439c0(&product, &member260.rotation, rotation);
        *rotation = product;
    }
}
