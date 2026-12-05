/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab6b0.h"

/* the seven name tables at 0x17a82b0 and the parameter table at 0x57fb6f0
 * (FUN_01358c30 binds its names), and the count of live objects */
extern NameTable016cb108 D_17a82b0[7];
extern Parameter01358c30 D_57fb6f0[1];
extern int D_57fb698;

/* 0x57c270: the base made, the own members empty, then the tables handed
 * to the base (the first object binds their names) */
Object016ab6b0::Object016ab6b0(const Name &name)
    : Base016ab6b0(name), unknown198(0), unknown1a0(), unknown1c0(0)
{
    attachParameters(3, D_17a82b0, 7, D_57fb6f0, 1, &D_57fb698);
}
