/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_object016b54b8.h"

/* a ripple added to the modifier's simulation: the simulation's lock
 * (+0x294) taken, then its ripples' (+0x28c), the ripple appended, and the
 * two locks given back in turn. The simulation is read again through the
 * modifier's pointer at each use (0xb2195d, 0xb21a1d, 0xb21aee); each lock is
 * given back through the address it was taken at (r13 and r12 from 0xb21a46
 * and 0xb21974), held here as a reference to the lock taken */
void FUN_00b21930(Object01392d50 **simulation, const Ripple008f2f80 *ripple)
{
    Lock059458a4 &simulationLock = (*simulation)->lock;
    simulationLock.lock();
    Lock059458a4 &ripplesLock = (*simulation)->queue.ripples.lock;
    ripplesLock.lock();
    (*simulation)->queue.ripples.push(*ripple);
    ripplesLock.unlock();
    simulationLock.unlock();
}
