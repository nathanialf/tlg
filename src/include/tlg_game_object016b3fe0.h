/* src/include/tlg_game_object016b3fe0.h: the class whose vtable is at 0x16b3fe0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3FE0_H
#define TLG_GAME_OBJECT016B3FE0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b3fe0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00ae99b0 and
 * its destructor FUN_00ae9b90), 0x80 bytes (`mov edi, 0x80` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00ae9b90.cpp): the deleting one FUN_00ae9d70 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 the empty body at 0x1af750; slot 6 FUN_00c1b350. */
class Object016b3fe0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00ae99b0: the base built from the name, the
     * vptr, the two arrays cleared with their owner indexes and states, then
     * the body's kind 0x66, the four ints from +0x28 zero (`vmovdqu`) and the
     * vector at +0x40 zero (`vmovdqa`, 0xae9b43 to 0xae9b51) */
    Object016b3fe0(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x66;
        unknown28 = 0;
        unknown2c = 0;
        unknown30 = 0;
        unknown34 = 0;
        unknown40 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    virtual ~Object016b3fe0();
    virtual void slot5(); /* derived name; the empty body at 0x1af750 */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown28; /* +0x28: zero from the constructor; not traced */
    int unknown2c; /* +0x2c: zero from the constructor; not traced */
    int unknown30; /* +0x30: zero from the constructor; not traced */
    int unknown34; /* +0x34: zero from the constructor; not traced */
    u8 unknown38[0x8];
    Float4A unknown40; /* +0x40: zero from the constructor (an aligned store); not traced */
    /* +0x50: an array of references with its lock (the word at +0x64),
     * torn down by the destructor (`call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array50;
    /* +0x68: an array of references with its lock (the word at +0x7c),
     * emptied to no capacity by the destructor, then torn down (`call
     * 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array68;
};

#endif
