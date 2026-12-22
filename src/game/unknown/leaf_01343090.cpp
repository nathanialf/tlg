/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_table01343090.h"

/* derived name: the table emptied under its lock, when it holds any: each
 * bucket's entries first to last, the key's block given back, then the entry
 * to the block it came from; the bucket cleared after them, the count last */
void Table01343090::FUN_01343090()
{
    if (count == 0)
        return;
    lock.lock();
    for (unsigned i = 0; i < 0x80; ++i) {
        Entry01343090 *entry = buckets[i];
        while (entry) {
            Entry01343090 *next = entry->next;
            releaseBlock(entry->key);
            release(entry);
            entry = next;
        }
        buckets[i] = 0;
    }
    count = 0;
    lock.unlock();
}
