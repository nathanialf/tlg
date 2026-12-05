/* src/include/tlg_game_object016ab0c8.h: the class whose vtable is at 0x16ab0c8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AB0C8_H
#define TLG_GAME_OBJECT016AB0C8_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aeab0.h"

/* derived names: the class whose vtable is at 0x16ab0c8
 * (config/vtables.derived.base.txt, stored by FUN_00510cc0 FUN_00510e10), 0x270 bytes
 * (`mov edi, 0x270` before operator new in its creator FUN_005109d0),
 * derived from Object016aeab0: its complete destructor FUN_00510e10
 * tail-calls that class's (0x822440) after it releases the counted
 * reference at +0x260. Its constructor 0x510cc0 is in leaf_00510e10.cpp;
 * the fields between are not traced. The destructor is the class's key
 * function (leaf_00510e10.cpp), so that unit emits the vtable. */
class Object016ab0c8 : public Object016aeab0 /* derived name */
{
  public:
    Object016ab0c8(const Name &name); /* 0x510cc0, its row named after it (D15) */
    virtual ~Object016ab0c8();

  private:
    u8 unknown25c[0x4];
    /* +0x260: set by compare-and-swap to the object the constructor makes;
     * registered as "SpActData" */
    AtomicRef0045c470<Object016b9108> held260;
    u8 unknown268[0x8];
};

extern Type00503fb0 *D_57dabf8; /* derived name: the type of Object016ab0c8 */

#endif
