/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"

/* derived name: the reader made with its words at +0x14 and +0x18. No
 * address in the base: the link inlines it at every site. */
ArgumentReader00c8c290::ArgumentReader00c8c290(lua_State *state_, int argument, int unknown14_,
                                               int unknown18_)
    : state(state_), unknown8(0), unknown14(unknown14_), unknown18(unknown18_)
{
    index = argument -
            (int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
}
