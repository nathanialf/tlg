/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object01499f70.h"

/* derived names: a render target view's serial, the render target made again
 * first (FUN_0131f630) when the resource's serial is not the view's (the
 * view's reloaded after the call); slot 3 of the vtable at 0x16d7ff8 (its
 * pointer at 0x16d8020), stored by FUN_00b997d0, FUN_00b9ced0, FUN_00bbc0d0,
 * FUN_00bc28f0, FUN_00bc3da0 and FUN_00bd8040. */
long FUN_01499f70(Object01499f70 *self) /* derived name */
{
    if (self->serial != self->resource->serial)
        FUN_0131f630(self);
    return self->serial;
}
