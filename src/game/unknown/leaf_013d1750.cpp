/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016bf230.h"

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016bf1b8 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16bf1b8
 * (config/vtables.derived.base.txt; stored by its constructor FUN_00f2c5d0
 * and its destructor FUN_013d1760). The destructor is written in the class:
 * the complete one, FUN_013d1750, is a jump to the base-object one,
 * FUN_013d1760, and the deleting one, FUN_013d1af0, calls it (D45). Slot 7,
 * FUN_00f3c240, is the first virtual function not defined in the class, its
 * key function, so this file emits the vtable and the destructors with it.
 * The destructor gives up the pool its reference at +0x220 holds
 * (PoolRef01343090::shutdown()), then the members go last first: the
 * reference, the name at +0x21c, the member at +0x1b0 (a call), and the
 * blocks of the six arrays from +0xe8 down to +0x18. The arrays' elements are
 * not traced (nothing to destroy); the rest is not traced. */
class Object016bf1b8 /* derived name */
{
  public:
    virtual ~Object016bf1b8()
    {
        pool.shutdown();
    }

    /* slot 2, the body FUN_013d1b10 (shared with the vtable at 0x16c1f60):
     * the three words from +0x210 cleared, the first two in one store */
    virtual void reset() /* derived name */
    {
        unknown210 = 0;
        unknown214 = 0;
        unknown218 = 0;
    }

    virtual void slot3() {} /* derived name */

    virtual void slot4() {} /* derived name */

    virtual void slot5() {} /* derived name */

    virtual void slot6() {} /* derived name */

    virtual int slot7(float value);  /* derived name */
    virtual int slot8();             /* derived name; FUN_00f3dc10, not traced */
    virtual float slot9();           /* derived name; FUN_0007fac0, not traced */
    virtual float slot10();          /* derived name; FUN_0007fac0, not traced */
    virtual int slot11();            /* derived name; FUN_000042d0, not traced */
    virtual float slot12(int index); /* derived name; FUN_013d1b30, not traced */

  private:
    u8 unknown8[0x10];
    Array05943280<u8> array18; /* +0x18 */
    Array05943280<u8> array30; /* +0x30 */
    Array05943280<u8> array48; /* +0x48 */
    u8 unknown60[0x58];
    Array05943280<u8> arrayb8; /* +0xb8 */
    Array05943280<u8> arrayd0; /* +0xd0 */
    Array05943280<u8> arraye8; /* +0xe8 */
    u8 unknown100[0xb0];
    Object016bf230 member1b0; /* +0x1b0 */
    u8 unknown1d0[0x40];
    int unknown210;                     /* +0x210 */
    int unknown214;                     /* +0x214 */
    int unknown218;                     /* +0x218 */
    Name name21c;                       /* +0x21c */
    PoolRef01343090<Pool016bf1b8> pool; /* +0x220 */
};

/* FUN_00f3c240, slot 7: the word at +0x210 cleared when the value is at
 * least 1e-5 (the constant at 0x14da7c0); returns 0 */
int Object016bf1b8::slot7(float value)
{
    if (value >= 1e-5f) {
        unknown210 = 0;
    }
    return 0;
}
