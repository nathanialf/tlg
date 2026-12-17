/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_log.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c29c00.h"

/* DecalGroup's removal of a decal (tlg_game_object00c29c00.h) */
void Object00c29c00::removeDecal(unsigned index)
{
    if (index < Decal.size()) {
        Decal.removeAt(index);
    } else {
        FUN_00c831d0(this, "index out of range\n");
    }
}
