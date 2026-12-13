/* src/include/tlg_game_object016b4070.h: the class whose vtable is at 0x16b4070
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4070_H
#define TLG_GAME_OBJECT016B4070_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b4070
 * (config/vtables.derived.base.txt, stored by its creator FUN_00aea160 and
 * its destructor FUN_00aea350), 0x70 bytes (`mov edi, 0x70` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00aea350.cpp): the deleting one FUN_00aea530 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 the empty body at 0x1af750; slot 6 FUN_00c1b350. */
class Object016b4070 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00aea160: the base built from the name, the
     * vptr, the arrays cleared with their owner indexes and states, then
     * the body: the kind 0x68, zero at +0x3c, the four
     * ints from +0x28 zero and 1 at +0x38, in that order (0xaea2f3 to 0xaea309) */
    Object016b4070(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x68;
        unknown3c = 0;
        unknown28 = 0;
        unknown2c = 0;
        unknown30 = 0;
        unknown34 = 0;
        unknown38 = 1.0f;
    }

    virtual ~Object016b4070();
    virtual void slot5(); /* derived name; the empty body at 0x1af750 */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown28;   /* +0x28: zero from the constructor; not traced */
    int unknown2c;   /* +0x2c: zero from the constructor; not traced */
    int unknown30;   /* +0x30: zero from the constructor; not traced */
    int unknown34;   /* +0x34: zero from the constructor; not traced */
    float unknown38; /* +0x38: 1 from the constructor; not traced */
    int unknown3c;   /* +0x3c: zero from the constructor; not traced */
    /* +0x40: an array of references with its lock (the word at +0x54),
     * torn down by the destructor (`call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array40;
    /* +0x58: an array of references with its lock (the word at +0x6c),
     * emptied to no capacity by the destructor, then torn down (`call
     * 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array58;
};

#endif
