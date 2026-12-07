/* src/include/tlg_game_object016a8b00.h: the class whose vtable is at 0x16a8b00
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8B00_H
#define TLG_GAME_OBJECT016A8B00_H

#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016a8710.h"

/* derived names: the class whose vtable is at 0x16a8b00
 * (config/vtables.derived.base.txt, stored by FUN_00366b30 FUN_00367020), derived from
 * Object01343880: its constructor clears +0x28 and +0x30 before its vptr is
 * stored (0x366b67, 0x366b6f), and its slots 5 and 6 are that class's
 * (0x58a0, 0x1343880); slots 7 and 8 are its own (FUN_003672e0 and
 * FUN_003677b0, declared; their bodies are not written here).
 * Its own fields are typed from the constructor's stores (FUN_00366b30) and
 * from where its destructor FUN_00367020 tears them down (the counted
 * references at +0x80, +0x78, +0x40, +0x38).
 * The creator FUN_003669d0 allocates 0x90 bytes (`mov edi, 0x90` before operator new). */
class Object016a8b00 : public Object01343880 /* derived name */
{
  public:
    Object016a8b00(const Name &name); /* FUN_00366b30, its row named after it (D15) */
    virtual ~Object016a8b00();
    void FUN_001af750(); /* slot 7: FUN_003672e0, not traced */
    void slot8();        /* derived name; FUN_003677b0, not traced */

  private:
    /* +0x38: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped); the
     * constructor gives it an object of the type at 0x57cf110 */
    AtomicRef0045c470<Object016b9108> held38;
    /* +0x40: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped); the
     * constructor gives it an object of the type at 0x57cfa78 */
    Ref00503fb0<Object016b9108> held40;
    void *unknown48; /* +0x48 */
    float unknown50; /* +0x50: 0.5 */
    /* +0x54: four pairs, made -1 and 1 and then set by the constructor's
     * body (one 32-byte store, 0x366e4c) */
    Pair00343430 pairs54[4];
    /* +0x78: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held78;
    /* +0x80: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held80;
    void *unknown88; /* +0x88 */
};

#endif
