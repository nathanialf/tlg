/* src/include/tlg_game_object016b8640.h: the class whose vtable is at
 * 0x16b8640 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B8640_H
#define TLG_GAME_OBJECT016B8640_H

#include "tlg_game_object016b85e0.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16b8640
 * (config/vtables.derived.base.txt, stored by FUN_00c5e000 FUN_00c5eb00), derived from
 * Object016b85e0 (the class whose destructor is 0xc55550): the base's slots and fields are not traced,
 * so the bytes below the first member here are the base's or this class's.
 * Its own fields are traced only where its destructor FUN_00c5eb00 tears them
 * down (the counted references at +0x2e0, +0x2d8, +0x2d0, +0x2c8, +0x2c0, +0x2b8, +0x2b0, +0x260, +0x258, +0x250, +0x248, +0x240, +0x238); the rest are not traced. */
class Object016b8640 : public Object016b85e0 /* derived name */
{
  public:
    Object016b8640(const Name &name); /* FUN_00c5e000, not written */
    virtual ~Object016b8640();

  private:
    /* +0x238: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held238;
    /* +0x240: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held240;
    /* +0x248: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held248;
    /* +0x250: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held250;
    /* +0x258: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held258;
    /* +0x260: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held260;
    u8 unknown268[0x48];
    /* +0x2b0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held2b0;
    /* +0x2b8: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held2b8;
    /* +0x2c0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held2c0;
    /* +0x2c8: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held2c8;
    /* +0x2d0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held2d0;
    /* +0x2d8: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held2d8;
    /* +0x2e0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held2e0;
    u8 unknown2e8[0x28]; /* to the registered 0x310 bytes ("Environment") */
};

#endif
