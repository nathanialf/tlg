/* src/include/tlg_game_object016b3ec0.h: the class whose vtable is at 0x016b3ec0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3EC0_H
#define TLG_GAME_OBJECT016B3EC0_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x016b3ec0
 * (config/vtables.derived.base.txt), derived from Object016b9108: counted
 * references at +0x28 and +0x30, which its destructor's body empties by
 * compare-and-swap, the first first, before the members' own destructors
 * and the base's run. FUN_00ae8ed0, slot 1, is the deleting destructor. The
 * other fields are not traced. */
class Object016b3ec0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae8a90: the base built from the name, the
     * vptr, the two references empty (0xae8bb2), then the body's kind 0x47 */
    Object016b3ec0(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x47;
    }

    virtual ~Object016b3ec0();

  private:
    AtomicRef0045c470<Object016b9108> held28; /* +0x28 */
    AtomicRef0045c470<Object016b9108> held30; /* +0x30 */
};

/* derived name: the type of Object016b3ec0 */
extern Type00503fb0 *D_582e918;

#endif
