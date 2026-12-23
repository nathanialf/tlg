/* src/include/tlg_game_object013d6840.h: the class whose vtable is at
 * 0x16d3b70 (game region; docs/TARGETS.md), its destructor in
 * leaf_013d6840.cpp, and a member at +0x30 of the class whose vtable is at
 * 0x16d3b98 (leaf_013d66e0.cpp). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013D6840_H
#define TLG_GAME_OBJECT013D6840_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"

/* derived names: the head the classes of this shape share, a
 * non-polymorphic base after the vptr: a pointer to the values the class
 * holds and an int. Each constructor stores both before the vptr, which is
 * stored before the values are made (`mov [rbx+0x8], rax; mov dword
 * [rbx+0x10], 0; mov [rbx], rcx` at 0x13d31c0, then the values at +0x18).
 * The values are 32-bit words in every class of the shape but
 * Object016d4b78, whose words clear themselves (tlg_game_object016d4b78.h),
 * and Object016d4348, whose values are floats. */
template <class T> struct Head013d6840 { /* derived name */

    explicit Head013d6840(Array01343a80<T> *values) : active(values), unknown10(0) {}

    Array01343a80<T> *active; /* +0x8 */
    int unknown10;            /* +0x10 */
};

/* derived names: the class of the vtable at 0x16d3b70
 * (config/vtables.derived.base.txt): its destructor (FUN_013d6840) stores
 * the vtable and releases the block the pointer at +0x18 holds
 * (tlg_game_block.h). The destructor is the class's key function, so
 * leaf_013d6840.cpp emits the vtable. The other members are not traced. */
class Object013d6840 : public Head013d6840<u32> /* derived name */
{
  public:
    /* inlined into the constructors of the classes holding it (FUN_013d31a0:
     * the head given its own values, then the values made empty with
     * their lock word free) */
    Object013d6840() : Head013d6840(&values18) {}

    virtual ~Object013d6840();

    /* slot 2 (FUN_013d4870): the values made 72 zeros, the block reallocated
     * to exactly 72 when the capacity differs */
    virtual void reset(); /* derived name */

  private:
    Array01343a80<u32> values18; /* +0x18: owned by the object, released by the destructor */
};

/* derived names: the class of the vtable at 0x16d4348
 * (config/vtables.derived.base.txt), 0x210 bytes: the head and values of
 * Object013d6840's shape and ten Object013d6840. Its destructor 0x13e4510
 * (leaf_013e4510.cpp; reached from slot 0's 0x13e44e0, leaf_013e44e0.cpp)
 * is the class's key function; slot 2 (0x13dca50, called by FUN_013dc9a0
 * for the member at +0x30 of Object016d4b78) is in leaf_013dca50.cpp.
 * The values are floats, two for each of the 184 words of Object016d4b78: a
 * value as it was and as it is faded (Object016d4b58::faded, 0xfb8ba3). */
class Object016d4348 : public Head013d6840<float> /* derived name */
{
  public:
    /* FUN_013dfef0 (called by FUN_00f96270, FUN_00fe2710, FUN_01227740 and
     * FUN_0124f080): the members made in order, every constructor in line */
    Object016d4348();

    virtual ~Object016d4348();
    virtual void reset(); /* derived name: slot 2, 0x13dca50 */

  private:
    Array01343a80<float> values18; /* +0x18 */
    Object013d6840 parts[10];      /* +0x30 */
};

#endif
