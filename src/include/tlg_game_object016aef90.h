/* src/include/tlg_game_object016aef90.h: the class whose vtable is at 0x16aef90 and
 * whose complete destructor is 0x847290, the registered WaterSampler
 * (FUN_001bd010 0x1cc409: size 0x120, parent GameObjectExt) (game region;
 * docs/TARGETS.md). The field names the registration gives are facts; every
 * other name here is derived. */
#ifndef TLG_GAME_OBJECT016AEF90_H
#define TLG_GAME_OBJECT016AEF90_H

#include "tlg_game_object016ae7e0.h"
#include "tlg_game_node.h"
#include "tlg_simd.h"

/* derived name: the class of the member at +0xe8 of Object016aef90, eight
 * bytes; its default constructor is defined in another unit
 * (member00846c90.cpp) with an empty body. The constructor 0x846c90 shows
 * the call: in the unit's own optimisation it stands between the stores
 * of +0xc8 and +0x100 and ends MemCpyOpt's run of zero stores there (an
 * instruction that may touch memory, MemCpyOptimizer.cpp 3.7.1 lines
 * 388-395), so +0xc0/+0xc8 become one 16-byte fill in place (`vmovups` at
 * 0x846d5b, before +0x118 at 0x846d63) and +0x100 to +0x113 another after
 * +0x11c (0x846d6e); the link inlines the empty body, which leaves no
 * bytes. */
struct Member00846c90 { /* derived name */
    Member00846c90();

    u8 unknown0[0x8];
};

/* derived names: the class whose vtable is at 0x16aef90
 * (config/vtables.derived.base.txt, stored by FUN_00846c90 FUN_00847290), derived from
 * Object016ae7e0 (tlg_game_object016ae7e0.h, 0x9c bytes of data). Its
 * fields are laid out by the registration (flags +0x9c, tag +0xa0, depth,
 * depthFlat, radius, forceMul, forceDelay, sinkTime, lastNormal +0xd0,
 * sleepCount +0xe0, insideWater +0xe4, interactionTag +0x11c) and by its
 * constructor 0x846c90 and destructor 0x847290 (the counted reference at
 * +0xc0 and the Names it releases, last first). */
class Object016aef90 : public Object016ae7e0 /* derived name */
{
  public:
    Object016aef90(const Name &name); /* 0x846c90, its row named after it (D15) */
    virtual ~Object016aef90();

  protected:
    unsigned flags;   /* +0x9c */
    Name tag;         /* +0xa0 */
    float depth;      /* +0xa4 */
    float depthFlat;  /* +0xa8: not stored by the constructor */
    float unknownac;  /* +0xac: -1e9 from the constructor */
    float radius;     /* +0xb0 */
    float forceMul;   /* +0xb4 */
    float forceDelay; /* +0xb8 */
    float sinkTime;   /* +0xbc */
    /* +0xc0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> heldc0;
    void *unknownc8;          /* +0xc8: zero from the constructor, with +0xc0 */
    Vec4 lastNormal;          /* +0xd0: (0, 1, 0, 0) from the constructor (0x1538720) */
    int sleepCount;           /* +0xe0 */
    int insideWater;          /* +0xe4 */
    Member00846c90 unknowne8; /* +0xe8: not stored by the constructor or the destructor */
    Vec4 unknownf0;           /* +0xf0: zero from the constructor */
    Name name100;             /* +0x100 */
    Name name104;             /* +0x104: "WaterSampler.touch" */
    Name name108;             /* +0x108: "WaterSampler.move" */
    Name name10c;             /* +0x10c: "WaterSampler.change" */
    Name name110;             /* +0x110: "WaterSampler.leave" */
    int unknown114;           /* +0x114 */
    Name name118;             /* +0x118 */
    Name interactionTag;      /* +0x11c */
};

#endif
