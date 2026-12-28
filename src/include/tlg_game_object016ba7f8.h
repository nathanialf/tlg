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
#include "tlg_game_object00f0e560.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016ba7c0.h"
#include "tlg_game_soundlistenerext.h"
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
    /* +0x24: registered; FUN_00eb6be0 tests its bit 4 (`test byte [rax+0x24],
     * 0x10` at 0xeb9df8) and reads it whole (`mov ecx, [rcx+0x24]` at 0xeb9fc7) */
    int flags;
    Name name;   /* +0x28 */
    float value; /* +0x2c */
};

class Object016ba7f8;
class Object016b85e0; /* tlg_game_object016b85e0.h */

/* derived name: what the emitter holds given up (leaf_00d5c810.cpp): called first by the
 * destructor below and by FUN_00d636f0 (leaf_00d636f0.cpp) */
void FUN_00d5c810(Object016ba7f8 *self);

/* derived names: what slot 14 is given. FUN_00b4b9b0 (Object016b64f8's
 * slot 14) reads the two speeds; FUN_00eb6be0 keeps the object on its frame
 * and hands its address over (`lea rsi, [rsp+0x220]` at 0xebb639, the call
 * at 0xebb644). The three vectors are FUN_00eb6be0's sites: +0x00 written as
 * three floats and 1.0 (0xeb8707 to 0xeb872a), +0x10 and +0x30 stored whole
 * (0xeb7a5a, 0xeb873d) */
struct Motion00b4b9b0 {    /* derived name; field names derived */
    Float4A position;      /* +0x00 */
    Float4A linear;        /* +0x10 */
    float velocity;        /* +0x20 */
    Float4A angular;       /* +0x30 */
    float angularVelocity; /* +0x40 */

    /* the members are cleared at construction (the base's clearing at
     * 0xeb7677 to 0xeb769c in FUN_00eb6be0) */
    Motion00b4b9b0()
        : position(0.0f, 0.0f, 0.0f, 0.0f), linear(0.0f, 0.0f, 0.0f, 0.0f), velocity(0.0f),
          angular(0.0f, 0.0f, 0.0f, 0.0f), angularVelocity(0.0f)
    {
    }
};

static_assert(offsetof(Motion00b4b9b0, velocity) == 0x20 &&
                  offsetof(Motion00b4b9b0, angular) == 0x30 &&
                  offsetof(Motion00b4b9b0, angularVelocity) == 0x40,
              "Motion00b4b9b0");

