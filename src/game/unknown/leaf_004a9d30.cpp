/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_soldiersetups004a9d30.h"

/* FUN_004a9d30: the setup parameters of a soldier's name set: the entry's
 * assigned when the hash is there (the exchange at 0x4a9d8a), else an entry
 * taken from the free list (or a new block of them), made with the hash, the
 * name and a copy of the reference (a plain store and the raise at 0x4a9f60),
 * put at the head of its bucket and counted */
void SoldierSetups004a9d30::setParameters(const Name &name, unsigned hash,
                                          Ref00503fb0<Object016b9108> value) /* derived name */
{
    for (SoldierSetup004a9d30 *entry = buckets[hash % 64]; entry; entry = entry->next)
        if (entry->hash == hash) {
            entry->value = value;
            return;
        }
    SoldierSetup004a9d30 *entry = take();
    if (!entry)
        return;
    entry->hash = hash;
    entry->name = name;
    new (&entry->value) Ref00503fb0<Object016b9108>(value);
    entry->next = buckets[hash % 64];
    buckets[hash % 64] = entry;
    ++count;
}
