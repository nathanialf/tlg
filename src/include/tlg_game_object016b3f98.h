/* src/include/tlg_game_object016b3f98.h: the class whose vtable is at 0x16b3f98
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3F98_H
#define TLG_GAME_OBJECT016B3F98_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b3f98
 * (config/vtables.derived.base.txt, stored by its creator FUN_00ae9610 and
 * its destructor FUN_00ae97c0), 0x50 bytes (`mov edi, 0x50` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00ae97c0.cpp): the deleting one FUN_00ae9990 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 the empty body at 0x1af750; slot 6 FUN_00c1b350. */
class Object016b3f98 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae9610: the base built from the name, the
     * vptr, zero at +0x28 and +0x2c and 1 at +0x30, the array cleared with
     * its owner index and state, then the body's kind 0x6c (0xae9733 to
     * 0xae9784) */
    Object016b3f98(const Name &name)
        : Object016b9108Kind(name), unknown28(0), unknown2c(0), unknown30(1.0f)
    {
        kind = 0x6c;
    }

    virtual ~Object016b3f98();
    virtual void slot5(); /* derived name; the empty body at 0x1af750 */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown28;   /* +0x28: zero from the constructor; not traced */
    int unknown2c;   /* +0x2c: zero from the constructor; not traced */
    float unknown30; /* +0x30: 1 from the constructor; not traced */
    u8 unknown34[0x4];
    /* +0x38: an array of references with its lock (the word at +0x4c),
     * emptied to no capacity by the destructor, then torn down (`call
     * 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array38;
};

#endif
