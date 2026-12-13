/* src/include/tlg_game_object016b8af0.h: the class whose vtable is at 0x016b8af0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8AF0_H
#define TLG_GAME_OBJECT016B8AF0_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"

/* derived names: the class whose vtable is at 0x16b8af0
 * (config/vtables.derived.base.txt, stored by FUN_00c936d0 FUN_00c938a0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its constructor
 * FUN_00c936d0 clears the three counted references, sets the first two to
 * the object the global record's member at +0x38 holds at +0x30 (the
 * member read once, the object at each set), then the floats and the int.
 * The destructor FUN_00c938a0 releases the references, last first. */
class Object016b8af0 : public Object016b9108 /* derived name */
{
  public:
    Object016b8af0(const Name &name);
    virtual ~Object016b8af0();

  private:
    u8 unknown24[0xc];
    float unknown30;    /* +0x30: 1.0f from the constructor */
    float unknown34;    /* +0x34: 1.0f from the constructor */
    float unknown38[4]; /* +0x38: zero from the constructor; not traced */
    /* +0x48, +0x50: counted references another thread may replace, set by
     * the constructor by compare-and-swap (`lock cmpxchg [r14+0x48], rcx`),
     * released by the destructor (the pointer cleared, `cmp dword [r+8],
     * 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held48;
    AtomicRef0045c470<Object016b9108> held50;
    /* +0x58: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held58;
    int unknown60; /* +0x60: zero from the constructor */
    /* to 0x70 bytes: the type "MaterialDefinitionLayer" (D_593ab20, size
     * 0x70; FUN_00e10cd0 at 0xe444e9), `mov edi, 0x70` in the creator
     * FUN_00c93570; not traced */
    u8 unknown64[0xc];
};

#endif
