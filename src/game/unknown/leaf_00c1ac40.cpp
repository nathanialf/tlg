/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8040.h"

/* derived names: slot 5 of the vtable at 0x16b8040 (its pointer at
 * 0x16b8078), FUN_00c1ac40: the behaviour opened (FUN_00c1a0c0), then, when
 * there is one, its own slot 5 called with the context, a tail call (both
 * are behaviour nodes: registered BhvModule and BhvModuleImplementation,
 * parent BhvNode, Base016b4560's slot 5). */
void Object016b8040::slot5(Context016b4560 *context)
{
    openBehavior();
    if (behavior50.get())
        behavior50.get()->slot5(context);
}
