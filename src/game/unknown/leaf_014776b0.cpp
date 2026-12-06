/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016c1fd8.h"

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016c1f60 : public Object016a76f8 /* derived name */
{
};

/* derived name: what slot 7 is handed in rsi; not traced */
struct Context01206720;

/* derived names: the class whose vtable is at 0x16c1f60
 * (config/vtables.derived.base.txt; stored by its constructor FUN_011f8030
 * and its destructor FUN_014776c0), the twin of Object016bf1b8
 * (leaf_013d1750.cpp): the same members at the same offsets, slot 2 the same
 * body (0x13d1b10), its own member at +0x1b0 (Object016c1fd8). The destructor
 * is written in the class: the complete one, FUN_014776b0, is a jump to the
 * base-object one, FUN_014776c0, and the deleting one, FUN_01477a50, calls it
 * (D45). Slot 7, FUN_01206720, is the first virtual function not defined in
 * the class, its key function, so this file emits the vtable and the
 * destructors with it. The destructor gives up the pool its reference at
 * +0x220 holds (PoolRef01343090::shutdown()), then the members go last first:
 * the reference, the name at +0x21c, the member at +0x1b0 (a call), and the
 * blocks of the six arrays from +0xe8 down to +0x18. The arrays' elements are
 * not traced (nothing to destroy); the rest is not traced. */
class Object016c1f60 /* derived name */
{
  public:
    virtual ~Object016c1f60()
    {
        pool.shutdown();
    }

    /* slot 2, the body FUN_013d1b10 (shared with the vtable at 0x16bf1b8):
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

    virtual void slot7(float value, Context01206720 *context); /* derived name; FUN_01206720 */
    virtual int slot8();             /* derived name; FUN_01208520, not traced */
    virtual float slot9();           /* derived name; FUN_0007fac0, not traced */
    virtual float slot10();          /* derived name; FUN_0007fac0, not traced */
    virtual int slot11();            /* derived name; FUN_000042d0, not traced */
    virtual float slot12(int index); /* derived name; FUN_01477a70 (leaf_01477a70.cpp) */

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
    Object016c1fd8 member1b0; /* +0x1b0 */
    u8 unknown1d0[0x40];
    int unknown210;                     /* +0x210 */
    int unknown214;                     /* +0x214 */
    int unknown218;                     /* +0x218 */
    Name name21c;                       /* +0x21c */
    PoolRef01343090<Pool016c1f60> pool; /* +0x220 */
};

/* FUN_01206720, slot 7 (4100 bytes): the word at +0x210 cleared when the
 * value is at least 1e-5 (the constant at 0x14e1418), as Object016bf1b8's slot 7
 * does, then work over the context's objects */
// NONMATCHING: only the class's key function is defined here; the body (4100 bytes) is not written
void Object016c1f60::slot7(float value, Context01206720 *context)
{
    if (value >= 1e-5f)
        unknown210 = 0;
}
