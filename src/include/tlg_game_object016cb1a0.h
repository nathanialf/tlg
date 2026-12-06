/* src/include/tlg_game_object016cb1a0.h: the class whose vtable is at 0x16cb1a0,
 * the second base of Object016abb00 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016CB1A0_H
#define TLG_GAME_OBJECT016CB1A0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016cb108.h"
#include "tlg_game_object016cb240.h"
#include "tlg_game_object016cb260.h"

/* derived names: the class whose vtable is at 0x16cb1a0
 * (config/vtables.derived.base.txt, stored by FUN_005b05b0 FUN_005b14b0),
 * the second base of Object016abb00 at +0x190 of it: its vptr stored again
 * by that class's complete destructor 0x5b14b0 before its members go, with
 * no call (its destructor in line, 0x5b1c80). Object016cb260's members at
 * 0x20 bytes further on (Member0135c800 at +0xf0, two Member0135d360 at
 * +0x780 and +0xd50, Object016cb240 at +0x1320, their arrays' blocks and
 * 0x135c520 in the same order, tlg_game_object016cb260.h), seven names
 * before them, released last first (0x5b1e37 to 0x5b1fe0). 0x1470 bytes. */
class Object016cb1a0 /* derived name */
{
  public:
    virtual ~Object016cb1a0() {}

  private:
    u8 unknown8[0x10];
    Name name18; /* +0x18 */
    Name name1c; /* +0x1c */
    Name name20; /* +0x20 */
    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    Name name2c; /* +0x2c */
    Name name30; /* +0x30 */
    u8 unknown34[0xbc];
    Member0135c800 memberf0; /* +0xf0 */
    u8 unknown550[0x230];
    Member0135d360 member780;  /* +0x780 */
    Member0135d360 memberd50;  /* +0xd50 */
    Object016cb240 member1320; /* +0x1320: its destructor 0x135c520 called */
};

/* derived names: the class whose vtable is at 0x16abb00
 * (config/vtables.derived.base.txt, stored by its constructor FUN_005b05b0
 * and its complete destructor FUN_005b14b0), 0x1ea0 bytes (`mov edi,
 * 0x1ea0` before operator new in its creator FUN_005abd00): Object016cb108
 * first (the destructor ends in a jump to 0x1358d70), Object016cb1a0 at
 * +0x190 (the second vptr, 0x16abb70, stored at +0x190 beside the first).
 * The complete destructor (leaf_005b14b0.cpp, the class's key function, so
 * that file emits the vtable) empties the references at +0x1df8 and
 * +0x1e00 by exchange, then the members go, last first, and the bases;
 * FUN_005b1ff0, slot 1, is the deleting one. Its constructor FUN_005b05b0
 * is not written. */
class Object016abb00 : public Object016cb108, public Object016cb1a0 /* derived name */
{
  public:
    Object016abb00(const Name &name); /* FUN_005b05b0 */
    virtual ~Object016abb00();

  private:
    u8 unknown1600[0x6d4];
    Name name1cd4; /* +0x1cd4 */
    u8 unknown1cd8[0x40];
    /* +0x1d18 to +0x1d50: eight counted references, released last first */
    Ref00503fb0<Object016b9108> reference1d18; /* +0x1d18 */
    Ref00503fb0<Object016b9108> reference1d20; /* +0x1d20 */
    Ref00503fb0<Object016b9108> reference1d28; /* +0x1d28 */
    Ref00503fb0<Object016b9108> reference1d30; /* +0x1d30 */
    Ref00503fb0<Object016b9108> reference1d38; /* +0x1d38 */
    Ref00503fb0<Object016b9108> reference1d40; /* +0x1d40 */
    Ref00503fb0<Object016b9108> reference1d48; /* +0x1d48 */
    Ref00503fb0<Object016b9108> reference1d50; /* +0x1d50 */
    u8 unknown1d58[0xa0];
    AtomicRef0045c470<Object016b9108> held1df8; /* +0x1df8: emptied by exchange first */
    AtomicRef0045c470<Object016b9108> held1e00; /* +0x1e00: emptied by exchange first */
    Name name1e08;                              /* +0x1e08 */
    u8 unknown1e0c[0x34];
    /* +0x1e40 to +0x1e88: four arrays whose elements have no destructor;
     * the element types are not traced */
    Array05943280<u32> values1e40;
    Array05943280<u32> values1e58;
    Array05943280<u32> values1e70;
    Array05943280<u32> values1e88;
};

#endif
