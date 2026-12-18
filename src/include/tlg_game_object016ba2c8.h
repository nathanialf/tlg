/* src/include/tlg_game_object016ba2c8.h: the class whose vtable is at 0x016ba2c8 (game region;
 * docs/TARGETS.md). The registered names are facts; the others are derived. */
#ifndef TLG_GAME_OBJECT016BA2C8_H
#define TLG_GAME_OBJECT016BA2C8_H

#include "tlg_game_object00d30550.h"
#include "tlg_game_node.h"

extern const float FLOAT_ZERO;

/* derived names: the class whose vtable is at 0x16ba2c8
 * (config/vtables.derived.base.txt, stored by FUN_00d42af0 FUN_00d42cb0), derived from
 * Object016ba268 (the class whose destructor is 0xd30550): the base's slots and fields are not traced,
 * so the bytes below the first member here are the base's or this class's.
 * Its own fields are traced only where its destructor FUN_00d42cb0 tears them
 * down (the counted references at +0x88, +0x80); the rest are not traced. */
class Object016ba2c8 : public Object016ba268 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d42af0 (RenderViewport, regs 0x59488e8:
     * 0x90 bytes, parent RenderResource): the base's list insertion, the
     * vptr, then +0x40 to +0x7c cleared (two overlapping ymm stores,
     * 0xd42c67, 0xd42c6d) and the references (0xd42c5a) */
    Object016ba2c8(const Name &name)
        : Object016ba268(name), unknown40(0), xoff(0), yoff(0), width(0), height(0),
          unknown54(FLOAT_ZERO), unknown58()
    {
    }

    virtual ~Object016ba2c8();

  private:
    u32 unknown40;      /* +0x40: zero from the constructor; not traced */
    int xoff;           /* +0x44: registered */
    int yoff;           /* +0x48: registered */
    u32 width;          /* +0x4c: registered */
    u32 height;         /* +0x50: registered */
    float unknown54;    /* +0x54: FLOAT_ZERO's copy from the constructor; not traced */
    u32 unknown58[0x9]; /* +0x58: zero from the constructor; not traced */
    /* +0x80: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held80;
    /* +0x88: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held88;
};

extern Type00503fb0 *D_59488e8;

#endif
