/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: the last of the callbacks at 0x21c600 to 0x21c670, which
 * FUN_001bd010 appends as {15, its address, 0} (lea at 0x1d35bb). It gives
 * the meshes' skin dynamics their buffers from what the others keep
 * (0x57ca6b0 to 0x57ca6d0). Its three arguments are not read */
// NONMATCHING: a draft from the head: 0x21c670 to 0x21c739 of a function that ends at 0x21d208 (2,968 bytes). Next: 0x21c739,
// the pair FUN_0021c620 keeps tested, then the loop over its names (0x21c790 to 0x21cb7c)
void FUN_0021c670(void *, void *, void *) /* derived name */
{
    const Name limit("skinDynamicsLimit");
    const Name ratio("skinDynamicsRatio");
    const Name speed("skinDynamicsSpeed");
    const Name hardness("skinDynamicsHardness");
}
