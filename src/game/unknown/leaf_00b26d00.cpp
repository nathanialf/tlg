/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5608.h"

/* derived names: the tile a reference names (its index and generation
 * checked) taken out of its lookup chain, every connection into it from the
 * tiles in its cell and the eight cells around it detached (FUN_00b256b0),
 * its data freed when the mesh owns it, the tile cleared, its generation
 * advanced (never zero) and the tile put on the free list. The module
 * dropped two out-parameters (null at every call: FUN_00b27350 and
 * FUN_00b33aa0) and a status nobody reads. */
static const int kMaxAround = 32; /* derived name */

void Table016b5608::releaseTile(u32 ref)
{
    if (!ref)
        return;
    const u32 tileIndex = tileIndexOf(ref);
    const u32 generationMask = (1u << generationBits) - 1;
    const u32 tileGeneration = (ref >> (faceBits + indexBits)) & generationMask;
    if (static_cast<int>(tileIndex) >= capacity)
        return;
    Entry016b5608 *tile = &entries[tileIndex];
    if (tile->generation != tileGeneration)
        return;

    const int h = cellHash(tile->info->x, tile->info->y, lookupMask);
    Entry016b5608 *previous = 0;
    Entry016b5608 *current = unknown40[h];
    while (current) {
        if (current == tile) {
            if (previous)
                previous->chainNext = current->chainNext;
            else
                unknown40[h] = current->chainNext;
            break;
        }
        previous = current;
        current = current->chainNext;
    }

    Entry016b5608 *around[kMaxAround];
    int count = collectTilesInCell(tile->info->x, tile->info->y, around, kMaxAround);
    for (int j = 0; j < count; ++j) {
        if (around[j] == tile)
            continue;
        detachConnectionsInto(around[j], tile);
    }
    for (int i = 0; i < 8; ++i) {
        count = collectTilesBeside(tile->info->x, tile->info->y, i, around, kMaxAround);
        for (int j = 0; j < count; ++j)
            detachConnectionsInto(around[j], tile);
    }

    if (tile->flags & 1) {
        releaseNavigationBlock(tile->block);
        tile->block = 0;
        tile->unknown58 = 0;
    }

    tile->info = 0;
    tile->flags = 0;
    tile->freeConnection = 0;
    tile->faces = 0;
    tile->points = 0;
    tile->connections = 0;
    tile->details = 0;
    tile->detailPoints = 0;
    tile->detailTriangles = 0;
    tile->boxes = 0;
    tile->shortcuts = 0;

    tile->generation = (tile->generation + 1) & ((1u << generationBits) - 1);
    if (tile->generation == 0)
        tile->generation++;

    tile->chainNext = freeTiles;
    freeTiles = tile;
}

bool Table016b5608::findFace(u32 ref, const Entry016b5608 **tile, const Face016b5608 **face) const
{
    if (!ref)
        return false;
    const u32 generation = (ref >> (faceBits + indexBits)) & ((1u << generationBits) - 1);
    const u32 tileIndex = (ref >> faceBits) & ((1u << indexBits) - 1);
    const u32 faceIndex = ref & ((1u << faceBits) - 1);
    if (tileIndex >= static_cast<u32>(capacity))
        return false;
    if (entries[tileIndex].generation != generation || !entries[tileIndex].info)
        return false;
    if (faceIndex >= static_cast<u32>(entries[tileIndex].info->faceCount))
        return false;
    *tile = &entries[tileIndex];
    *face = &entries[tileIndex].faces[faceIndex];
    return true;
}