/* derived names: the class whose vtable is at 0x16ba7f8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d5bd60
 * and its destructor FUN_00d5c340). Its type registers as "SoundEmitterExt"
 * (FUN_00d57330 at 0xd5bba9: 0x180 bytes, parent EntityExt; the registered
 * fields are named below, the names already used elsewhere kept with the
 * registered name beside them): Object01343880 (EntityExt) and the link
 * Base016d2068 at +0x38, as Object016ba888 (the constructor clears +0x28,
 * +0x30 and +0x38 before the vptr store, 0xd5bd96 to 0xd5bdaa; the sound
 * manager's pass walks the emitters by that link, `mov rbx, [rbx+0x38]` at
 * 0xebd4a7 in FUN_00ebbba0) */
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
    /* slot 12 answers a float: FUN_00eb6be0 reads xmm0 behind the call at
     * 0xeb8e33 (`vmovss [rsp+0x1b0], xmm0` at 0xeb8e3a). The slot is named
     * here by its implementation, and main's row of that name
     * (leaf_013b9b70.cpp) returns a float; the vtable's word was not read
     * in round 2546E */
    virtual float FUN_013b9b70(); /* derived name; slot 12 */
    /* slot 13 answers a float: the function the slot holds is `vmovss xmm0,
     * [rdi+0x128]; ret` (0x790c0, the float at +0x128, cutoffRadius), and
     * FUN_00eb6be0 reads xmm0 behind the call at 0xeb781a (`vxorps xmm1, xmm1,
     * xmm1; vucomiss xmm0, xmm1; jb` at 0xeb781d) and behind the one at
     * 0xeb8f55 (the `jb` at 0xeb8f87) */
    virtual float FUN_000790c0(); /* derived name; slot 13 */
    /* slot 14 is given the motion: rsi at 0xebb639; the row FUN_00b4b9b0 reads it */
    virtual void
    slot14(const Motion00b4b9b0 *motion); /* derived name; FUN_00b4b9b0 in Object016b64f8 */
    virtual void slot15();                /* derived name; the emitter has ended (0xeb680a) */

    /* the angle of a place seen from the listener's frame, in radians, and
     * where the width is asked for, the way's length over the radius for a
     * place inside it (soundlistenerframe.cpp) */
    float angleIn(const SoundListenerFrame *frame, Float4A place, float *width); /* derived name */

    /* The members FUN_00eb6be0 (the sound manager's, called once, 0xebd4a2)
     * reaches at +0x48, +0x50, +0x58, +0x60, +0x64, +0x6c, +0x70, +0x78,
     * +0xd4, +0xd8, +0xec, +0x140, +0x174 and +0x17c are public from that ONE
     * outside function, each with its site beside it: a member of another
     * class that the function reads in line was reachable at that site. A
     * second outside function is not found for them (round 2534E's scans of
     * the base: the callers of 0xeb6660, 0xeb6be0 and 0xd5c810 hold no other
     * in-line site; round 2540E's scan of 0xeb3c00 to 0xeb6be0 for +0x140:
     * none; +0xd8 and +0x174 were not scanned for in round 2542E). */

    /* +0x48: the manager's list entry for the emitter's sound, made and
     * replaced by FUN_00eb6be0 (0xeb6cd9 to 0xeb6d95; nine sites there). */
    Object016beae0 *unknown48;

    /* +0x50: registered under its class's name, as +0x70 is; FUN_00eb6be0
     * reads the word at the listener's +0x48 through it with no adjustment
     * (0xeb6da7, 0xeb6ddb) */
    Ref00503fb0<class SoundListenerExt> SoundListenerExt;

    /* +0x58: a function FUN_00eb6be0 calls with the emitter and 1 when it is
     * set and the entry's +0x2c is 2 (`mov rax, [r12+0x58]; test rax, rax;
     * je; mov esi, 1; mov rdi, r12; call rax` at 0xeb7333 to 0xeb7345 and
     * again at 0xeb7754 to 0xeb7766; no answer is read there) */
    void (*unknown58)(Object016ba7f8 *emitter, int value);
    /* +0x60: registered; FUN_00eb6be0 reads its index and its text
     * (0xeb70a6, 0xeb70d5) */
    Name xfade;
    /* +0x64: registered; FUN_00eb6be0 reads it (0xeb70c0, 0xeb74bb) */
    int xfadeIdx;

    /* +0x68: 1 from SoundSourceLiner's slot 9 before it gives the emitter up
     * (`mov dword [rax+0x68], 1` at 0xb515b8) */
    int unknown68;

    /* +0x6c: zero from the constructor; FUN_00eb6be0 compares it with 3
     * unsigned (`cmp dword [r12+0x6c], 3` at 0xeb6c19, `jb` at 0xeb6c1f) */
    u32 unknown6c;
    /* +0x70: registered "Sound"; FUN_00eb6be0 reads it (0xeb6cc0) */
    Ref00503fb0<Object016ba7c0> Sound;

    /* +0x78: registered; FUN_00eb6be0 reads its index and its text
     * (0xeb7039, 0xeb705e) */
    Name soundFx;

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

    /* +0xb8 to +0xc8: emptied by FUN_00d5c810, a function of its own (0xd5c973, 0xd5ca04, 0xd5ca94) */
    Ref00503fb0<Counted00d5d040> heldB8; /* +0xb8: registered "SoundParam" */
    Ref00503fb0<Counted00d5d040> heldC0; /* +0xc0: registered "SoundParam" */
    Ref00503fb0<Counted00d5d040> heldC8; /* +0xc8: registered "SoundParam" */

    /* +0xd0: registered "request"; set with the state at +0x19c by
     * FUN_00b4b9b0; FUN_00eb6be0 reads and clears it (0xeb76a7, 0xeb76af) */
    int unknownD0;

    /* +0xd4: registered; FUN_00eb6be0 reads it (`mov eax, [r12+0xd4]; test
     * al, 4` at 0xeb7794) */
    int flags;

    /* +0xd8: registered; FUN_00eb6be0 reads it (`vmovss xmm0, [r12+0xd8]` at
     * 0xeb8542, times the float at +0x84 of the listener's frame) */
    float gain;

    /* +0xdc: registered; FUN_00eb6be0 reads it (`vmovss xmm0, [r12+0xdc]` at 0xeb8bf6) */
    float pitch;

    /* +0xe0 and +0xe4: registered; FUN_00eb6be0 multiplies them (`vmovss xmm0,
     * [r12+0xe4]` at 0xeb8e0f, `vmulss xmm0, xmm0, [r12+0xe0]` at 0xeb8e20) */
    float maxDistance;
    float distanceMultiplier;

    /* +0xe8: registered; FUN_00eb6be0 reads it (`vmovss xmm0, [r12+0xe8]` at
     * 0xebb7aa) */
    float fadeTime;

  public:
    /* +0xec: registered; FUN_00eb6be0 reads it (0xeb6e5e) */
    int loop;

  public:
    /* +0xf0: FUN_00eb6be0 tests it and makes it 1 once the "impulse" value
     * has been made from the emitter's speed (`cmp dword [r12+0xf0], 0` at
     * 0xeb9dcf, `mov dword [r12+0xf0], 1` at 0xeb9e35) */
    int unknownf0;

  private:
    int staticPoint; /* +0xf4: registered */

  public:
    /* +0xf8: registered; FUN_00eb6be0 reads it (`vmovss xmm0, [r12+0xf8]`
     * at 0xebad47) */
    float scale;

  public:
    /* +0xfc to +0x130: FUN_00eb6be0, the manager's, reads and writes them in
     * line (`vmovss [r12+0xfc], xmm1` at 0xeb879f, `vmovss [r12+0x100], xmm2`
     * at 0xeb87fd, `vsubss xmm2, xmm2, [r12+0x110]` at 0xeb883f, `vmovss
     * [r12+0x120], xmm2` at 0xeb88ae, `mov edx, [r12+0x12c]` at 0xeb83ba, `mov
     * rsi, [r12+0x130]` at 0xeb83ca) */
    float speed;     /* +0xfc: registered */
    float ang_speed; /* +0x100: registered */
    u8 unknown104[0xc];
    /* +0x110: VECTOR_W from the constructor; written whole by an aligned move in FUN_00eb6be0
     * (0xeb88c9) */
    Float4A unknown110;
    float move_factor;         /* +0x120: registered */
    float additional_distance; /* +0x124: registered */

  private:
    float cutoffRadius; /* +0x128: registered; slot 13 answers it */

  public:
    int unknown12c;     /* +0x12c */
    Float4 *unknown130; /* +0x130: the block of points FUN_00f0df90 takes */
    u8 unknown138[0x8];

  public:
    /* +0x140: registered; FUN_00eb6be0 adds its three floats to the
     * listener's (`vaddss xmm0, xmm0, [r12+0x140]` at 0xeb77d8, +0x144 at
     * 0xeb77eb, +0x148 at 0xeb7807) */
    Float4 direction;

  public:
    /* +0x150 and +0x160: FUN_00eb6be0 stores 1 and a point's four floats
     * (`mov dword [r12+0x150], 1` at 0xeb8b59, `mov [r12+0x160], edx` to `mov
     * [r12+0x16c], eax` at 0xeb8b65 to 0xeb8b7d) */
    int unknown150; /* +0x150 */

  private:
    u8 unknown154[0xc];

  public:
    Float4 unknown160; /* +0x160 */

  public:
    Name parent_orgName; /* +0x170: registered */

    /* +0x174: registered; FUN_00eb6be0 tests it (`cmp dword [r12+0x174], 0`
     * at 0xeb8a4c) and gives the instance the volume 0 while it is set
     * (0xeb8a57 to 0xeb8a5e, the call at 0xeb99eb) */
    int mute;

  public:
    /* +0x178: registered; FUN_00eb6be0 reads it (`vmovss xmm0, [r12+0x178]`
     * at 0xeb8d65) */
    float darkness_distance;

  public:
    /* +0x17c: registered; FUN_00eb6be0 sets it once from the instance's
     * category flags while it is 0 (`cmp dword [r12+0x17c], 0` at 0xeb7620,
     * the stores at 0xeb764f, 0xeb765d and 0xeb766b) */
    int category_id;
};

static_assert(offsetof(Object016ba7f8, node) == 0x28 &&
                  offsetof(Object016ba7f8, target88) == 0x88 &&
                  offsetof(Object016ba7f8, level98) == 0x98 &&
                  offsetof(Object016ba7f8, arrayA0) == 0xa0 && sizeof(Object016ba7f8) == 0x180,
              "Object016ba7f8");

#endif
