/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objects057c9390.h"

/* derived name: a Navmesh appended to the record's array at +0x98
 * (tlg_game_array.h's push, the value passed in a register and stored as it
 * came). Its only caller is the creator FUN_00908970, with the record at
 * +0x18 of the object at 0x57c9390 and the new Navmesh. */
void FUN_009113f0(Objects057c9390 *self, Object016b0b80 *navmesh) /* derived name */
{
    self->objects98.push(navmesh);
}
