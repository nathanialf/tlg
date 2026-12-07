/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record00c03530.h"

Record00c03530::Record00c03530(void *source, Device583950 *target, Handler583950 *callbacks)
    : DeviceOwner583950(fourCharCode('X', 'F', 'O', 'C'), 0, 0, source, callbacks, 0, target)
{
    list.clear(64);
}
