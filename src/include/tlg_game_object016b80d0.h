/* src/include/tlg_game_object016b80d0.h: the class whose vtable is at 0x16b80d0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B80D0_H
#define TLG_GAME_OBJECT016B80D0_H

#include "tlg_game_base016b4560.h"

/* derived names: the class whose vtable is at 0x16b80d0
 * (config/vtables.derived.base.txt, stored by FUN_00c1b0e0), registered
 * "BhvNull" (0x28 bytes, parent BhvNode): a behaviour node with no fields of
 * its own, its kind cleared before the vptr store (0xc1b1fb); slots 2 to 4
 * are the base's, slots 5 to 6 its own (declared; not written). */
class Object016b80d0 : public Base016b4560 /* derived name */
{
  public:
    Object016b80d0(const Name &name) : Base016b4560(name) {}

    virtual ~Object016b80d0() {}

    virtual void slot5(Context016b4560 *context); /* derived name; FUN_00c1b400, not traced */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */
};

/* derived name: the type registered "BhvNull", left for the root's
 * constructor by the creator FUN_00c1b0e0 */
extern Type00503fb0 *D_5938148;

#endif
