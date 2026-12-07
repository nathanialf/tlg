/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"

/* the cell of a coordinate along one axis of `size` cells of 0.2, held to
 * the grid (the index compared with the last before its sign) */
static inline int cellOf(float coordinate, u32 size) /* derived name */
{
    const int index = int(coordinate * 5.0f);
    const int last = int(size) - 1;
    return index < 0 ? 0 : (index <= last ? index : last);
}

/* derived names: every id of every cell from the box's lower corner to its
 * upper one, z then y then x, added to `ids` unless it is there already */
void FUN_00220d00(Array05943280<u32> *ids, const u32 size[3], Cell0021f190 **cells, float x0,
                  float y0, float z0, float x1, float y1, float z1)
{
    const unsigned fromX = cellOf(x0, size[0]);
    const unsigned fromY = cellOf(y0, size[1]);
    const unsigned fromZ = cellOf(z0, size[2]);
    const unsigned toX = cellOf(x1, size[0]);
    const unsigned toY = cellOf(y1, size[1]);
    const unsigned toZ = cellOf(z1, size[2]);
    for (unsigned z = fromZ; z <= toZ; ++z) {
        for (unsigned y = fromY; y <= toY; ++y) {
            for (unsigned x = fromX; x <= toX; ++x) {
                Cell0021f190 *cell = cells[(size[1] * z + y) * size[0] + x];
                if (!cell)
                    continue;
                for (unsigned i = 0; i < cell->ids.size(); ++i) {
                    const u32 id = cell->ids.at(i);
                    if (!ids->contains(id))
                        ids->push(id);
                }
            }
        }
    }
}
