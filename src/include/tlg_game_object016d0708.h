/* src/include/tlg_game_object016d0708.h: the class whose vtable is at
 * 0x16d0708 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D0708_H
#define TLG_GAME_OBJECT016D0708_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x016d0708
 * (config/vtables.derived.base.txt, stored by its creator FUN_00c2a5d0, where its
 * constructor is inlined), registered as "EffectRenderer" (regs.txt: 0x240 bytes,
 * parent "Entity", FUN_00e10cd0 0xe33dcb), derived from Object016b85e0 (the creator calls
 * that class's constructor 0xc55320 first and allocates 0x240 bytes,
 * `mov edi, 0x240` before operator new). */
class Object016d0708 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then zero at +0x238 and 1 at +0x23c (one eight-byte store) */
    Object016d0708(const Name &name) : Object016b85e0(name), flags(0), alive(1) {}

    /* empty and inline: a derived class's destructor runs Object016b85e0's
     * (0xc55550) itself as its tail (FUN_00e5aea0), and the copy emitted
     * with the vtable is slot 0's body at 0x80b1e0, one body for four such
     * classes (leaf_0080b1e0.cpp) */
    virtual ~Object016d0708() {}

  protected:
    unsigned flags; /* +0x238: "flags"; 0 from the constructor */
    int alive;      /* +0x23c: "alive"; 1 from the constructor */
};

extern Type00503fb0 *D_59389c0; /* derived name: the type of Object016d0708 */

#endif
