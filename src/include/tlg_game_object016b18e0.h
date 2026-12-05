/* src/include/tlg_game_object016b18e0.h: the class whose vtable is at 0x16b1808
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B18E0_H
#define TLG_GAME_OBJECT016B18E0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b1808
 * (config/vtables.derived.base.txt, stored by its creator FUN_009b44d0, where
 * its constructor is inlined, and by its destructor FUN_01384f20), derived
 * from Object016b9108Kind: the creator stores 0 at +0x24 before the vptr.
 * 0x58 bytes (`mov edi, 0x58` before operator new in the creator). Two
 * counted references at +0x28 and +0x30 and an array of Names at +0x40,
 * released by the destructor; the int at +0x38 is not traced. */
class Object016b18e0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name (0 at +0x24), the vptr, the
     * array and the references empty (16-byte stores from +0x40 and +0x28),
     * 0 at +0x38, the array's owner index from the thread's heap and its lock
     * free */
    Object016b18e0(const Name &name) : Object016b9108Kind(name), unknown38(0) {}

    /* the destructor is written in the class: the complete one, FUN_01384cb0,
     * is a jump to the base-object one, FUN_01384f20 (the array's Names
     * released and its block freed, the references released, the last first,
     * then the root's destructor in line), and the deleting one, FUN_01384cc0, calls
     * it. The class has no key function, so the creator's unit emits the
     * vtable with them. */
    virtual ~Object016b18e0() {}

  private:
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    int unknown38;                      /* +0x38: 0 from the constructor; not traced */
    Array01343a80<Name> names40;        /* +0x40 */
};

#endif
