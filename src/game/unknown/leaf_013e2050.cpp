/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ca608.h"

/* derived name: slot 2 of Object016ca608 (tlg_game_object016ca608.h): the base's
 * slot 2, then the vector at +0x510 cleared */
void Object016ca608::slot2()
{
    Object016d3ef8::slot2();
    unknown510 = _mm_setzero_ps();
}
