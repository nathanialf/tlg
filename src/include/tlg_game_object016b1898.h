/* src/include/tlg_game_object016b1898.h: the class whose vtable is at 0x16b1898
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1898_H
#define TLG_GAME_OBJECT016B1898_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b1898
 * (config/vtables.derived.base.txt, stored by its creator FUN_009b4360, where its
 * constructor is inlined, and by its destructor FUN_01385140), derived from
 * Object016b9108Kind: the creator stores 0 at +0x24 before the vptr, the
 * kind its derived classes leave as it is. 0x40 bytes (`mov edi, 0x40`
 * before operator new in the creator). Two counted references at +0x28 and
 * +0x30, released by the destructor; the int at +0x38 is not traced. */
class Object016b1898 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name (0 at +0x24),
     * the vptr, the references empty (one 16-byte store from +0x28) and 0 at
     * +0x38 */
    Object016b1898(const Name &name) : Object016b9108Kind(name), unknown38(0) {}

    /* the destructor is written in the class: the complete one, FUN_01384c80,
     * is a jump to the base-object one, FUN_01385140 (the references released,
     * the last first, then the root's destructor in line, as FUN_004af8a0's
     * class does), and the deleting one, FUN_01384c90, calls it. The class has
     * no key function, so the creator's unit emits the vtable with them. */
    virtual ~Object016b1898() {}

  private:
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    int unknown38;                      /* +0x38: 0 from the constructor; not traced */
};

#endif
