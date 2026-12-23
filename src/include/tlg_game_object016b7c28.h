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
#include "tlg_game_object016b9108.h"
#include "tlg_game_objectlist.h"

/* derived names: the class whose vtable is at 0x16b7c28
 * (config/vtables.derived.base.txt, stored by its creator FUN_00c32940 and
 * its destructor FUN_00bed400), with no base whose destructor does
 * anything. FUN_00c32940 makes it (0xd8 bytes, `mov edi, 0xd8` at 0xc33577)
 * and keeps it at +0xb8 of the game object (0xc336cd). Its fields are traced
 * where the destructor tears them down: three mutexes at +0x8, +0x18 and
 * +0x30, two lists and an array (their blocks at +0x60, +0x98 and +0xb8) and
 * a reference another thread may replace at +0xd0; the lists' other members
 * where the constructor clears them (0xc33585 to 0xc336ac). */
class Object016b7c28 /* derived name */
{
  public:
    Object016b7c28() {}

    virtual ~Object016b7c28();

  private:
    Mutex00bed400 mutex8; /* +0x8 */

  public:
    /* +0x18: held by FUN_004e2330 around a clip's binding (0x4e2577 to
     * 0x4e25d9) */
    Mutex013847e0 mutex18;

  private:
    Mutex013847e0 mutex30;                     /* +0x30 */
    ObjectList00ce2900<Object016b9108> list48; /* +0x48: its objects not traced */
    ObjectList00ce2900<Object016b9108> list80; /* +0x80: its objects not traced */
    Array01343a80<void *> arrayB8;             /* +0xb8: not traced */
    AtomicRef0045c470<Object016b9108> heldD0;  /* +0xd0 */
};

#endif
