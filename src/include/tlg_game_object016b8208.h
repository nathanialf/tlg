/* src/include/tlg_game_object016b8208.h: the class whose vtable is at
 * 0x16b8208 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B8208_H
#define TLG_GAME_OBJECT016B8208_H

#include "tlg_game_object016b85e0.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16b8208
 * (config/vtables.derived.base.txt, stored by FUN_00c1e120 FUN_00c1e640), derived from
 * Object016b85e0 (the class whose destructor is 0xc55550): the base's slots and fields are not traced,
 * so the bytes below the first member here are the base's or this class's.
 * Its own fields are traced only where its destructor FUN_00c1e640 tears them
 * down (the counted references at +0x500, +0x4f8); the rest are not traced. */
class Object016b8208 : public Object016b85e0 /* derived name */
{
  public:
    Object016b8208(const Name &name); /* FUN_00c1e120, not written */
    virtual ~Object016b8208();

  private:
    u8 unknown238[0x2c0];
    /* +0x4f8: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held4f8;
    /* +0x500: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held500;
};

#endif
