/* src/include/tlg_game_object016cc1b8.h: the class whose vtable is at 0x16cc1b8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CC1B8_H
#define TLG_GAME_OBJECT016CC1B8_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16cc1b8
 * (config/vtables.derived.base.txt, stored by its creator FUN_0086e7f0, where
 * its constructor is inlined, and by its destructor FUN_01372040), derived
 * from Object016b9108. 0x30 bytes (`mov edi, 0x30` before operator new in
 * the creator). Three names, empty from the constructor and released by
 * the destructor. */
class Object016cc1b8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, then
     * zero at +0x24, +0x28 and +0x2c */
    Object016cc1b8(const Name &name) : Object016b9108(name) {}

    /* the destructor is written in the class: the complete one, FUN_01372030,
     * is a jump to the base-object one, FUN_01372040 (the three names released, the last
     * first, then the root's destructor in line), and the deleting one, FUN_01372160,
     * calls it. The class has no key function, so the creator's unit emits
     * the vtable with them. */
    virtual ~Object016cc1b8() {}

  private:
    Name name24; /* +0x24: empty from the constructor */
    Name name28; /* +0x28: empty from the constructor */
    Name name2c; /* +0x2c: empty from the constructor */
};

#endif
