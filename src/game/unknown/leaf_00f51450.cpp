/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_query01345900.h"

/* derived name: every element of the batch asked of the world in turn: its
 * two rotations put in one query (the batch's two ints set once), the
 * query answered by the world's slot 16 under its reader count, and what
 * it found taken back into the element. Called by FUN_00f320c0 and
 * FUN_00f4eed0; FUN_00fe14a0, FUN_0101de80, FUN_01046d70, FUN_010627e0,
 * FUN_0109da40, FUN_011af800, FUN_011e4b30, FUN_0128ddf0 and FUN_012a7590
 * are the same body. */
/* The scene's reader count is taken and given back through its own members, defined in the
 * query's unit (tlg_game_query01345900.h): the link inlines them, and its loop pass forms the
 * count's address last in the preheader (0xf514c9); the batch's array is read before its count. */
void FUN_00f51450(View010ef7f0 *batch) /* derived name */
{
    Member013455b0 *element = batch->data;
    const unsigned count = batch->count;
    CommandQueue05938c40 *scene = D_5938c40->queue;
    Object01345900 query;
    query.unknown4 = batch->unknownc;
    query.unknown0 = batch->unknown10;
    for (unsigned i = 0; i < count; ++i, ++element) {
        query.member10.rotation0 = element->rotation0;
        query.member10.rotation10 = element->rotation10;
        scene->lockRead();
        scene->query(&query);
        scene->unlockRead();
        element->takeResult(query.member10);
    }
}
