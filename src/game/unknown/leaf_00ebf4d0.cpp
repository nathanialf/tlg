/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00f0e560.h"

/* derived names: the destructor of the class whose vtable is at 0x16beae0
 * (tlg_game_object00f0e560.h), 0xebf4d0; the deleting one 0xebf580. It gives
 * the entry's handle back when it holds one (releaseSound), tells its owner
 * (+0x20) there is one fewer, then the base takes it out of its list. */
Object016beae0::~Object016beae0()
{
    releaseSound();
    owner->count84--;
}

/* derived names: empty; defined here, out of line (tlg_game_object00f0e560.h) */
SoundHandle::~SoundHandle() {}
