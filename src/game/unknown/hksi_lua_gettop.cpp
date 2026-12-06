/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_gettop.h"

/* the count of the running function's stack slots: the top less the frame's
 * base (`sub; shr 4` where it is inlined, 0x470dc5). No copy is kept in the
 * executable. */
int hksi_lua_gettop(lua_State *s)
{
    return s->top - s->base;
}
