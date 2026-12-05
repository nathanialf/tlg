/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b32f80.h"

/* derived names: the owner's teardown: the counted references at +0x1f0
 * emptied, then the mesh build's three records freed through the second
 * release hook (each record's arrays first, the voxel grid's chunks one by
 * one), the record at +0x168 deleted, the tile cache freed through the
 * first hook (its owned tile data, its obstacles, lookup and tiles, the
 * request counts cleared), the mesh process, the compressor and the
 * allocator deleted, each pointer cleared, and the base's teardown
 * (FUN_00b342b0) last. Called by the destructor and FUN_00908b80. */
void Object00b32f80::FUN_00b337e0()
{
    unknown1f0.clear(0);

    if (unknown220) {
        GridLayers00b337e0 *layerSet = unknown220;
        for (int i = 0; i < layerSet->layerCount; ++i) {
            releaseBuildBlock(layerSet->layers[i].heights);
            releaseBuildBlock(layerSet->layers[i].areas);
            releaseBuildBlock(layerSet->layers[i].connections);
        }
        releaseBuildBlock(layerSet->layers);
        D_17ac6a8(layerSet);
        unknown220 = 0;
    }
    if (unknown218) {
        PackedGrid00b337e0 *packed = unknown218;
        releaseBuildBlock(packed->cells);
        releaseBuildBlock(packed->spans);
        releaseBuildBlock(packed->distances);
        releaseBuildBlock(packed->areas);
        D_17ac6a8(packed);
        unknown218 = 0;
    }
    if (unknown210) {
        VoxelGrid00b337e0 *grid = unknown210;
        releaseBuildBlock(grid->columns);
        while (grid->chunks) {
            SpanChunk00b337e0 *next = grid->chunks->next;
            releaseBuildBlock(grid->chunks);
            grid->chunks = next;
        }
        D_17ac6a8(grid);
        unknown210 = 0;
    }
    if (unknown168) {
        delete unknown168;
        unknown168 = 0;
    }
    if (tileCache) {
        Record00b32f80 *cache = tileCache;
        for (int i = 0; i < cache->settings.tileCapacity; ++i) {
            if (cache->tiles[i].flags & 1) {
                releaseNavigationBlock(cache->tiles[i].data);
                cache->tiles[i].data = 0;
            }
        }
        releaseNavigationBlock(cache->obstacles);
        cache->obstacles = 0;
        releaseNavigationBlock(cache->lookup);
        cache->lookup = 0;
        releaseNavigationBlock(cache->tiles);
        cache->tiles = 0;
        cache->requestCount = 0;
        cache->updateCount = 0;
        D_17ac730(cache);
        tileCache = 0;
    }
    if (process) {
        delete process;
        process = 0;
    }
    if (compressor) {
        delete compressor;
        compressor = 0;
    }
    if (allocator) {
        delete allocator;
        allocator = 0;
    }

    Object016b5608::FUN_00b342b0();
}
