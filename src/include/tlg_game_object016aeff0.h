/* src/include/tlg_game_object016aeff0.h: the class whose vtable is at
 * 0x16aeff0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEFF0_H
#define TLG_GAME_OBJECT016AEFF0_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c81c0.h"

class Object016bdb18; /* tlg_game_object016bdb18.h */

/* derived names: the class whose vtable is at 0x16aeff0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00848f80 and
 * its destructor FUN_00849620), derived from Object016c81c0 (the destructor
 * ends in that class's, `jmp 0xd687e0`). 0x110 bytes (`mov edi, 0x110`
 * before operator new in the creator). Its fields are traced where the
 * destructor tears them down. The destructor is the class's key function
 * (leaf_00849620.cpp), so that unit emits the vtable and the destructors. */
class Object016aeff0 : public Object016c81c0 /* derived name */
{
  public:
    virtual ~Object016aeff0();

    /* FUN_00849e00: the node offered for the reference at +0xd8, called for
     * each element of the array at +0x98 by FUN_0084a0a0 (0x84acb2); see
     * leaf_00849e00.cpp */
    int
    offer(Object016b85e0 *
              node); /* derived name: 1 when the node was taken (`test eax, eax` after each call) */

  private:
    /* called first by the destructor with the object (0x849637); see
     * leaf_00849a60.cpp */
    void FUN_00849a60(); /* derived name */

    Object0134f620 refs98;              /* +0x98 */
    Ref00503fb0<Object016b9108> heldb0; /* +0xb0 */
    Ref00503fb0<Object016b9108> heldb8; /* +0xb8 */
    Ref00503fb0<Object016b9108> heldc0; /* +0xc0 */
    Ref00503fb0<Object016b9108> heldc8; /* +0xc8 */
    Ref00503fb0<Object016b9108> heldd0; /* +0xd0 */
    Ref00503fb0<Object016b85e0> heldd8; /* +0xd8: a scene node (FUN_00849e00) */
    Object016bdb18 *linkede0; /* +0xe0: its links taken out, then cleared, by FUN_00849a60 */
    void *unknowne8;          /* +0xe8: cleared by FUN_00849a60; not traced */
    float unknownf0;          /* +0xf0: 30 from the creator; not traced */
    u8 unknownf4[0x4];
    Ref00503fb0<Object016b9108> heldf8;  /* +0xf8 */
    Ref00503fb0<Object016b9108> held100; /* +0x100 */
    u8 unknown108[0x8];
};

#endif
