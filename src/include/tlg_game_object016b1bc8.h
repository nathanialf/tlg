/* src/include/tlg_game_object016b1bc8.h: the class whose vtable is at
 * 0x16b1bc8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1BC8_H
#define TLG_GAME_OBJECT016B1BC8_H

#include "tlg_types.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_relocater00a089f0.h"
#include "tlg_game_object016b6208.h"
#include "tlg_game_linkedext.h"

/* derived names: the class whose vtable is at 0x16b1bc8
 * (config/vtables.derived.base.txt, stored by FUN_001bd010): the holder of
 * every relocater (the script's RBRelocater_AllDo, leaf_00a08c80.cpp): a counted
 * object of 0x58 bytes that is not of the root class, with a mutex at +0x10,
 * and the list of the relocaters at +0x20, its array at +0x38. Slot 0 is the
 * complete destructor (FUN_00a07910), slot 1 the
 * deleting one (FUN_00a07a00), slot 2 FUN_000069a0. The destructor, under the
 * mutex, walks the list of those also held elsewhere to its end, then empties
 * the list and destroys the mutex; the array's block goes back after that. It is
 * declared in the class and defined inline below (cookbook 2140): both
 * variants hold the whole body in the base, which the deleting one does
 * only with the hint. The class's unit (object016b1bc8.cpp) emits the vtable
 * and both with the constructor. The array's release is the block
 * release's own copy at the unit stage (FUN_00ebf3f0, tlg_game_array.h); the
 * link holds it in line. */
class Object016b1bc8 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b1bc8();

    virtual ~Object016b1bc8();

    /* its mutex made, once the game holds it (0x1d89f4 to 0x1d8a4d), as
     * Object016b9a08::create does */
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
        return relocaters.array.size();
    }

    Relocater00a089f0 *at(unsigned i)
    {
        return static_cast<Relocater00a089f0 *>(relocaters.array.at(i));
    }

    /* derived name; FUN_00a07c50: the extension put in the list under the
     * mutex, with a reference of the list's own */
    void add(Object016b6208 *ext);

  private:
    Mutex00bed400 mutex; /* +0x10 */
    /* +0x20: the relocaters; the constructor clears the words at +0x4c (the
     * array's lock), +0x50 and +0x54 (the list's lock) each on its own */
    ObjectList00ce2900<LinkedExt013b2e90> relocaters;
};

inline Object016b1bc8::~Object016b1bc8()
{
    mutex.lock();
    Object016b9108 **link = &relocaters.shared;
    while (LinkedExt013b2e90 *ext = static_cast<LinkedExt013b2e90 *>(*link))
        link = &ext->next;
    mutex.unlock();
    FUN_013b2e90(&relocaters);
    mutex.destroy();
}

#endif
