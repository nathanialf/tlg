/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_hash00c6a3b0.h"
#include "tlg_game_hook00c1b410.h"

/* derived names: the list kept under a key: nothing for no key or an empty
 * map; lookup3's hash of the key picks one of the 128 buckets, whose entries
 * are walked for one of that hash and the same key (the same pointer or the
 * same characters); one found after the bucket's first is moved to its head
 * under the lock. The list is stored when asked for. */
// NONMATCHING: 13/186 (round 2028S, 1 compile; FUN_007f3430's family): the blocks, the hash (the
// state's slot shared with the wait's event, as the base's [rbp-0x68]) and the walk are the base's;
// left: the frame 0x78 for 0x68 and the registers: the base sets the result 0 in eax at the entry
// (0x13433a8, before the key's test) and keeps it across the walk to one return block, the map in
// r15, the key in r13; here the false returns are separate blocks and the map is spilled.
bool FUN_01343380(HookMap00c1b410 *map, const char *key, HookList00c1b410 **list)
{
    if (!key || map->count == 0)
        return false;
    const u32 hash = hashString(key);
    const u32 bucket = hash & 127;
    HookEntry00c1b410 *previous = 0;
    HookEntry00c1b410 *entry;
    for (entry = map->buckets[bucket]; entry; entry = entry->next) {
        if (entry->hash == hash) {
            const char *a = entry->name;
            if (a == key)
                break;
            const char *b = key;
            while (*a && *a == *b) {
                ++a;
                ++b;
            }
            if (*a == *b)
                break;
        }
        previous = entry;
    }
    if (!entry)
        return false;
    if (previous) {
        map->lock.lock();
        previous->next = entry->next;
        entry->next = map->buckets[bucket];
        map->buckets[bucket] = entry;
        map->lock.unlock();
    }
    if (list)
        *list = entry->list;
    return true;
}
