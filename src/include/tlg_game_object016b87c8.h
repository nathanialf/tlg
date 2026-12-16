/* src/include/tlg_game_object016b87c8.h: the class whose vtable is at
 * 0x16b87c8 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B87C8_H
#define TLG_GAME_OBJECT016B87C8_H

#include "tlg_game_object016b85e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"

/* derived names: the class whose vtable is at 0x16b87c8
 * (config/vtables.derived.base.txt, stored by FUN_00c7f410 FUN_00c7fb50), derived from
 * Object016b85e0 (the class whose destructor is 0xc55550): the base's slots and fields are not traced,
 * so the bytes below the first member here are the base's or this class's.
 * Its own fields are traced only where its destructor FUN_00c7fb50 tears them
 * down (the counted references at +0x3a0, +0x398, +0x378, +0x300, the Name at +0x360, the record at +0x380); the rest are not traced. */
class Object016b87c8 : public Object016b85e0 /* derived name */
{
  public:
    Object016b87c8(const Name &name); /* FUN_00c7f410, not written */
    virtual ~Object016b87c8();

  private:
    u8 unknown238[0xc8];
    /* +0x300: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held300;
    u8 unknown308[0x58];
    Name name360; /* +0x360: released by the destructor (`mov eax, [rbx+0x360]; shl 5`) */
    u8 unknown364[0x14];
    /* +0x378: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held378;
    /* +0x380: torn down by the destructor (`lea rdi, [rbx+0x380]; call 0x134f620`) */
    Object0134f620 record380;
    /* +0x398: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held398;
    /* +0x3a0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held3a0;
    u8 unknown3a8[0x4];
    int sunIndex;               /* +0x3ac: registered "sunIndex" */
    float spotLightShadowScale; /* +0x3b0: registered "spotLightShadowScale" */
    u8 unknown3b4[0x2c];        /* to the registered 0x3e0 bytes ("Light") */
};

#endif
