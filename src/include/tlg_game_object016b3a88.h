/* src/include/tlg_game_object016b3a88.h: the class whose vtable is at
 * 0x16b3a88 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3A88_H
#define TLG_GAME_OBJECT016B3A88_H

#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bdb18.h"

/* derived names: the class whose vtable is at 0x16b3a88
 * (config/vtables.derived.base.txt, stored by its creator FUN_00ad6850),
 * derived from Object016b85e0, with an array of counted references at
 * +0x238 and a counted reference at +0x288 to an object of links. Its destructor (its key
 * function) calls FUN_00ad6b20 on the object, hands each referenced object
 * to FUN_00c57220 (the count read once, `mov r15d, [r14+0x240]; test r15d,
 * r15d; jle`), empties the array to no capacity (FUN_0138c8d0 with 0), then
 * the members are released, last first, and the base's destructor
 * tail-called (0xad6a00; FUN_00ad6b00 the deleting one). The other fields
 * are not traced. */
class Object016b3a88 : public Object016b85e0 /* derived name */
{
  public:
    virtual ~Object016b3a88();

    void FUN_00ad6b20(); /* derived name; func_00ad7990.cpp */
    void FUN_00ad77d0(); /* derived name */

  private:
    Object0134f620 unknown238; /* +0x238 */
    /* +0x250: one pointer per entry of the first seven of +0x238, cleared
     * by FUN_00ad77d0 (two ymm stores) */
    Object016b9108 *unknown250[7];
    AtomicRef0045c470<Object016bdb18> unknown288; /* +0x288: an object's links */
    int unknown290;                               /* +0x290: 0 from FUN_00ad77d0 */
    int unknown294;                               /* +0x294: -1 from FUN_00ad77d0 */
};

#endif
