/* src/include/tlg_game_object016b3da0.h: the class whose vtable is at 0x16b3da0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3DA0_H
#define TLG_GAME_OBJECT016B3DA0_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b3da0
 * (config/vtables.derived.base.txt), derived from Object016b9108Kind: counted
 * references at +0x28 and +0x30, which its destructor's body empties by
 * compare-and-swap, the first first, before the members' own destructors
 * and the base's run. FUN_00ae7f60, slot 1, is the deleting destructor. The
 * other fields are not traced. */
class Object016b3da0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae7b20: the base built from the name, the
     * vptr, both references null in one 16-byte store, then the body's kind
     * 0x40 (0xae7c3f to 0xae7c48) */
    Object016b3da0(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x40;
    }

    virtual ~Object016b3da0();

  private:
    /* +0x28, +0x30: registered "BhvNode" both (CustomAnimationAdd1, regs
     * FUN_005ccd60 0x5ceadf) */
    AtomicRef0045c470<Object016b9108> held28;
    AtomicRef0045c470<Object016b9108> held30;
};

#endif
