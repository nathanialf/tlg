/* src/include/tlg_game_object016b1bc8.h: the class whose vtable is at
 * 0x16b1bc8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1BC8_H
#define TLG_GAME_OBJECT016B1BC8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cc398.h"

/* derived names: the class whose vtable is at 0x16b1bc8
 * (config/vtables.derived.base.txt, stored by FUN_001bd010): the holder of
 * every relocater (the script's RBRelocater_AllDo, leaf_00a08c80.cpp): a counted
 * object of 0x58 bytes that is not of the root class, with a mutex at +0x10,
 * a record of FUN_013b2e90's at +0x20 and the array of the relocaters at
 * +0x38. Slot 0 is the complete destructor (FUN_00a07910), slot 1 the
 * deleting one (FUN_00a07a00), slot 2 FUN_000069a0. The destructor, under the
 * mutex, walks the record's list to its end, then empties the record and
 * destroys the mutex; the array's block goes back after that. It is
 * declared in the class and defined inline below (cookbook 2140): both
 * variants hold the whole body in the base, which the deleting one does
 * only with the hint. The class's unit (object016b1bc8.cpp) emits the vtable
 * and both with the constructor. The array's release is the block
 * release's own copy at the unit stage (FUN_00ebf3f0, tlg_game_array.h); the link holds it in line. */
class Relocater00a089f0; /* derived name: leaf_00a089f0.cpp */

class Object016b1bc8 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b1bc8();

    virtual ~Object016b1bc8();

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
        return relocaters.size();
    }

    Relocater00a089f0 *at(unsigned i)
    {
        return relocaters.at(i);
    }

  private:
    Mutex00bed400 mutex;                           /* +0x10 */
    Object013b2e90 record20;                       /* +0x20 */
    Array05943280<Relocater00a089f0 *> relocaters; /* +0x38 */
    /* +0x4c, +0x50, +0x54: three ints the constructor clears, each with a
     * store of its own; the one at +0x4c lies in the array's tail here and
     * is not modelled (FUN_013b2e90 takes the one at +0x54 as a lock:
     * `lock cmpxchg [rdi+0x34]`, the record at +0x20) */
    int unknown50;
    int unknown54;
};

inline Object016b1bc8::~Object016b1bc8()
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
