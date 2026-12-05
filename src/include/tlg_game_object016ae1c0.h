/* src/include/tlg_game_object016ae1c0.h: the class whose vtable is at 0x16ae1c0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE1C0_H
#define TLG_GAME_OBJECT016AE1C0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the counted object the arrays of references at
 * +0x2b0 of the class below refer to; nothing of it is traced but
 * its base (the arrays' destructor is held in line, one of its own) */
class Item016ae1c0 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16ae1c0
 * (config/vtables.derived.base.txt, stored by FUN_007f8f10 FUN_007f9370), 0x440 bytes
 * (`mov edi, 0x440` before operator new in its creator FUN_007f4f70),
 * derived from Object016b85e0 (its constructor 0x7f8f10 first calls 0xc55320, that
 * class's constructor). Its constructor is not written; its fields are
 * traced where the destructor (leaf_007f9370.cpp, the class's key function,
 * so that unit emits the vtable) tears them down: arrays of counted
 * references, arrays of names, arrays of values with no destructor (their elements not
 * traced), names and a counted reference. */
class Object016ae1c0 : public Object016b85e0 /* derived name */
{
  public:
    Object016ae1c0(const Name &name); /* 0x7f8f10, its row named after it (D15) */
    virtual ~Object016ae1c0();

  private:
    /* called first by the destructor with the object (0x7f938b); not
     * traced */
    void FUN_007f9b40(); /* derived name */

    u8 unknown238[0x10];
    Array01343a80<Ref00503fb0<Object016b9108>> references248; /* +0x248 */
    u8 unknown260[0x8];
    Name name268; /* +0x268 */
    Name name26c; /* +0x26c */
    Name name270; /* +0x270 */
    u8 unknown274[0xc];
    Array01343a80<Ref00503fb0<Object016b9108>> references280; /* +0x280 */
    Array01343a80<Ref00503fb0<Object016b9108>> references298; /* +0x298 */
    Array01343a80<Ref00503fb0<Item016ae1c0>> references2b0;   /* +0x2b0 */
    u8 unknown2c8[0x38];
    Array01343a80<Name> names300; /* +0x300 */
    Name name318;                 /* +0x318 */
    u8 unknown31c[0x14];
    Array01343a80<Ref00503fb0<Object016b9108>> references330; /* +0x330 */
    Array01343a80<Ref00503fb0<Object016b9108>> references348; /* +0x348 */
    Array01343a80<Name> names360;                             /* +0x360 */
    Array01343a80<Name> names378;                             /* +0x378 */
    Array01343a80<Name> names390;                             /* +0x390 */
    Array01343a80<Name> names3a8;                             /* +0x3a8 */
    u8 unknown3c0[0xc];
    Name name3cc; /* +0x3cc */
    u8 unknown3d0[0x8];
    Array01343a80<Name> names3d8; /* +0x3d8 */
    Array01343a80<Name> names3f0; /* +0x3f0 */
    u8 unknown408[0x10];
    Name name418; /* +0x418 */
    u8 unknown41c[0xc];
    Ref00503fb0<Object016b9108> held428; /* +0x428 */
    u8 unknown430[0x10];
};

#endif
