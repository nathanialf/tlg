/* src/include/tlg_game_object016b67f0.h: the class whose vtable is at
 * 0x16b67f0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B67F0_H
#define TLG_GAME_OBJECT016B67F0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b64f8.h"
#include "tlg_game_object016b6860.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_soundsource.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b67f0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b67f0
 * (config/vtables.derived.base.txt, stored by FUN_00b4d250 FUN_00b50cd0),
 * 0x340 bytes (`mov edi, 0x340` before operator new in its creator
 * FUN_00b4d250, which constructs it in line), derived from Object016b85e0
 * (the creator calls 0xc55320 first; the destructor ends in a call of
 * 0xc55550). Slots 2 to 7 are the base's, slots 8 to 11 the class's
 * (FUN_00b51380, FUN_00b51590, FUN_00b52db0, FUN_00b52b10; parameters not
 * traced). The link Base016d2068 at +0x238 (slot 8 puts the object in its
 * list through it: `lea rax, [rbx+0x238]` at 0xb514f7, `add rax, -0x238` at
 * 0xb51517; the creator's one 16-byte store of zero is its two fields). Members from the creator's stores and the destructor's releases.
 * The complete destructor FUN_00b50cd0 (leaf_00b50cd0.cpp, the class's key
 * function, so that file emits the vtable) empties the array at +0x2d0 by
 * assigning an empty one, then the members' destructors run last first and
 * the base's; FUN_00b51360, slot 1, is the deleting one. Its type registers
 * as "SoundSourceLiner" (0x5833e58, FUN_00b4d530 0xb50b1e: 0x340 bytes,
 * parent Entity); the fields named without a comment to the contrary are the
 * registration's. The arrays of elements and of volumes are torn down in
 * line, each an instantiation of its own, where the two at +0x2b0 and +0x2d0
 * go through the shared 0x134f620 (tlg_game_object0134f620.h), as
 * Ai2VolumeEntity's do. */
class Object016b67f0 : public Object016b85e0, public Base016d2068 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b4d250 (leaf_00b4d250.cpp): the base's
     * constructor 0xc55320 a call, then the second base's zero at +0x238,
     * the vptr, then the members in their order, from the bool at +0x248
     * to the int at +0x330 (0xb4d35d to 0xb4d4f4) */
    Object016b67f0(const Name &name)
        : Object016b85e0(name), unknown248(false), type(0), speedtype(0), debugFlag(0),
          lin_request(0), unknown270(1.0f), unknown274(0.01f), unknown278(1.0f), num_entities(0),
          last_waterdepth(0.0f), num_enter(0), unknown2f8(), unknown30c{0.01f, 0.0f, 1.0f, 0.0f},
          unknown31c(0), unknown320(180.0f), unknown324(0), unknown328(0), unknown32c(false),
          unknown330(0)
    {
    }

    virtual ~Object016b67f0();
    /* slot 8, FUN_00b51380: the object put in its list of the holder at
     * +0x78 of the one at 0x57c9390 (leaf_00b51380.cpp), unless linked */
    virtual void slot8();  /* derived name */
    virtual void slot9();  /* derived name; FUN_00b51590, leaf_00b51380.cpp */
    virtual void slot10(); /* derived name; FUN_00b52db0 */
    virtual void slot11(); /* derived name; FUN_00b52b10 */
    void FUN_00b527b0();   /* derived name; leaf_00b527b0.cpp */

  private:
    /* +0x248: false from the creator, set by slot 8 once the object is in
     * the list (or found linked under the lock) */
    bool unknown248;
    u8 unknown249[0x7];
    PoolRef01343090<Pool016b67f0> pool250; /* +0x250 */
    int type;                              /* +0x258 */
    int speedtype;                         /* +0x25c */
    int debugFlag;                         /* +0x260 */
    int lin_request;                       /* +0x264 */
    Name name268;                          /* +0x268 */
    Name name26c;                          /* +0x26c */
    float unknown270;                      /* +0x270: 1.0 from the creator */
    float unknown274;                      /* +0x274: 0.01 from the creator */
    float unknown278;                      /* +0x278: 1.0 from the creator */
    u8 unknown27c[0x4];
    Array01343a80<Ref00503fb0<SoundSourceElement>> elements;  /* +0x280: "SoundSourceElement" */
    Array01343a80<Ref00503fb0<Object016b6860>> volumes;       /* +0x298: "SoundSourceVolume" */
    Array01343a80<Ref00503fb0<Object016b9108>> references2b0; /* +0x2b0 */
    int num_entities;                                         /* +0x2c8 */
    float last_waterdepth;                                    /* +0x2cc */
    /* +0x2d0: emptied by the destructor's body (an empty array assigned),
     * then destroyed (0x134f620) */
    Array01343a80<Ref00503fb0<Object016b9108>> references2d0;
    Ref00503fb0<Object016b64f8> SndxEmitterExt; /* +0x2e8 */
    int num_enter;                              /* +0x2f0 */
    Name name2f4;                               /* +0x2f4 */
    u8 unknown2f8[0x8];
    Name name300; /* +0x300 */
    Name name304; /* +0x304 */
    Name name308; /* +0x308 */
    /* +0x30c: four floats from one 16-byte constant (unaligned store) */
    float unknown30c[4]; /* (0.01, 0, 1, 0) from the creator */
    int unknown31c;      /* +0x31c: zero from the creator */
    float unknown320;    /* +0x320: 180.0 from the creator */
    int unknown324;      /* +0x324: registered "reset"; zero from the creator and FUN_00b527b0 */
    int unknown328;      /* +0x328: zero from the creator */
    bool unknown32c;     /* +0x32c: false from the creator */
    int unknown330;      /* +0x330: zero from the creator */
    u8 unknown334[0xc];  /* the rest of the 0x340 bytes; not traced */
};

#endif
