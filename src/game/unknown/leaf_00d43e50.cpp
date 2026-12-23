/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"

/* derived names: registers a callback unless one of the same name is
 * there (the names compared with strcmp, the count read once before the
 * search: `mov ebx, [r12+0xd0]` serves the search and the append) */
void FUN_00d43e50(Member05938c40_38 *self, const char *name, int kind, Load00d43e50 function)
{
    const unsigned count = self->callbacks.size();
    for (unsigned i = 0; i < count; ++i)
        if (strcmp(name, self->callbacks.at(i).name) == 0)
            return;
    Callback00d43e50 callback = {name, kind, function};
    self->callbacks.push(callback);
}
