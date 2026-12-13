/* src/include/tlg_game_object016b4190.h: the class whose vtable is at 0x16b4190
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B4190_H
#define TLG_GAME_OBJECT016B4190_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16b4190
 * (config/vtables.derived.base.txt, stored by its creator FUN_00aeb030 and
 * its destructor FUN_00aeb270), 0x90 bytes (`mov edi, 0x90` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00aeb270.cpp): the deleting one FUN_00aeb520 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 the empty body at 0x1af750; slot 6 FUN_00c1b350. */
class Object016b4190 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00aeb030: the base built from the name, the
     * vptr, the four arrays cleared with their owner indexes and states, then
     * the body's `mov qword [r15+0x24], 0x64` (the kind and the int after
     * it) */
    Object016b4190(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x64;
        unknown28 = 0;
    }

    virtual ~Object016b4190();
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
    /* +0x78: an array of references with its lock (the word at +0x8c),
     * emptied to no capacity by the destructor, then torn down (`call
     * 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array78;
};

#endif
