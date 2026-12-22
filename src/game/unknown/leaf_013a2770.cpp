/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d06d0.h"

/* derived name: the constructor (tlg_game_object016d06d0.h): its base
 * Object016b9108 is built from the name passed on, the Name and the arrays
 * start empty; then the body: the flags and the pass's mark cleared, each
 * array emptied (its references released one by one, the block reallocated to
 * nothing), the hash cleared. */
Object016d06d0::Object016d06d0(const Name &name) : Object016b9108(name)
{
    flags30 = 0;
    hasCustomZPass = 0;
    params.clear();
    textures.clear();
    hash = 0;
}
