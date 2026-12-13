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
    Object016a9870(const Name &name)
        : Object016b9108(name), Stamina_FixVal(1.0f), Stamina_WaitTime(1.0f), unknown38(0.0f),
          Stamina_DispWaitTime(3.0f), unknown40(0.0f), Stamina_DispFadeSpd(3.0f), Stamina_SetCt(0),
          Stamina_Flags(0), Oxygen_CurVal(1.0f), Oxygen_AddVal(0.0f), Oxygen_FixVal(1.0f),
          Oxygen_WaitTime(0.0f), unknown60(0.0f), Oxygen_SetCt(0), Oxygen_Flags(0)
    {
        Stamina_CurVal = 1.0f;
        Stamina_AddVal = 0.0f;
        unknown34 = 0.0f;
        pool.make(0, 0);
        pool.get()->flags &= ~2u;
    }

    virtual ~Object016a9870();

  private:
    float Stamina_CurVal;       /* +0x24: registered */
    float Stamina_AddVal;       /* +0x28: registered */
    float Stamina_FixVal;       /* +0x2c: registered */
    float Stamina_WaitTime;     /* +0x30: registered */
    float unknown34;            /* +0x34: not traced */
    float unknown38;            /* +0x38: not traced */
    float Stamina_DispWaitTime; /* +0x3c: registered */
    float unknown40;            /* +0x40: not traced */
    float Stamina_DispFadeSpd;  /* +0x44: registered */
    u32 Stamina_SetCt;          /* +0x48: registered */
    u32 Stamina_Flags;          /* +0x4c: registered */
    float Oxygen_CurVal;        /* +0x50: registered */
    float Oxygen_AddVal;        /* +0x54: registered */
    float Oxygen_FixVal;        /* +0x58: registered */
    float Oxygen_WaitTime;      /* +0x5c: registered */
    float unknown60;            /* +0x60: not traced */
    u32 Oxygen_SetCt;           /* +0x64: registered */
    u32 Oxygen_Flags;           /* +0x68: registered */
    u8 unknown6c[0x4];
    PoolRef01343090<Pool016a9870> pool; /* +0x70 */
};

extern Type00503fb0 *D_57d4298;

#endif
