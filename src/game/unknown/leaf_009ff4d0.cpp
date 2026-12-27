/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1aa0.h"

/* derived name: the projectiles listed: under the list's lock, the
 * array sized to their count read once and each entry's projectile copied
 * in (each index made an int by at(): `cdqe`) */
void FUN_009ff4d0(Object016b1aa0 *projectiles,
                  Array01343a80<Projectile00a14760 *> *list) /* derived name */
{
    projectiles->records10.lock.lock();
    const unsigned count = projectiles->records10.size();
    list->resize(count);
    for (unsigned i = 0; i < count; ++i)
        list->at(i) = projectiles->records10.at(i).heldd0.get();
    projectiles->records10.lock.unlock();
}
