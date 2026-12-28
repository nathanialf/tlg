/* src/include/tlg_game_charactersensorext.h: the component class whose type
 * registers as "CharacterSensorExt" (game region; docs/TARGETS.md). The
 * class name and the names without an offset are the registration's
 * strings; every other name here is derived. */
#ifndef TLG_GAME_CHARACTERSENSOREXT_H
#define TLG_GAME_CHARACTERSENSOREXT_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object0136a700.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016c7810.h"
#include "tlg_game_record006df470.h"
#include "tlg_math.h"

/* derived names: the state the class below holds twice, 0x2920 bytes, not
 * polymorphic: its complete destructor is 0x1362e30 (its row named for it,
 * D15; called only from the class's destructor, `lea rdi, [r13+0x2be0];
 * call 0x1362e30` first and `lea rdi, [r13+0x50]` last). Not written; of its
 * fields only the part FUN_0136a700 resets and the three records
 * FUN_006dbc80 writes are typed. */
class Member01362e30 /* derived name */
{
  public:
    /* the way the left stick points in the world, a function of the state's own file: FUN_007525d0 reads it off the
     * state's address (0x75271f), FUN_005a4e70 too (0x5a4fd4) */
    const Float4A &stickDirection() const; /* derived name */

    ~Member01362e30();

    /* whether the name is one of the names, at an index the other array
     * reaches (0xaba7f2; the same test at 0xaba3d6 and 0xabab1e) */
    bool holds(const Name &name) const /* derived name */
    {
        const int index = move.names550.indexOf(name);
        return index >= 0 && move.held538.size() > unsigned(index);
    }

  private:
    u8 unknown0[0xe0];

  public:
    /* +0xe0: "AnalogStickLeft_InputDirectionWS", registered for the second state (+0x2cc0 of the class
     * below); FUN_007525d0 reads the first's, +0x130 of it (0x75271f) */
    Float4A AnalogStickLeft_InputDirectionWS;

  private:
    u8 unknownf0[0x74];

  public:
    /* +0x164: "AnalogStickLeft_NormMagnitude", registered for the second state (+0x2d44 of the class
     * below); FUN_00719c40 reads the first's, +0x1b4 of it (0x71dbe9) */
    float AnalogStickLeft_NormMagnitude;

  private:
    u8 unknown168[0x48];

  public:
    /* +0x1b0: "AnalogStickLeft_degree2YawAngularRS", registered for the second state (+0x2d90 of the
     * class below); FUN_00719c40 reads the first's, +0x200 of it (0x71cf05) */
    float AnalogStickLeft_degree2YawAngularRS;

  private:
    u8 unknown1b4[0x10];

  public:
    /* +0x1c4: "AnalogStickLeft_degree2RollAngularVS", registered for the second state (+0x2da4);
     * FUN_00719c40 reads the first's, +0x214 (0x71dd34) */
    float AnalogStickLeft_degree2RollAngularVS;

  private:
    u8 unknown1c8[0xf40 - 0x1c8];

  public:
    /* +0xf40: its arrays at +0x14c8 and +0x14e0 of the class below; FUN_013e5710 reads the first
     * state's tracking point's velocity and the ground's mark (+0xfb0, +0x1050 of the class) */
    Object0136a700 move;

  private:
    u8 unknown14b0[0xe00];

  public:
    /* the character proxy's records at +0x5a98, +0x5af0 and +0x5b68 as
     * FUN_006dbc80 copies them (at +0x2300, +0x2320 and +0x2370 of the class
     * below) */
    Record006df470 proxyRecord; /* +0x22b0 */
    u8 unknown22c8[0x8];
    Record006df5e0 proxyPlacement; /* +0x22d0 */
    Binding006df730 proxyBinding;  /* +0x2320 */

  private:
    u8 unknown2340[0x5e0];
};

static_assert(sizeof(Member01362e30) == 0x2920, "the second state ends the object");

/* derived names: an entry of the two tables of the class below: a Name at
 * +0x4 (released when the table is emptied), the next entry at +0x10; the
 * rest is not traced */
struct Entry016ac670 { /* derived name */
    u32 hash;          /* +0x0 */
    Name name4;        /* +0x4 */
    u8 unknown8[0x8];
    Entry016ac670 *next; /* +0x10 */
};

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016ac670 : public Object016a76f8 /* derived name */
{
};

/* the class of the type D_5814678 points to: FUN_0069d690 registers it
 * (0x6d2a43: the name "CharacterSensorExt", the parent "SensorExt", the
 * size 0x5500, which its creator FUN_0069d530 allocates). Its vtable is at
 * 0x16ac670 (config/vtables.derived.base.txt, stored by FUN_006d2bf0 and
 * FUN_006d5ba0). SensorExt is Object016c78d0 (its destructor ends with a
 * jump to that class's, FUN_007b1d50); the state at +0x50 is a second base:
 * the constructor stores this class's vptr (0x6d4388) after that state is
 * built and before the one at +0x2be0, a member. The other members are
 * typed from the destructor (FUN_006d5ba0, leaf_006d5ba0.cpp, the class's
 * key function): a pool closed and let go first, its reference at +0x2978,
 * and two tables of 32 buckets at +0x29a0 and +0x2ac0. FUN_006d5ee0, slot 1,
 * is the deleting destructor. */
class CharacterSensorExt : public Object016c78d0, public Member01362e30
{
  public:
    CharacterSensorExt(const Name &name); /* 0x6d2bf0, its row named after it (D15) */
    virtual ~CharacterSensorExt();

    virtual void slot9();            /* derived name; 0x6d5f00 */
    virtual void slot10(float rate); /* derived name; 0x6d62b0: not traced */
    virtual void slot11(float rate); /* derived name; 0x6d9db0: not traced */

  private:
    int characterSensorFlags;               /* +0x2970: "CharacterSensorFlags" */
    int debugPrimFlags;                     /* +0x2974: "DebugPrimFlags" */
    PoolRef01343090<Pool016ac670> pool2978; /* +0x2978 */
    u8 unknown2980[0x20];
    NameTable<Entry016ac670, 32> table29a0; /* +0x29a0 */
    NameTable<Entry016ac670, 32> table2ac0; /* +0x2ac0 */
    Member01362e30 member2be0;              /* +0x2be0 */
};

static_assert(sizeof(CharacterSensorExt) == 0x5500, "registered with 0x5500 bytes");

/* the three records above copied from the node's character proxy
 * (leaf_006dbc80.cpp); the script's "CharacterUpdateProxyAndSensors" calls it
 * under the sensor's lock (0x7d7441) */
void FUN_006dbc80(CharacterSensorExt *self); /* derived name */

#endif
