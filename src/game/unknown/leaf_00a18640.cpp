/* NONMATCHING FUN_00a18640: equal single-unit since the try-lock's barrier (D108; round 1866S, 452 bytes); not a row while its callee FUN_00a18f00 (the setCopy instance, leaf_00a18f00.cpp, 487 bytes for 489) has none. */
#include "tlg_game_object016ce240.h"

/* derived name: GameProgress's table of names by name (+0xa8; the entries
 * of tlg_game_entry00a18f00.h) given a key's value under the lock at
 * +0x30c: the key's entry looked up by its index (`cmp [rbx], edx; jne;
 * cmp [rbx+4], edx` at 0xa18759) has the value assigned (0xa18770 to
 * 0xa187b8), FUN_00a18f00 for none (0xa187ce) */
void Object016ce240::FUN_00a18640(const Name &key, const Name &value) /* derived name */
{
    lock30c.lock();
    if (Entry00a18f00 *entry = tablea8.find(key.index))
        entry->value = value;
    else
        tablea8.setCopy<const Name &>(key, key.index, value);
    lock30c.unlock();
}
