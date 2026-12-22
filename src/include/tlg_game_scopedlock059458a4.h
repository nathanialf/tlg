/* src/include/tlg_game_scopedlock059458a4.h: the spin lock held for a scope
 * (game region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_SCOPEDLOCK059458A4_H
#define TLG_GAME_SCOPEDLOCK059458A4_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"

/* derived name: the lock taken for the holder's lifetime. FUN_007267f0
 * shows the scope: a counted reference made after the lock is taken
 * (0x7268f1) is dropped before it is given back (0x7269d1 to 0x726a2d, the
 * exchange at 0x726a39), as locals are destroyed, the last first. */
class ScopedLock059458a4 /* derived name */
{
  public:
    ScopedLock059458a4(Lock059458a4 &held) : lock(held)
    {
        lock.lock();
    }

    ~ScopedLock059458a4()
    {
        lock.unlock();
    }

  private:
    Lock059458a4 &lock;
};

#endif
