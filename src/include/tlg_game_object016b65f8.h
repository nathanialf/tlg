/* src/include/tlg_game_object016b65f8.h: the class whose vtable is at
 * 0x16b65f8 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B65F8_H
#define TLG_GAME_OBJECT016B65F8_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aed28.h"

/* derived names: the class whose vtable is at 0x16b65f8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00b4c8b0),
 * registered "SoundShield" (regs.txt: 0x590 bytes, parent Volume, FUN_00a31aa0
 * 0xa4099f). Its complete destructor FUN_00b4ca20 is empty, so the base's
 * destructor 0x83df00 runs as a tail call; slot 1 (0xb4ca30) is the deleting
 * one. The destructor is the class's key function (leaf_00b4ca20.cpp), so
 * that unit emits the vtable. */
class Object016b65f8 : public Object016aed28 /* derived name */
{
  public:
    /* inlined into the creator after the base's 0x83dcb0: the flags and the
     * word after them zero (one quadword, 0xb4c9d8), the rate 0.8 and the
     * level 100 (one quadword of both, 0xb4c9e3) */
    Object016b65f8(const Name &name)
        : Object016aed28(name), seFlags(0), unknown584(0), shield_rate(0.8f), filter_level(100.0f)
    {
    }

    virtual ~Object016b65f8();

  private:
    int seFlags;        /* +0x580: registered */
    int unknown584;     /* +0x584 */
    float shield_rate;  /* +0x588: registered */
    float filter_level; /* +0x58c: registered */
};

/* derived name: the type of Object016b65f8 */
extern Type00503fb0 *D_5833d00;

#endif
