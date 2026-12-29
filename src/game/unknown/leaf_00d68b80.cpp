/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c81c0.h"

/* derived name: the object's reference made for the call, the array
 * searched and appended to under it, dropped before the flag is set */
void Object016c81c0::add(Object016b9108 *object)
{
    if (object == 0)
        return;
    link(Ref00503fb0<Object016b9108>(object));
    flags |= 1;
}
