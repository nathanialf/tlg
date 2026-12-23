/* src/include/tlg_game_object016b7c28.h: the object the game object at
 * 0x5938c40 holds at +0xb8 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT016B7C28_H
#define TLG_GAME_OBJECT016B7C28_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_mutex.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_node.h"
#include "tlg_game_object013a3900.h"
#include "tlg_game_object016b8c00.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_objectlist.h"

/* derived names: the class whose vtable is at 0x16b7c28
 * (config/vtables.derived.base.txt, stored by its creator FUN_00c32940 and
 * its destructor FUN_00bed400), with no base whose destructor does
 * anything. FUN_00c32940 makes it (0xd8 bytes, `mov edi, 0xd8` at 0xc33577)
 * and keeps it at +0xb8 of the game object (0xc336cd). Its fields are traced
 * where the destructor tears them down: three mutexes at +0x8, +0x18 and
 * +0x30, two lists and an array (their blocks at +0x60, +0x98 and +0xb8) and
 * the heap "animation", a reference another
 * thread may replace, at +0xd0; the lists' other members
 * where the constructor clears them (0xc33585 to 0xc336ac). */
class Object016b7c28 /* derived name */
{
  public:
    Object016b7c28() {}

    virtual ~Object016b7c28();

    /* the three mutexes and the heap made (in line in FUN_00c32940, 0xc35d8e
     * to 0xc35f9d, the object read from the game once): 0 when a mutex was
     * made before or could not be */
    int create() /* derived name */
    {
        if (!mutex8.create("_animation"))
            return 0;
        if (!mutex18.create("mutex"))
            return 0;
        if (!mutex30.create("mutex"))
            return 0;
        heap.set(new Object016b8c00("animation"));
        return 1;
    }

    Mutex00bed400 mutex8; /* +0x8: held while FUN_013a3900 brings a list up to date */

    /* +0x18: held by FUN_004e2330 around a clip's binding (0x4e2577 to
     * 0x4e25d9) */
    Mutex013847e0 mutex18;

    Mutex013847e0 mutex30;                     /* +0x30 */
    ObjectList00ce2900<Object013a3900> list48; /* +0x48 */
    ObjectList00ce2900<Object00bffb10> list80; /* +0x80 */
    /* +0xb8: the first list's shared objects again, sorted by FUN_00bed8c0 */
    Array01343a80<Object013a3900 *> objects; /* derived name */
    AtomicRef0045c470<Object016b8c00> heap;  /* +0xd0: "animation" (0xc35ee5) */
};

#endif
