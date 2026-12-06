/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object01372e50.h"

/* FUN_008a97f0: the append (tlg_game_array.h's push; the growth is the
 * header's) of an array of Object016cc378 (tlg_game_object01372e50.h), a
 * function of its own in the executable: the member instantiated here. The
 * element's copy is the implicit one: the vtable, the four references raised
 * in turn and the eight bytes at +0x28. Called from 3 sites in 3 functions
 * (FUN_00886dc0, FUN_0088b4e0, FUN_008a4490). */
template void Array05943280<Object016cc378>::push(const Object016cc378 &);
