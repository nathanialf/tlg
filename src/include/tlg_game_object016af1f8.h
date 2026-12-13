/* src/include/tlg_game_object016af1f8.h: the class whose vtable is at 0x16af1f8 (game region;
 * docs/TARGETS.md). Registered "VibrationFx"; its field names are derived
 * but where noted. */
#ifndef TLG_GAME_OBJECT016AF1F8_H
#define TLG_GAME_OBJECT016AF1F8_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016cc130.h"

/* derived names: the class whose vtable is at 0x16af1f8
 * (config/vtables.derived.base.txt, stored by FUN_008726f0 and by its
 * base-object destructor FUN_013723f0), over Object016cc130. Registered
 * "VibrationFx" (0x68 bytes, parent EffectProcedure, regs FUN_0085eb50
 * 0x869313): a reference to a CurveDataFloat at +0x58 (registered) and a
 * second reference at +0x60, both passed to FUN_00c66b10 by slot 5 and
 * released by the destructor, the second first. The destructor's body,
 * FUN_013723f0 (D2), inlines Object016cc130's (0x1372502 on): the OPEN
 * question of tlg_game_object016cc130.h's destructors; it is not written
 * yet, and the complete and deleting destructors call it by its address
 * (leaf_013723e0.cpp). */
class Object016af1f8 : public Object016cc130 /* derived name */
{
  public:
    /* inlined in the creator FUN_008726f0: the base built from the name,
     * the vptr, the two references empty */
    Object016af1f8(const Name &name) : Object016cc130(name) {}

    virtual ~Object016af1f8();

    /* slot 5, FUN_008728d0 */
    virtual int slot5(Argument016cc130 *argument); /* derived name */

  private:
    Ref00503fb0<Object016b9108> curve58;   /* +0x58: registered CurveDataFloat */
    Ref00503fb0<Object016b9108> unknown60; /* +0x60: not registered */
};

#endif
