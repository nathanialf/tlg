/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include "tlg_game_object00b32f80.h"

/* derived name: whether two boxes meet, each axis tested in turn (the
 * first box's low corner past the second's high one, then its high corner
 * short of the second's low one) */
static inline bool boxesMeet(const float *aLow, const float *aHigh, const float *bLow,
                             const float *bHigh) /* derived name */
{
    bool meet = true;
    meet = (aLow[0] > bHigh[0] || aHigh[0] < bLow[0]) ? false : meet;
    meet = (aLow[1] > bHigh[1] || aHigh[1] < bLow[1]) ? false : meet;
    meet = (aLow[2] > bHigh[2] || aHigh[2] < bLow[2]) ? false : meet;
    return meet;
}

/* The box's corners taken to tile cells (the origin subtracted, divided by
 * a tile's size, floored), then each cell's tiles (at most 32) collected and
 * kept where the bounds of their used cells meet the box. All names derived. */
void Record00b32f80::collectTilesInBox(const float *low, const float *high, u32 *references,
                                       int *count, int capacity) const
{
    int n = 0;

    const float tileSizeX = settings.tileWidth * settings.cellSize;
    const float tileSizeZ = settings.tileDepth * settings.cellSize;
    const int lowX = static_cast<int>(floorf((low[0] - settings.origin[0]) / tileSizeX));
    const int highX = static_cast<int>(floorf((high[0] - settings.origin[0]) / tileSizeX));
    const int lowZ = static_cast<int>(floorf((low[2] - settings.origin[2]) / tileSizeZ));
    const int highZ = static_cast<int>(floorf((high[2] - settings.origin[2]) / tileSizeZ));

    for (int tz = lowZ; tz <= highZ; ++tz) {
        for (int tx = lowX; tx <= highX; ++tx) {
            u32 cell[32];
            const int found = collectTilesInCell(tx, tz, cell, 32);
            for (int i = 0; i < found; ++i) {
                const PackedTile00b32f80 &tile = tiles[cell[i] & ((1u << indexBits) - 1)];
                const CacheTileInfo00b32f80 *info = tile.info;
                const float cellSize = settings.cellSize;
                float tileLow[3], tileHigh[3];
                tileLow[0] = info->low[0] + info->usedLowX * cellSize;
                tileLow[1] = info->low[1];
                tileLow[2] = info->low[2] + info->usedLowZ * cellSize;
                tileHigh[0] = info->low[0] + (info->usedHighX + 1) * cellSize;
                tileHigh[1] = info->high[1];
                tileHigh[2] = info->low[2] + (info->usedHighZ + 1) * cellSize;
                if (boxesMeet(low, high, tileLow, tileHigh)) {
                    if (n < capacity)
                        references[n++] = cell[i];
                }
            }
        }
    }
    *count = n;
}
