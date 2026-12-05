/* src/include/tlg_game_object016b4d88.h: the class whose vtable is at
 * 0x16b4d88 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4D88_H
#define TLG_GAME_OBJECT016B4D88_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b4d88
 * (config/vtables.derived.base.txt, stored by FUN_00b1af80 FUN_00b1b110
 * FUN_00b1b240), derived from Object016b9108. 0x40 bytes (`mov edi,
 * 0x40` before operator new in the creator). Its own fields are traced
 * where its creator FUN_00b1af80 sets them and its destructor FUN_00b1b110
 * tears them down. The destructor is implicit (see the class). */
class Object016b4d88 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the array cleared
     * (`vmovdqu [r15+0x28], xmm0`), its owner index from the thread's heap and
     * its state */
    Object016b4d88(const Name &name) : Object016b9108(name) {}

    /* no destructor is declared: the complete one FUN_00b1b110 follows the
     * creator FUN_00b1af80 and the deleting one FUN_00b1b240 follows it, so the
     * class has no key function and the creator's unit emits the vtable with
     * both. The implicit destructor carries the inline hint: the deleting one
     * holds the complete one's body, as the base's does (Object016cc2d0's
     * form). */

  private:
    Array01343a80<Name> names28; /* +0x28: an array of Names, each released by the destructor */
};

#endif
