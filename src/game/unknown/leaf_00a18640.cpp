/* NONMATCHING FUN_00a18640: the lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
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
