/* src/include/tlg_game_object016aa8e0.h: the class whose vtable is at 0x16aa8e0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AA8E0_H
#define TLG_GAME_OBJECT016AA8E0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01353b30.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016aaa40.h"

/* derived names: the class whose vtable is at 0x16aa8e0
 * (config/vtables.derived.base.txt, stored by FUN_004f3ad0 FUN_004f3df0), 0x550 bytes
 * (`mov edi, 0x550` before operator new in its creator FUN_004f3970),
 * derived from Object016aaa40 (its destructor, like Object016aa6e0's, calls
 * FUN_00502f90 first and ends in that class's, `jmp 0x500bf0`). Its
 * constructor FUN_004f3ad0 is not written; its fields are traced where the
 * destructor tears them down. The destructor is the class's key function
 * (leaf_004f3df0.cpp), so that unit emits the vtable and the destructors. */
class Object016aa8e0 : public Object016aaa40 /* derived name */
{
  public:
    Object016aa8e0(const Name &name); /* FUN_004f3ad0 */
    virtual ~Object016aa8e0();

  private:
    u8 unknown1a0[0xb0];
    Ref00503fb0<Object016b9108> held250; /* +0x250 */
    Array01343a80<Name> names258;        /* +0x258 */
    u8 unknown270[0x40];
    Ref00503fb0<Object016b9108> held2b0; /* +0x2b0 */
    Ref00503fb0<Object016b9108> held2b8; /* +0x2b8 */
    Array01343a80<u32> values2c0;        /* +0x2c0: elements not traced */
    Array01343a80<u32> values2d8;        /* +0x2d8: elements not traced */
    u8 unknown2f0[0x70];
    Object0134f620 refs360; /* +0x360 */
    u8 unknown378[0x28];
    Object01353b30 member3a0; /* +0x3a0 */
    u8 unknown3a8[0x190];
    Name name538; /* +0x538 */
    u8 unknown53c[0x14];
};

#endif
