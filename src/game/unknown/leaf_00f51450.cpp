/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_query01345900.h"

/* derived name: every element of the batch asked of the world in turn: its
 * two rotations put in one query (the batch's two ints set once), the
 * query answered by the world's slot 16 under its reader count, and what
 * it found taken back into the element. Called by FUN_00f320c0 and
 * FUN_00f4eed0; FUN_00fe14a0, FUN_0101de80, FUN_01046d70, FUN_010627e0,
 * FUN_0109da40, FUN_011af800, FUN_011e4b30, FUN_0128ddf0 and FUN_012a7590
 * are the same body. */
// NONMATCHING: register allocation (28/158 by position, object 682 bytes to 666): the base keeps the reader count's
// address in r12 across the loop and rematerializes the query's +0x50 (`lea rdx, [rbp-0xa0]`
// beside the other two frame addresses); here r12 holds that frame address and the count's
// address is spilled and reloaded. Loop shape, copies and reference handling as the base.
void FUN_00f51450(View010ef7f0 *batch) /* derived name */
{
    const unsigned count = batch->count;
    Member013455b0 *element = batch->data;
    Scene05938c40 *scene = D_5938c40->scene;
    Object01345900 query;
    query.unknown4 = batch->unknownc;
    query.unknown0 = batch->unknown10;
    for (unsigned i = 0; i < count; ++i, ++element) {
        query.member10.rotation0 = element->rotation0;
        query.member10.rotation10 = element->rotation10;
        FUN_01331c10(&scene->readers);
        scene->query(&query);
        __sync_fetch_and_sub(&scene->readers.count, 1);
        element->takeResult(query.member10);
    }
}
