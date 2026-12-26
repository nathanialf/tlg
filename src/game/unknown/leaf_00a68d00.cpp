/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_block.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_libc.h"

/* derived name: the cell of a coordinate along one side of `size` cells of a tenth, held to the grid:
 * cellOf()'s way (tlg_game_array01368c90.h, in line at 0x133b03d to 0x133b055), whose cells are of
 * 0.2. In line four times below (0xa68e2c to 0xa68e58, 0xa68e42 to 0xa68e8a, 0xa68e7c to 0xa68eaf
 * and 0xa68e96 to 0xa68eca) */
static inline int contactCellOf(float coordinate, u32 size)
{
    const int index = int(coordinate * 10.0f);
    const int last = int(size) - 1;
    return index < 0 ? 0 : (index <= last ? index : last);
}

/* derived name: a square grid of `number` cells of a tenth a side laid over a contact, each record's
 * index put in every cell its box overlaps, a thousandth more on each side: makeCells()'s way
 * (tlg_game_array01368c90.h) in x and z alone, the grid's corner the contact's first float away from
 * its middle (0xa68e36). The cells come from the heap, or from the thread's and operator new without
 * one (0xa68d34, 0xa68f17). FUN_00a6de40 empties it */
Cell0021f190 **FUN_00a68d00(u32 number, const Array01343a80<Record01344560> *contacts,
                            const Record0020c3c0 *contact, Owner05943280 *heap) /* derived name */
{
    const unsigned bytes = number * number * unsigned(sizeof(Cell0021f190 *));
    Cell0021f190 **const cells = static_cast<Cell0021f190 **>(allocateOn(heap, bytes, 32));
    memset(cells, 0, sizeof(Cell0021f190 *) * number * number);

    for (u32 i = 0; i < contacts->size(); ++i) {
        const Record01344560 &record = contacts->at(i);
        /* the box's four sides, read ahead of the contact's float: each is moved out by the
         * thousandth, then measured from the grid's corner (0xa68e2c and 0xa68e36, 0xa68e42 and
         * 0xa68e5c, 0xa68e7c and 0xa68e8a, 0xa68e96 and 0xa68eb2) */
        const float left = record.unknown90.x;
        const float back = record.unknown90.z;
        const float right = record.unknowna0.x;
        const float front = record.unknowna0.z;
        const unsigned fromX = contactCellOf(left - 0.001f + contact->x, number);
        const unsigned fromZ = contactCellOf(back - 0.001f + contact->x, number);
        const unsigned toX = contactCellOf(right + 0.001f + contact->x, number);
        const unsigned toZ = contactCellOf(front + 0.001f + contact->x, number);
        for (unsigned z = fromZ; z <= toZ; ++z) {
            for (unsigned x = fromX; x <= toX; ++x) {
                Cell0021f190 *&cell = cells[number * z + x];
                if (!cell) {
                    Cell0021f190 *const made = heap ? new (heap)
                                                          Cell0021f190(contacts->size(), heap)
                                                    : new Cell0021f190(contacts->size(), 0);
                    /* once, behind both ways of making the cell (0xa68f9a to 0xa69000), and ahead of
                     * the grid's entry (0xa69003) */
                    made->ids.makeBlock();
                    cell = made;
                }
                cell->ids.push(i);
            }
        }
    }
    return cells;
}
