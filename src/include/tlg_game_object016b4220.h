/* src/include/tlg_game_object016b4220.h: the class whose vtable is at 0x16b4220
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4220_H
#define TLG_GAME_OBJECT016B4220_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b4220
 * (config/vtables.derived.base.txt, stored by its creator FUN_00aeba50 and
 * its destructor FUN_00aebca0), 0xa0 bytes (`mov edi, 0xa0` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00aebca0.cpp): the deleting one FUN_00aebf60 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 the empty body at 0x1af750; slot 6 FUN_00c1b350. */
class Object016b4220 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00aeba50: the base built from the name, the
     * vptr, the four arrays cleared with their owner indexes and states, then
     * the body's kind 0x63, zero at +0x28 and +0x78, zero and 1 at +0x7c
     * (0xaebc51 to 0xaebc66) */
    Object016b4220(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x63;
        unknown28 = 0;
        unknown78 = 0.0f;
        unknown7c = 0.0f;
        unknown80 = 1.0f;
    }

    virtual ~Object016b4220();
    virtual void slot5(); /* derived name; the empty body at 0x1af750 */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    int unknown28; /* +0x28: zero from the constructor; not traced */
    u8 unknown2c[0x4];
    /* +0x30: an array with its lock (the word at +0x44) whose destructor
     * only gives the block back (`movzx ecx, byte [rax-0x10]; cmp ecx,
     * 0xa`): its elements have no destructor; their type is not traced */
    Array01343a80<u32> array30;
    /* +0x48: an array with its lock (the word at +0x5c) whose destructor
     * only gives the block back (`movzx ecx, byte [rax-0x10]; cmp ecx,
     * 0xa`): its elements have no destructor; their type is not traced */
    Array01343a80<u32> array48;
    /* +0x60: an array with its lock (the word at +0x74) whose destructor
     * only gives the block back (`movzx ecx, byte [rax-0x10]; cmp ecx,
     * 0xa`): its elements have no destructor; their type is not traced */
    Array01343a80<u32> array60;
    float unknown78; /* +0x78: zero from the constructor; not traced */
    float unknown7c; /* +0x7c: zero from the constructor; not traced */
    float unknown80; /* +0x80: 1 from the constructor; not traced */
    u8 unknown84[0x4];
    /* +0x88: an array of references with its lock (the word at +0x9c),
     * emptied to no capacity by the destructor, then torn down (`call
     * 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array88;
};

#endif
