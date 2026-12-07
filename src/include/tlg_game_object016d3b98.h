/* src/include/tlg_game_object016d3b98.h: the class of the vtable at
 * 0x16d3b98 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D3B98_H
#define TLG_GAME_OBJECT016D3B98_H

#include "tlg_game_block.h"
#include "tlg_game_object013d6840.h"

/* derived names: the class of the vtable at 0x16d3b98
 * (config/vtables.derived.base.txt; made by FUN_013d31a0): an array of 32-bit
 * values at +0x18 and an Object013d6840 at +0x30 (its vtable 0x16d3b70 stored
 * at 0x13d66fa, its values at +0x48). Its complete destructor 0x13d66e0 runs
 * the member's destructor, inlined from leaf_013d6840.cpp, then releases the
 * block of the values at +0x18, and calls no base; the deleting one 0x13d6790
 * is the compiler's. The other members are not traced. */
class Object016d3b98 : public Head013d6840<u32> /* derived name */
{
  public:
    /* inlined into FUN_013d31a0: the shape of Object013d6840's, then the
     * member's */
    Object016d3b98() : Head013d6840(&values18) {}

    virtual ~Object016d3b98();

    /* slot 2 (FUN_013d4910, also called directly by FUN_013d3b20): the
     * values made 64 zeros, then the member's own reset (0x13d4870) in line */
    virtual void reset(); /* derived name */

  private:
    Array01343a80<u32> values18; /* +0x18 */
    Object013d6840 unknown30;    /* +0x30 */
};

/* derived names: the class of the vtable at 0x16d3b48
 * (config/vtables.derived.base.txt), 0x240 bytes: the head of
 * Object013d6840's shape, five Object016d3b98 and an Object013d6840 (slot 2,
 * FUN_013d3b20 in leaf_013d3b20.cpp, resets each). Its destructor
 * (FUN_013d35e0, the base object destructor, reached from slot 0's 0x13d68f0)
 * is in leaf_013d66e0.cpp. */
class Object016d3b48 : public Head013d6840<u32> /* derived name */
{
  public:
    /* FUN_013d31a0 (called by FUN_00f58fd0 and FUN_01215b10): the members
     * made in order, every constructor in line */
    Object016d3b48();

    virtual ~Object016d3b48();
    virtual void reset(); /* derived name: slot 2, FUN_013d3b20 */

  private:
    Array01343a80<u32> values18; /* +0x18 */
    Object016d3b98 part30;       /* +0x30 */
    Object016d3b98 part90;       /* +0x90 */
    Object016d3b98 partf0;       /* +0xf0 */
    Object016d3b98 part150;      /* +0x150 */
    Object016d3b98 part1b0;      /* +0x1b0 */
    Object013d6840 last;         /* +0x210 */
};

#endif
