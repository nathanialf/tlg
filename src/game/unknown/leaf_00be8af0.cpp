/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00be8af0.h"

/* derived name: Object00be8af0::remove (tlg_game_object00be8af0.h) */
void Object00be8af0::remove(Object016b9108 *object, unsigned kind)
{
    Array05943280<Ref00503fb0<Object016b9108>> &list = lists[kind];
    int index = list.indexOf(Ref00503fb0<Object016b9108>(object));
    if (index != -1)
        list.removeAt(index);
}
