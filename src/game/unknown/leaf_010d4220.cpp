/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_query01345900.h"

/* derived name: FUN_00f51450's batch of queries (leaf_00f51450.cpp), this
 * unit's copy: the same bytes at 0x10d4220 */
void FUN_010d4220(View010ef7f0 *batch) /* derived name */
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
