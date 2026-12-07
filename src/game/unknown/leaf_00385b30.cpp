/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record0134e060.h"

/* FUN_00385b30, the record's constructor (tlg_game_record0134e060.h), built
 * by FUN_0037e6a0 and FUN_003806f0 (Record00385d30's neighbour): the
 * fields cleared, then the first array emptied with room for 16 vectors.
 * The second array's elements and the fields' use are not traced. */
Record0134e060::Record0134e060() : unknown30(0), unknown78(0)
{
    vectors.clear(16);
}
