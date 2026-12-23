/* src/include/tlg_game_object016b9a08.h: the class whose vtable is at
 * 0x16b9a08 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B9A08_H
#define TLG_GAME_OBJECT016B9A08_H

#include "tlg_types.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_linkedext.h"
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object016b99b0.h"

/* derived names: the class whose vtable is at 0x16b9a08
 * (config/vtables.derived.base.txt, stored by FUN_00c32940): the holder of
 * every snooper (the script's RBSnooper_AllSuspend, leaf_00cf2ab0.cpp): a counted
 * object of 0x58 bytes that is not of the root class, with a mutex at +0x10,
 * and the list of the snoopers at +0x20, its array at +0x38. Slot 0 is the
 * complete destructor (FUN_00cf1a30), slot 1 the
 * deleting one (FUN_00cf1b20), slot 2 FUN_000069a0. The destructor, under the
 * mutex, walks the list of those also held elsewhere to its end, then empties
 * the list and destroys the mutex; the array's block goes back after that. It is
 * defined inline in the class: both variants hold the whole body in the base,
 * which the deleting one does only with the hint (cookbook 2140), and it is no
 * key function: the files that use the class and stand in front of its own
 * (0xc32940, 0xcefe40) emit neither. The class's unit (object016b9a08.cpp)
 * emits the vtable and both with the constructor. The array's release is the block
 * release's own copy at the unit stage (FUN_00ebf3f0, tlg_game_array.h); the
 * link holds it in line. */
class Object016b9a08 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b9a08();

    virtual inline ~Object016b9a08()
    {
        mutex.lock();
        Object016b9108 **link = &snoopers.shared;
        while (LinkedExt013b2e90 *ext = static_cast<LinkedExt013b2e90 *>(*link))
            link = &ext->next;
        mutex.unlock();
        FUN_013b2e90(&snoopers);
        mutex.destroy();
    }

    /* its mutex made, once the game holds it (0xc33746 to 0xc337a3, behind
     * the store at 0xc3373f) */
    void create() /* derived name */
    {
        mutex.create("_rb_snooper");
    }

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
        return snoopers.array.size();
    }

    Object00cf14d0 *at(unsigned i)
    {
        return static_cast<Object00cf14d0 *>(snoopers.array.at(i));
    }

    /* each snooper's requests carried out under the mutex (FUN_00cf2540,
     * the holder's unit) */
    void serviceRequests(); /* derived name */

    /* derived name; FUN_00cf1d70: the extension put in the list under the
     * mutex, with a reference of the list's own */
    void add(Object016b99b0 *ext);

  private:
    Mutex00bed400 mutex; /* +0x10 */
    /* +0x20: the snoopers; the constructor clears the words at +0x4c (the
     * array's lock), +0x50 and +0x54 (the list's lock) each on its own */
    ObjectList00ce2900<LinkedExt013b2e90> snoopers;
};

#endif
