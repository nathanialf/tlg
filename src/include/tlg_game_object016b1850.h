/* src/include/tlg_game_object016b1850.h: the class whose vtable is at 0x16b1850
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1850_H
#define TLG_GAME_OBJECT016B1850_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01382e60.h"
#include "tlg_game_object016b9108_inline.h"

/* derived name: the type of the node's component slot 6 asks
 * (tlg_game_base016b4560.h declares it too) */
extern Type00503fb0 *D_57fd340;

/* derived names: that component as slot 6 asks it (here and in
 * Object016b1898's): its slot 9, an int
 * (Object016cb108's own is 0x42d0's `return 0`) */
class Component009f0ae0 : public Object01343880 /* derived name */
{
  public:
    virtual int slot9(); /* derived name; not traced */
};

/* derived names: the class whose vtable is at 0x16b1850
 * (config/vtables.derived.base.txt, stored by its creator FUN_009b41f0, where its
 * constructor is inlined, and by its destructor FUN_013852e0), derived from
 * Object016cd6e0 (tlg_game_object016b9108_inline.h): its slot 5 is that
 * class's (FUN_01384830, the vtable's slot 5), and the creator stores 0 at
 * +0x24, that class's flag, before the vptr. 0x40 bytes (`mov edi, 0x40`
 * before operator new in the creator). Two counted references at +0x28 and
 * +0x30, released by the destructor, and an int at +0x38 slot 6 compares
 * with the node's component's. */
class Object016b1850 : public Object016cd6e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name (0 at +0x24),
     * the vptr, the references empty (one 16-byte store from +0x28) and 0 at
     * +0x38 */
    Object016b1850(const Name &name) : Object016cd6e0(name), unknown38(0) {}

    /* the destructor is written in the class: the complete one, FUN_01384c50,
     * is a jump to the base-object one, FUN_013852e0 (the references released,
     * the last first, then the root's destructor in line, as FUN_004af8a0's
     * class does), and the deleting one, FUN_01384c60, calls it. The class has
     * no key function, so the creator's unit emits the vtable with them. */
    virtual ~Object016b1850() {}

    /* FUN_009f0ae0 (leaf_009b41f0.cpp, the class's key function) */
    virtual Object01382e60 slot6(Object016b85e0 *node, void *second); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    int unknown38;                      /* +0x38: 0 from the constructor; compared by slot 6 */
};

#endif
