/* src/include/tlg_game_object0139d760.h: the class whose destructor is
 * 0x139d760, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT0139D760_H
#define TLG_GAME_OBJECT0139D760_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16bab08
 * (config/vtables.derived.base.txt, stored by FUN_00b7d020 FUN_00d70ae0
 * FUN_00d88310 FUN_0139d760), derived from Object016b9108; its complete
 * destructor is 0x139d760 (leaf_0139d760.cpp; the row is named for the
 * address, the symbol for the vtable). The classes derived from it
 * tail-call that destructor from their own (the files that include this
 * header). Its fields are traced only where the destructor tears them down;
 * its other slots are not traced. */
class Object016bab08 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016bab08();

  private:
    u8 unknown24[0x94];
    /* +0xb8: the names, released first to last (the destructor's loop
     * `inc ebx; cmp ebx, eax; jb`) and the block given back */
    Array05943280<Name> names;
    /* +0xd0 and +0xd8: counted references, released by the destructor (the
     * pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> heldD0;
    Ref00503fb0<Object016b9108> heldD8;
    Name nameE0; /* +0xe0: released by the destructor first */
};

#endif
