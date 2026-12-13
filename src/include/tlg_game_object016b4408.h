/* src/include/tlg_game_object016b4408.h: the class whose vtable is at
 * 0x16b4408 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4408_H
#define TLG_GAME_OBJECT016B4408_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived name: the class of the objects the array at +0x48 of
 * Object016b4408 holds, over the root (not traced): the destructor tears
 * that array down in line, an instantiation of its own, where the one at
 * +0x30 goes through the shared 0x134f620 (tlg_game_object0134f620.h) */
class Item016b4408_48 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b4408
 * (config/vtables.derived.base.txt, stored by its creator FUN_00af7ca0 and
 * its destructor FUN_00af7eb0), derived from Object016b9108 (the creator
 * calls 0xcb6310; the destructor ends in the root's body, the names at
 * +0x10 and +0xc dropped). 0x80 bytes (`mov edi, 0x80` before operator new
 * in the creator, which zeroes the reference and the three arrays, stores
 * the thread heap's index after each array and 0x4b at +0x24). Slots 2 to
 * 4 are the base's, slots 5 and 6 FUN_00c1b340 and FUN_00c1b350, as
 * Object016bddf0's. The destructor is the class's key function
 * (leaf_00af7eb0.cpp), so that unit emits the vtable and the destructors;
 * FUN_00af8620, slot 1, is the deleting one. */
class Object016b4408 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00af7ca0: the base built from the name, the
     * vptr, the reference null, the three arrays cleared with their owner
     * indexes and locks, the int at +0x78 zero, then the body's kind 0x4b
     * (0xaf7e6d, 0xaf7e75) */
    Object016b4408(const Name &name) : Object016b9108Kind(name), unknown78(0)
    {
        kind = 0x4b;
    }

    virtual ~Object016b4408();
    virtual void slot5(); /* derived name; FUN_00c1b340 */
    virtual void slot6(); /* derived name; FUN_00c1b350 */

  private:
    /* +0x28: emptied by compare-and-swap in the destructor's body, then
     * released again as a member */
    AtomicRef0045c470<Object016b9108> reference28;
    /* +0x30: each element emptied by compare-and-swap, then the elements
     * destroyed and an empty array assigned in the destructor's body, then
     * destroyed (0x134f620) */
    Array01343a80<Ref00503fb0<Object016b9108>> references30;
    Array01343a80<Ref00503fb0<Item016b4408_48>> items48; /* +0x48 */
    /* +0x60: elements with no destructor (only the block is released); not
     * traced */
    Array01343a80<unsigned> values60;
    int unknown78; /* +0x78: zero from the creator; not traced */
};

/* derived name: the type of Object016b4408 (PaUpdateNode) */
extern Type00503fb0 *D_58303d8;

#endif
