/* src/include/tlg_game_object016b40b8.h: the class whose vtable is at 0x16b40b8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B40B8_H
#define TLG_GAME_OBJECT016B40B8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b40b8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00aea550 and
 * its destructor FUN_00aea710), 0x70 bytes (`mov edi, 0x70` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00aea710.cpp): the deleting one FUN_00aea8e0 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 the empty body at 0x1af750; slot 6 FUN_00c1b350. */
class Object016b40b8 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00aea550: the base built from the name, the
     * vptr, the arrays cleared with their owner indexes and states, then
     * the body: the kind 0x69, zero at +0x28, the four
     * floats from +0x2c (0, 1, 1, 1e-5: one unaligned vector) and the vector at
     * +0x40 (0.65, 0, 0.35, 1: an aligned store; 0xaea6bc to 0xaea6d2) */
    Object016b40b8(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x69;
        unknown28 = 0;
        unknown40 = Float4A(0.65f, 0.0f, 0.35f, 1.0f);
        unknown2c = 0.0f;
        unknown30 = 1.0f;
        unknown34 = 1.0f;
        unknown38 = 1e-05f;
    }

    virtual ~Object016b40b8();
    virtual void slot5(); /* derived name; the empty body at 0x1af750 */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown28;   /* +0x28: zero from the constructor; not traced */
    float unknown2c; /* +0x2c: not traced */
    float unknown30; /* +0x30: not traced */
    float unknown34; /* +0x34: not traced */
    float unknown38; /* +0x38: not traced */
    u8 unknown3c[0x4];
    Float4A unknown40; /* +0x40: not traced */
    /* +0x50: an array of references with its lock (the word at +0x64),
     * emptied to no capacity by the destructor, then torn down (`call
     * 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array50;
    u8 unknown68[0x8]; /* not traced */
};

#endif
