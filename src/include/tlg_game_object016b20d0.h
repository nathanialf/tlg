/* src/include/tlg_game_object016b20d0.h: the class whose vtable is at 0x016b20d0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B20D0_H
#define TLG_GAME_OBJECT016B20D0_H

#include "tlg_game_object016aed28.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b1f40.h"
#include "tlg_game_object016b1fd0.h"

/* derived names: the class whose vtable is at 0x16b20d0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a531f0
 * and its complete destructor FUN_00a53380), derived from Object016aed28.
 * Slots 8 to 10 (FUN_00a537e0, FUN_00a53ac0, FUN_00a535c0) are its own;
 * the destructor calls slot 9 through the vtable. Its fields are traced where the
 * destructor tears them down: a reference another thread may replace at
 * +0x588, a counted reference at +0x598 and a name at +0x5a0. */
class Object016b20d0 : public Object016aed28 /* derived name */
{
  public:
    /* inlined into the creator FUN_00a531f0 after the base's 0x83dcb0: the
     * flag, the references, the byte and the name empty (0xa5330e to
     * 0xa53337) */
    Object016b20d0(const Name &name) : Object016aed28(name), usageFlag(0), unknown590(0) {}

    virtual ~Object016b20d0();
    virtual void slot8();            /* derived name; FUN_00a537e0, not traced */
    virtual void slot9();            /* derived name; FUN_00a53ac0 */
    virtual void slot10(float time); /* derived name; FUN_00a535c0 */

  private:
    int usageFlag;                               /* +0x580: registered */
    AtomicRef0045c470<Object016b9108> shared588; /* +0x588: registered "usageParam" */
    bool unknown590;                             /* +0x590: a byte, zero from the constructor */
    PoolRef01343090<Object016a76f8> held598; /* +0x598: its debug geometry (0xa53af0 to 0xa53bf4) */
    Name name5a0;                            /* +0x5a0: registered "Usage" */
    u8 unknown5a4[0xc];
};

/* derived name: the type of Object016b20d0, registered "SoundVolume"
 * (0x5b0 bytes, parent Volume, FUN_00a31aa0 0xa33cd6) */
extern Type00503fb0 *D_5827d10;

#endif
