/* src/include/tlg_game_object016b7ad8.h: the class whose vtable is at 0x16b7ad8 (game region;
 * docs/TARGETS.md). data, packedAttributes and names are the registration's;
 * the others are derived. */
#ifndef TLG_GAME_OBJECT016B7AD8_H
#define TLG_GAME_OBJECT016B7AD8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b7ad8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00be56b0
 * and its complete destructor FUN_00be6290), derived from Object016b9108.
 * Registered "MultipleAnimationDataBind" (0x88 bytes, regs FUN_00be58a0
 * 0xbe5f2f): its file's data at +0x28, an array of counted references at
 * +0x58 and an array of Names at +0x70. The destructor's body is empty; the
 * members are torn down, last first, then the base's destructor is inlined
 * (its vptr store, then the two names). FUN_00be6430, slot 1, is the
 * deleting one. The destructor is the class's key function, so its unit
 * emits the vtable. */
class Object016b7ad8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00be56b0: the vptr, the data emptied, then
     * the two arrays empty, each with its owner index and its lock
     * (0xbe57e8 to 0xbe5857) */
    Object016b7ad8(const Name &name) : Object016b9108(name) {}

    virtual ~Object016b7ad8();

  private:
    u8 unknown24[0x4];                                           /* not traced */
    FileData00d44b30 data;                                       /* +0x28: registered */
    Array01343a80<Ref00503fb0<Object016b9108>> packedAttributes; /* +0x58: registered */
    Array01343a80<Name> names;                                   /* +0x70: registered */
};

extern Type00503fb0 *D_58b6460;

#endif
