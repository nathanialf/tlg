/* src/include/tlg_game_object016b4100.h: the class whose vtable is at 0x16b4100
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4100_H
#define TLG_GAME_OBJECT016B4100_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b4100
 * (config/vtables.derived.base.txt, stored by its creator FUN_00aea900 and
 * its destructor FUN_00aeaab0), 0x70 bytes (`mov edi, 0x70` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00aeaab0.cpp): the deleting one FUN_00aeac80 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 the empty body at 0x1af750; slot 6 FUN_00c1b350. */
class Object016b4100 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00aea900: the base built from the name, the
     * vptr, the arrays cleared with their owner indexes and states, then
     * the body: the kind 0x5f, the four ints from
     * +0x28 zero (`vmovdqu`) and the vector at +0x40 zero (`vmovdqa`, 0xaeaa60
     * to 0xaeaa6e) */
    Object016b4100(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x5f;
        unknown28 = 0;
        unknown2c = 0;
        unknown30 = 0;
        unknown34 = 0;
        unknown40 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    virtual ~Object016b4100();
    virtual void slot5(); /* derived name; the empty body at 0x1af750 */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown28; /* +0x28: zero from the constructor; not traced */
    int unknown2c; /* +0x2c: zero from the constructor; not traced */
    int unknown30; /* +0x30: zero from the constructor; not traced */
    int unknown34; /* +0x34: zero from the constructor; not traced */
    u8 unknown38[0x8];
    Float4A unknown40; /* +0x40: zero from the constructor; not traced */
    /* +0x50: an array of references with its lock (the word at +0x64),
     * emptied to no capacity by the destructor, then torn down (`call
     * 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array50;
    u8 unknown68[0x8]; /* not traced */
};

#endif
