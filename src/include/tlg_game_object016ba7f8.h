/* src/include/tlg_game_object016ba7f8.h: the class whose vtable is at
 * 0x16ba7f8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BA7F8_H
#define TLG_GAME_OBJECT016BA7F8_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"

/* derived names: the objects the array at +0xa0 holds (counted, derived
 * from the root class; the type registers as "SoundParam", the emitter's
 * field records of kind 0x0c at +0xa0 to +0xc8): a named value
 * (Object016b64f8's slot 14 looks its thresholds up by name). The class
 * keeps the name of the append's row, FUN_00d5d040 (the array's push,
 * emitted by the constructor's unit, func_00d5ce40.cpp). The
 * array's destructor over them is leaf_00d5c340.cpp's alone and has one
 * caller, so the link inlines it in the destructor, as the base shows (no
 * call to 0x134f620) */
class Counted00d5d040 : public Object016b9108
{
  public:
    u8 unknown24[0x4];
    Name name;   /* +0x28 */
    float value; /* +0x2c */
};

class Object016ba7f8;
class Object016b85e0; /* tlg_game_object016b85e0.h */

/* derived name: called first by the destructor below and by
 * FUN_00d636f0 (leaf_00d636f0.cpp); not traced */
void FUN_00d5c810(Object016ba7f8 *self);

/* derived names: the class whose vtable is at 0x16ba7f8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d5bd60
 * and its destructor FUN_00d5c340). Its type registers as "SoundEmitterExt"
 * (FUN_00d57330 at 0xd5bba9: 0x180 bytes, parent EntityExt; the registered
 * fields are named below, the names already used elsewhere kept with the
 * registered name beside them): Object01343880 (EntityExt) and the link
 * Base016d2068 at +0x38, as Object016ba888 (the constructor clears +0x28,
 * +0x30 and +0x38 before the vptr store, 0xd5bd96 to 0xd5bdaa) */
class Object016ba7f8 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    Object016ba7f8(const Name &name);
    virtual ~Object016ba7f8();
    /* slots 9 to 15, the class's own (the vtable ends behind them), named by
     * their implementation here where it is no other slot's; 9, 10, 14 and 15
     * hold the shared empty function FUN_001af750. void and no parameters
     * where none is traced */
    virtual void slot9(float time); /* derived name; FUN_00b4b3d0 in Object016b64f8 */
    virtual void slot10();          /* derived name */
    virtual Name FUN_0057e840();    /* derived name; slot 11: a name (0xeb726b) */
    virtual void FUN_013b9b70();    /* derived name; slot 12 */
    virtual void FUN_000790c0();    /* derived name; slot 13 */
    virtual void slot14();          /* derived name; FUN_00b4b9b0 in Object016b64f8 */
    virtual void slot15();          /* derived name; the emitter has ended (0xeb680a) */

  private:
    void *unknown48;                              /* +0x48 */
    Ref00503fb0<Object016b9108> SoundListenerExt; /* +0x50: registered */
    void *unknown58;                              /* +0x58 */
    Name xfade;                                   /* +0x60: registered */
    int xfadeIdx;                                 /* +0x64: registered */

  public:
    /* +0x68: 1 from SoundSourceLiner's slot 9 before it gives the emitter up
     * (`mov dword [rax+0x68], 1` at 0xb515b8) */
    int unknown68;

  private:
    int unknown6c;                     /* +0x6c: zero from the constructor */
    Ref00503fb0<Object016b9108> Sound; /* +0x70: registered */
    Name soundFx;                      /* +0x78: registered */

  public:
    /* +0x7c: registered; the derived class's slot 7 (FUN_00b4b730) puts
     * the object in its array only when it is set, then clears it */
    int has_line;
    /* +0x80: registered "made_line"; cleared by the derived class's slot 8
     * once it has handed the object on (FUN_00b4b950) */
    int unknown80;

    bool unknown84; /* +0x84: true from the constructor */
    /* +0x88 to +0x98: two levels, each stepped toward its target by
     * FUN_00b4b3d0 (Object016b64f8's slot 9); registered "shield_rate",
     * "shield_rate_value", "shield_level" and "shield_level_value" */
    float target88; /* +0x88 */
    float level8c;  /* +0x8c */
    bool unknown90; /* +0x90: true from the constructor */
    float target94; /* +0x94 */
    float level98;  /* +0x98 */

    /* +0xa0: named values (FUN_00b4b9b0), registered "SoundParam"; the
     * array with its lock (tlg_game_array01343a80.h): the constructor stores
     * the lock's word at +0xb4 alone, `mov dword [rbx+0xb4], 0` at 0xd5be1c,
     * before the one 32-byte clear of +0xb8 to +0xd7 */
    Array01343a80<Ref00503fb0<Counted00d5d040>> arrayA0;

  private:
    Ref00503fb0<Counted00d5d040> heldB8; /* +0xb8: registered "SoundParam" */
    Ref00503fb0<Counted00d5d040> heldC0; /* +0xc0: registered "SoundParam" */
    Ref00503fb0<Counted00d5d040> heldC8; /* +0xc8: registered "SoundParam" */

  public:
    /* +0xd0: registered "request"; set with the state at +0x19c by
     * FUN_00b4b9b0 */
    int unknownD0;

  private:
    int flags;                /* +0xd4: registered */
    float gain;               /* +0xd8: registered */
    float pitch;              /* +0xdc: registered */
    float maxDistance;        /* +0xe0: registered */
    float distanceMultiplier; /* +0xe4: registered */
    float fadeTime;           /* +0xe8: registered */
    int loop;                 /* +0xec: registered */
    int unknownf0;            /* +0xf0 */
    int staticPoint;          /* +0xf4: registered */
    float scale;              /* +0xf8: registered */
    float speed;              /* +0xfc: registered */
    float ang_speed;          /* +0x100: registered */
    u8 unknown104[0xc];
    Float4 unknown110;         /* +0x110: VECTOR_W from the constructor */
    float move_factor;         /* +0x120: registered */
    float additional_distance; /* +0x124: registered */
    float cutoffRadius;        /* +0x128: registered */
    int unknown12c;            /* +0x12c */
    void *unknown130;          /* +0x130 */
    u8 unknown138[0x8];
    Float4 direction; /* +0x140: registered */
    int unknown150;   /* +0x150 */
    u8 unknown154[0x1c];

  public:
    Name parent_orgName; /* +0x170: registered */

  private:
    int mute;                /* +0x174: registered */
    float darkness_distance; /* +0x178: registered */
    int category_id;         /* +0x17c: registered */
};

static_assert(offsetof(Object016ba7f8, node) == 0x28 &&
                  offsetof(Object016ba7f8, target88) == 0x88 &&
                  offsetof(Object016ba7f8, level98) == 0x98 &&
                  offsetof(Object016ba7f8, arrayA0) == 0xa0 && sizeof(Object016ba7f8) == 0x180,
              "Object016ba7f8");

#endif
