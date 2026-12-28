/* src/include/tlg_game_object016a9870.h: the class whose vtable is at
 * 0x16a9870 (game region; docs/TARGETS.md), registered
 * "PlayerAi2ParamManager" (type record 0x57d4298, 0x78 bytes: FUN_002370b0
 * at 0x274381). derived names throughout. */
#ifndef TLG_GAME_OBJECT016A9870_H
#define TLG_GAME_OBJECT016A9870_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016a9870 : public Object016a76f8 /* derived name */
{
};

/* derived names: the two groups the registration's names tell apart
 * ("Stamina_CurVal" to "Stamina_Flags", then "Oxygen_CurVal" to
 * "Oxygen_Flags"), each a run of fields in the same order; leaf_00423720.cpp's
 * registration has both 0x2c bytes apart too (+0x1d8 and +0x204). Oxygen's
 * constructor is why the class's stores are in the base's order: its last
 * four zeros are one 16-byte clear of its own (0x423154), before the null of
 * the pool that follows it (0x423159). */
struct Stamina016a9870 { /* derived name */

    /* the current and added values and +0x10 are left to the holder */
    Stamina016a9870()
        : FixVal(1.0f), WaitTime(1.0f), unknown14(0.0f), DispWaitTime(3.0f), unknown1c(0.0f),
          DispFadeSpd(3.0f), SetCt(0), Flags(0)
    {
    }

    /* every value given a start of its own, in the fields' order (the records
     * of the player's sensor, built in FUN_004233f0) */
    Stamina016a9870(float curVal, float addVal, float value10)
        : CurVal(curVal), AddVal(addVal), FixVal(1.0f), WaitTime(1.0f), unknown10(value10),
          unknown14(0.0f), DispWaitTime(3.0f), unknown1c(0.0f), DispFadeSpd(3.0f), SetCt(0),
          Flags(0)
    {
    }

    float CurVal;       /* +0x0: registered */
    float AddVal;       /* +0x4: registered */
    float FixVal;       /* +0x8: registered */
    float WaitTime;     /* +0xc: registered */
    float unknown10;    /* +0x10: not traced */
    float unknown14;    /* +0x14: not traced */
    float DispWaitTime; /* +0x18: registered */
    float unknown1c;    /* +0x1c: not traced */
    float DispFadeSpd;  /* +0x20: registered */
    u32 SetCt;          /* +0x24: registered */
    u32 Flags;          /* +0x28: registered */
};

struct Oxygen016a9870 { /* derived name */

    Oxygen016a9870()
        : CurVal(1.0f), AddVal(0.0f), FixVal(1.0f), WaitTime(0.0f), unknown10(0.0f), SetCt(0),
          Flags(0)
    {
    }

    float CurVal;    /* +0x0: registered */
    float AddVal;    /* +0x4: registered */
    float FixVal;    /* +0x8: registered */
    float WaitTime;  /* +0xc: registered */
    float unknown10; /* +0x10: not traced */
    u32 SetCt;       /* +0x14: registered */
    u32 Flags;       /* +0x18: registered */
};

/* derived names: the class whose vtable is at 0x16a9870
 * (config/vtables.derived.base.txt, stored by its constructor, inlined in
 * FUN_00422ff0, and its complete destructor FUN_004231c0), derived from
 * Object016b9108 (its destructor ends in that class's: the vptr 0x16b9118):
 * the registered stamina and oxygen values, and a counted reference to a
 * pool at +0x70, which the destructor gives up (PoolRef01343090::shutdown())
 * before the reference itself is released; where the pool is null the
 * reference is read again for its release (`je` to it): the test reads it as
 * the pool, the release as the root class (AtomicRef0045c470).
 * FUN_004233d0, slot 1, is the deleting destructor. The destructor is the
 * class's key function, so its file emits the vtable. */
class Object016a9870 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00422ff0: the vptr, the values, the
     * reference null, then the stamina's current value, its added value and
     * +0x34 (stored after the reference, 0x423161 to 0x42316f), a pool made
     * for no parent (`call 0x2054d0`) and bit 1 of its flags cleared */
    Object016a9870(const Name &name) : Object016b9108(name)
    {
        stamina.CurVal = 1.0f;
        stamina.AddVal = 0.0f;
        stamina.unknown10 = 0.0f;
        pool.make(0, 0);
        pool.get()->flags &= ~2u;
    }

    virtual ~Object016a9870();

    Stamina016a9870 stamina; /* +0x24: "Stamina_..." (derived name) */
    Oxygen016a9870 oxygen;   /* +0x50: "Oxygen_..." (derived name) */

  private:
    u8 unknown6c[0x4];
    PoolRef01343090<Pool016a9870> pool; /* +0x70 */
};

extern Type00503fb0 *D_57d4298;

#endif
