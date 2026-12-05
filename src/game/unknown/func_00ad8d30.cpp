/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3b08.h"

/* the two name tables at 0x17ac700 and the parameter table at 0x582d4c0
 * (FUN_01358c30 binds its names), and the count of live objects */
extern NameTable016cb108 D_17ac700[2];
extern Parameter01358c30 D_582d4c0[1];
extern int D_582d4a0;

/* 0xad8d30: the base made, the own members empty, then the tables handed
 * to the base (the first object binds their names) */
Object016b3b08::Object016b3b08(const Name &name)
    : Base016b3b08(name), unknown19c(0), unknown1a0(0), unknown1a8(0)
{
    attachParameters(5, D_17ac700, 2, D_582d4c0, 1, &D_582d4a0);
}
