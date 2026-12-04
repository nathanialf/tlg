/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0135f9e0.h"

/* FUN_0135f9e0: a reference to the object appended to the array at +0x28
 * (the array's append, FUN_0138e360, called with a temporary reference);
 * the index is not used */
void Object0135f9e0::add(Object016b9108 *object)
{
    objects.add(Ref00503fb0<Object016b9108>(object));
}
