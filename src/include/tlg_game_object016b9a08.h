/* src/include/tlg_game_object016b9a08.h: the class whose vtable is at
 * 0x16b9a08 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B9A08_H
#define TLG_GAME_OBJECT016B9A08_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cc398.h"
#include "tlg_game_object00cf14d0.h"

/* derived names: the class whose vtable is at 0x16b9a08
 * (config/vtables.derived.base.txt, stored by FUN_00c32940): the holder of
 * every snooper (the script's RBSnooper_AllSuspend, leaf_00cf2ab0.cpp): a counted
 * object of 0x58 bytes that is not of the root class, with a mutex at +0x10,
 * a record of FUN_013b2e90's at +0x20 and the array of the snoopers at
 * +0x38. Slot 0 is the complete destructor (FUN_00cf1a30), slot 1 the
 * deleting one (FUN_00cf1b20), slot 2 FUN_000069a0. The destructor, under the
 * mutex, walks the record's list to its end, then empties the record and
 * destroys the mutex; the array's block goes back after that. It is
 * declared in the class and defined inline below (cookbook 2140): both
 * variants hold the whole body in the base, which the deleting one does
 * only with the hint. The class's unit (object016b9a08.cpp) emits the vtable
 * and both with the constructor. The array's release is the block
 * release's own copy at the unit stage (FUN_00ebf3f0, tlg_game_array.h); the link holds it in line. */

class Object016b9a08 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b9a08();

    virtual ~Object016b9a08();

    void lock()
    {
        mutex.lock();
    }

    void unlock()
    {
        mutex.unlock();
    }

    unsigned size() const
    {
        return snoopers.size();
    }

    Object00cf14d0 *at(unsigned i)
    {
        return snoopers.at(i);
    }

    /* each snooper's requests carried out under the mutex (FUN_00cf2540,
     * the holder's unit) */
    void serviceRequests(); /* derived name */

  private:
    Mutex00bed400 mutex;                      /* +0x10 */
    Object013b2e90 record20;                  /* +0x20 */
    Array05943280<Object00cf14d0 *> snoopers; /* +0x38 */
    /* +0x4c, +0x50, +0x54: three ints the constructor clears, each with a
     * store of its own; the one at +0x4c lies in the array's tail here and
     * is not modelled (FUN_013b2e90 takes the one at +0x54 as a lock:
     * `lock cmpxchg [rdi+0x34]`, the record at +0x20) */
    int unknown50;
    int unknown54;
};

inline Object016b9a08::~Object016b9a08()
{
    mutex.lock();
    Node013b2e90 **link = &record20.head10;
    while (*link)
        link = &(*link)->next38;
    mutex.unlock();
    FUN_013b2e90(&record20);
    mutex.destroy();
}

#endif
