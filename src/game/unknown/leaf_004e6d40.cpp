/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016aa5d8.h"
#include "tlg_math.h"
#include "tlg_game_rotationproduct.h"

/* the butterfly's flying states (func_004e7580.cpp) */
extern Name D_57d92c0; /* "BUTTERFLY_fly_start" */
extern Name D_57d92f0; /* "BUTTERFLY_fly_loop" */
extern Name D_57d92f4; /* "BUTTERFLY_fly_rest" */
extern Name D_57d92c4; /* "BUTTERFLY_fly_end" */

/* derived names: slot 22 of the vtable at 0x16aa5d8: the base class's
 * position and rotation, then, in any of the four flying states (the name
 * at +0x11c), the position moved by the member's offset (its w the
 * offset's) and the rotation turned by the member's. */
void Object016aa5d8::slot22(void *argument, Float4A *position, Quaternion *rotation, float step)
{
    Object016aaa40::slot22(argument, position, rotation, step);
    if (unknown11c == D_57d92c0 || unknown11c == D_57d92f0 || unknown11c == D_57d92f4 ||
        unknown11c == D_57d92c4) {
        *position = Float4A(
            position->x + member260.frame20.unknown0.x, position->y + member260.frame20.unknown0.y,
            position->z + member260.frame20.unknown0.z, member260.frame20.unknown0.w);
        Quaternion product;
        FUN_013439c0(&product.xyzw, &member260.frame20.unknown10.xyzw, &rotation->xyzw);
        *rotation = product;
    }
}
