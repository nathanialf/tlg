/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b32f80.h"

/* derived names: every navigation mesh tile in a cell released (FUN_00b26d00,
 * through the base's releaseMeshTilesInCell), then every tile cache tile
 * there (the cache's own collect and release, both inlined), at most 64 of
 * each. Called from FUN_0090d360. */
// NONMATCHING: the tile cache's releaseTile is not inlined (463 against 859 bytes in the
// whole module; it is local there, one call, in a loop); with it inlined (single unit,
// the cache part as a cache method) the rest of the shape was the base's except the cache
// pointer reload per iteration. The mesh half is equal in form (stack slot shared with the
// cache references: the mesh array lives in releaseMeshTilesInCell, which gives the base's frame).
void Object00b32f80::releaseTilesInCell(int tx, int ty)
{
    releaseMeshTilesInCell(tx, ty);

    u32 references[64];
    const int count = tileCache->collectTilesInCell(tx, ty, references, 64);
    for (int i = 0; i < count; ++i)
        tileCache->releaseTile(references[i]);
}
