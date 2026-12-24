/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: an object's entry taken out of the table of its type and
 * of each parent (each under the table's lock: the entry of its name's
 * index unchained, its name let go and the entry kept for reuse, the
 * count lowered), then its name's flag cleared and the count of objects
 * lowered under the registry's lock; the name, held by a copy throughout,
 * no longer names the object (FUN_00cb66f0 calls it as an object is freed) */
// NONMATCHING: single-unit 503 bytes as the base's, the code instruction for instruction but the
// registers: the base keeps the registry in r14 across the loop and gives the thread
// (scePthreadSelf's answer) and the entry one register (rbx); this build gives the thread r12,
// the index r13 and spills the registry to the stack (one compile)
void FUN_00cbc0d0(Object05945a38 *self, Object016b9108 *object) /* derived name */
{
    const Name name(object->name);
    D_17ac870[name.index].record18 = 0;
    for (Type00503fb0 *table = object->type; table; table = table->parent) {
        table->lock.lock();
        if (table->objects.bucketCount) {
            Type00503fb0::Entry **bucket =
                &table->objects.buckets[name.index % table->objects.bucketCount];
            Type00503fb0::Entry *previous = 0;
            for (Type00503fb0::Entry *entry = *bucket; entry; entry = entry->next) {
                if (entry->key == name.index) {
                    if (previous)
                        previous->next = entry->next;
                    else
                        *bucket = entry->next;
                    entry->name.release();
                    entry->next = table->objects.freeEntries;
                    table->objects.freeEntries = entry;
                    --table->objects.count;
                    break;
                }
                previous = entry;
            }
        }
        table->lock.unlock();
    }
    self->lock201028.lock();
    self->named1028[name.index] = false;
    --self->count;
    self->lock201028.unlock();
}
