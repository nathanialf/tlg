/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016caee0.h"

Object016caee0::~Object016caee0() {}

void Object016caee0::FUN_0139edd0(Array05943280<int> &array) /* derived name */
{
    array.clear(0);
}

void Object016caee0::FUN_01354a60(Array05943280<Element01354a60> &array,
                                  unsigned size) /* derived name */
{
    array.resize(size);
}

void Object016caee0::FUN_01354960(Array05943280<Element01354a60> &array,
                                  const Array05943280<Element01354a60> &other) /* derived name */
{
    array.assignOwned(other);
}
