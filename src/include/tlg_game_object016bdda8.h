/* src/include/tlg_game_object016bdda8.h: the class whose vtable is at 0x16bdda8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BDDA8_H
#define TLG_GAME_OBJECT016BDDA8_H

#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: the class whose vtable is at 0x16bdda8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00e62c90 and
 * its destructor FUN_00e62e50), 0x70 bytes (`mov edi, 0x70` before
 * operator new in the creator). Its destructor is its key function (defined
 * out of line, leaf_00e62e50.cpp): the deleting one FUN_00e63020 calls it.
 * The creator clears +0x24 before the vptr and stores the kind there last
 * (Object016b9108Kind).
 * Its own slots: slot 5 FUN_00e63040; slot 6 FUN_00c1b350. */
class Object016bdda8 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00e62c90 (FlowEase, regs 0x5a8c890: 0x70
     * bytes, parent BhvNode): the kind zero, the array empty with its owner
     * index and its lock, then the body's kind 0x12 and the registered
     * values (0xe62df0 to 0xe62e1a; the points from 0x1548340) */
    Object016bdda8(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x12;
        debugFlags = 0;
        flowFlags = 0;
        initialValue = 0.0f;
        duration = 1.0f;
        threshold = 1.0e-5f;
        points = Float4A(0.65f, 0.0f, 0.35f, 1.0f);
    }

    virtual ~Object016bdda8();
    virtual void slot5(); /* derived name; FUN_00e63040, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

  private:
    u32 debugFlags;     /* +0x28: registered */
    u32 flowFlags;      /* +0x2c: registered */
    float initialValue; /* +0x30: registered */
    float duration;     /* +0x34: registered */
    float threshold;    /* +0x38: registered */
    Float4A points;     /* +0x40: registered (kind 7; vmovaps at 0xe62e1a) */
    /* +0x50: an array of references with its lock (the word at +0x64),
     * emptied to no capacity by the destructor, then torn down (`call
     * 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array50;
    u8 unknown68[0x8]; /* not traced */
};

extern Type00503fb0 *D_5a8c890;

#endif
