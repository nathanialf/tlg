/* src/include/tlg_game_object016cefb0.h: the class whose vtable is at
 * 0x16cefb0 (config/vtables.derived.base.txt; stored by FUN_00b383d0),
 * laid out as tlg_game_object016cf9f8.h's first two bases: secondary vtables
 * at offsets to top -0x10 (three slots, the family's 0x137bf90, 0x137bfe0,
 * 0x137bff0), -0x28 (the thunk 0x1393780 of the primary slot 5,
 * FUN_013939a0), -0x30 (0x1393790: FUN_01393820, slot 4, then 1) and -0x38
 * (the thunk 0x13937b0 of the primary slot 7, FUN_01393b00, and 0x58a0).
 * Slots 0 and 1 are the family's 0x137bf60 and 0x137bf70. 0xa0 bytes
 * (FUN_00b383d0: `mov edi, 0xa0`). All names derived. */
#ifndef TLG_GAME_OBJECT016CEFB0_H
#define TLG_GAME_OBJECT016CEFB0_H

#include "tlg_game_object016cf9f8.h"

class Base016cefb0_28 /* derived name */
{
  public:
    virtual void FUN_013939a0() = 0; /* derived name */
};

class Base016cefb0_30 /* derived name */
{
  public:
    virtual int FUN_01393820() = 0; /* derived name; its thunk 0x1393790 */
};

/* derived names: the objects FUN_01393820 reads at +0x40, +0x48 and +0x58
 * (leaf_01393820.cpp) */
struct Object01393820_40;
class Object01393820_48;
struct Object01393820_58;

class Base016cefb0_38 /* derived name */
{
  public:
    virtual void FUN_01393b00() = 0; /* derived name; parameters not traced */
    virtual void slot1() = 0;        /* derived name; 0x58a0, not traced */
};

class Object016cefb0 /* derived name */
    : public Base016cf9f8_0,
      public Base016cf9f8_10,
      public Base016cefb0_28,
      public Base016cefb0_30,
      public Base016cefb0_38
{
  public:
    /* Slots 3 and 4 of the primary vtable (0x13937c0, 0x1393820). */
    virtual void slot3(); /* derived name; not traced */
    /* the overrider of the base at +0x30's one slot (its thunk 0x1393790
     * calls it and returns 1, the constant folded) */
    int FUN_01393820();
    /* Slot 5 of the primary vtable (its pointer at 0x16cefe8). */
    void FUN_013939a0();

  private:
    Object01393820_40 *unknown40; /* +0x40 */
    Object01393820_48 *unknown48; /* +0x48 */
    u8 unknown50[8];
    Object01393820_58 *unknown58; /* +0x58: FUN_013939a0 does nothing without it */
    int unknown60;                /* +0x60: likewise; FUN_01393820 ors it into +0x48's flags */
    u8 unknown64[4];
    float unknown68; /* +0x68 */
    u8 unknown6c[4];
    int unknown70;   /* +0x70 */
    float unknown74; /* +0x74 */
    int unknown78;   /* +0x78 */
    u8 unknown7c[8];
    int unknown84; /* +0x84: cleared by FUN_01393820 */
    u8 unknown88[8];
    /* +0x90: the direction of the last element of the lists FUN_013939a0
     * walks, normalised */
    Direction0137c090 direction;
};

#endif
