/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_namedobjects0072cf70.h"
#include "tlg_game_object016ac7c8.h"

/* derived names: whether an object of the character's table has the name given
 * (FUN_007204d0, FUN_00742080): the object's own name, not the entry's */
int CustomProxyExt::FUN_0072cf70(const Name &name) const /* derived name */
{
    NamedObjects0072cf70 objects(namedObjects);
    for (objects.advance(); objects.current(); objects.advance())
        if ((*objects.current())->name == name)
            return 1;
    return 0;
}
