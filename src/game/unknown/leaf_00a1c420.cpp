/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ce308.h"

/* derived name: PerpetualData's table of names by name (+0x118; the
 * entries of tlg_game_entry00a18f00.h) given the key with its value under
 * the lock at +0x348 where the table does not hold the key yet: the key's
 * entry looked up by its index (`cmp [rax], edx; jne; cmp [rax+4], edx` at
 * 0xa1c539), FUN_00a18f00 for none */
void Object016ce308::FUN_00a1c420(const Name &key, const Name &value) /* derived name */
{
    lock348.lock();
    if (!table118.find(key.index))
        table118.setCopy<const Name &>(key, key.index, value);
    lock348.unlock();
}
