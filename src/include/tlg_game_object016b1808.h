/* src/include/tlg_game_object016b1808.h: the class whose vtable is at 0x16b1808
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1808_H
#define TLG_GAME_OBJECT016B1808_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01382e60.h"
#include "tlg_game_object016b9108_inline.h"

/* derived names: the class whose vtable is at 0x16b1808
 * (config/vtables.derived.base.txt, stored by its creator FUN_009b4050, where
 * its constructor is inlined, and by its destructor FUN_01385480), derived
 * from Object016cd698 (tlg_game_object016b9108_inline.h): its slot 5 is that
 * class's (FUN_01384810, the vtable's slot 5, as Object016b1928's), and +0x24
 * is left as that class's constructor leaves it. 0x58 bytes (`mov edi, 0x58` before operator new in the creator). Two
 * counted references at +0x28 and +0x30 and an array of them at +0x40 (the
 * children, each asked through slot 5 by slot 6), released by the
 * destructor; the int at +0x38 is slot 6's mode. */
class Object016b1808 : public Object016cd698 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the
     * array and the references empty (16-byte stores from +0x40 and +0x28),
     * 0 at +0x38, the array's owner index from the thread's heap and its lock
     * free */
    Object016b1808(const Name &name) : Object016cd698(name), mode(0) {}

    /* the destructor is written in the class: the complete one, FUN_01384c20,
     * is a jump to the base-object one, FUN_01385480 (the array's destructor
     * FUN_0134f620 called, the references released, the last first, then the
     * root's destructor in line), and the deleting one, FUN_01384c30, calls
     * it. Slot 6 is the class's key function, defined in the creator's unit,
     * so that unit emits the vtable with them. */
    virtual ~Object016b1808() {}

    /* FUN_009f04a0 (leaf_009b4050.cpp, the class's key function) */
    virtual Object01382e60 slot6(Object016b85e0 *node, void *second); /* derived name */

  private:
    Ref00503fb0<Object016b9108> held28; /* +0x28 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    /* +0x38: 0 from the constructor; slot 6 ends the walk on the first child
     * that fails with 0 and on the first that succeeds with 1 (derived name) */
    int mode;
    Array01343a80<Ref00503fb0<Object016b9108>> references40; /* +0x40 */
};

#endif
