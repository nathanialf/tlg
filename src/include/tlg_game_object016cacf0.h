/* src/include/tlg_game_object016cacf0.h: the class whose vtable is at 0x16cacf0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CACF0_H
#define TLG_GAME_OBJECT016CACF0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16cacf0
 * (config/vtables.derived.base.txt, stored by 0x422e90 0x13508a0; its constructor
 * is inlined in its creator FUN_00422e90), derived from Object016b9108 (the creator calls
 * that class's constructor 0xcb6310 first). 0x38 bytes (`mov edi,
 * 0x38` before operator new in the creator). Its fields are traced only
 * where the creator sets them and the destructor releases them. */
class Object016cacf0 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the 16 bytes from +0x24 cleared in one store (`vmovdqu [r15+0x24], xmm0`) */
    Object016cacf0(const Name &name) : Object016b9108(name), unknown30(0) {}

    /* the destructor is written in the class: the complete one, FUN_01350890,
     * is a jump to the base-object one, FUN_013508a0 (the three names released, the last
     * first, then the root's destructor in line), and the deleting one, FUN_013509c0,
     * calls it. The class has no key function, so the creator's unit emits
     * the vtable with them. */
    virtual ~Object016cacf0() {}

  private:
    Name name24;   /* +0x24: empty from the constructor */
    Name name28;   /* +0x28: empty from the constructor */
    Name name2c;   /* +0x2c: empty from the constructor */
    int unknown30; /* +0x30: 0 from the constructor */
};

#endif
