/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b32f80.h"

/* derived names: the column offsets in x and z of the four sides, +x first,
 * counterclockwise (FUN_00b37810's neighbour walk) */
static const int D_1557300[4] = {
#include "gen/D_1557300.inc"
};
static const int D_1557310[4] = {
#include "gen/D_1557310.inc"
};

/* derived names: every span of the voxel grid with an area whose neighbours
 * show it at a ledge loses its area: for each side, the lowest floor a
 * walker could step down to (a gap above it taller than `clearance`; off the
 * grid, a drop past `climb`) and the heights of the floors within `climb`;
 * a drop below -climb, or reachable floors spread wider than `climb`, clears
 * the area. Timed with label 7 through the context. All names derived. */
static const int kNoHeight = 0xffff; /* derived name */
static const int kLedgeTimer = 7;    /* derived name */

void FUN_00b37810(LogContext016b5670 *context, const int clearance, const int climb,
                  VoxelGrid00b337e0 &grid) /* derived name */
{
    context->beginTiming(kLedgeTimer);

    const int width = grid.width;
    const int depth = grid.depth;

    for (int z = 0; z < depth; ++z) {
        for (int x = 0; x < width; ++x) {
            for (VoxelSpan00b337e0 *span = grid.columns[x + z * width]; span; span = span->next) {
                if (span->area == 0)
                    continue;

                const int floor = static_cast<int>(span->top);
                const int ceiling = span->next ? static_cast<int>(span->next->bottom) : kNoHeight;

                int lowest = kNoHeight;
                int reachableLow = span->top;
                int reachableHigh = span->top;

                for (int side = 0; side < 4; ++side) {
                    const int nx = x + D_1557300[side];
                    const int nz = z + D_1557310[side];
                    if (nx < 0 || nz < 0 || nx >= width || nz >= depth) {
                        lowest = lowest < -climb - floor ? lowest : -climb - floor;
                        continue;
                    }

                    VoxelSpan00b337e0 *other = grid.columns[nx + nz * width];
                    int otherFloor = -climb;
                    int otherCeiling = other ? static_cast<int>(other->bottom) : kNoHeight;
                    if ((ceiling < otherCeiling ? ceiling : otherCeiling) -
                            (floor > otherFloor ? floor : otherFloor) >
                        clearance)
                        lowest = lowest < otherFloor - floor ? lowest : otherFloor - floor;

                    for (other = grid.columns[nx + nz * width]; other; other = other->next) {
                        otherFloor = static_cast<int>(other->top);
                        otherCeiling =
                            other->next ? static_cast<int>(other->next->bottom) : kNoHeight;
                        if ((ceiling < otherCeiling ? ceiling : otherCeiling) -
                                (floor > otherFloor ? floor : otherFloor) >
                            clearance) {
                            lowest = lowest < otherFloor - floor ? lowest : otherFloor - floor;
                            const int step = otherFloor - floor;
                            if ((step < 0 ? -step : step) <= climb) {
                                if (otherFloor < reachableLow)
                                    reachableLow = otherFloor;
                                if (otherFloor > reachableHigh)
                                    reachableHigh = otherFloor;
                            }
                        }
                    }
                }

                if (lowest < -climb)
                    span->area = 0;
                if (reachableHigh - reachableLow > climb)
                    span->area = 0;
            }
        }
    }

    context->endTiming(kLedgeTimer);
}
