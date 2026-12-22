/* src/include/tlg_game_object016a8618.h: the class whose vtable is at 0x16a8618
 * (game region; docs/TARGETS.md). Every name here is derived but the
 * registered ones. */
#ifndef TLG_GAME_OBJECT016A8618_H
#define TLG_GAME_OBJECT016A8618_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_constraint.h"
#include "tlg_game_element01225c30.h"
#include "tlg_game_name.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b9108.h"

/* derived name: the kind of pool it refers to; nothing of it is traced but
 * its base */
class Pool016a8618 : public Object016a76f8
{
};

/* FUN_00326670 (leaf_00326670.cpp): the bodies' clear(), out of line */
extern template void RefArray0134f620<RigidBodyExt>::clear();

/* the untyped references' emptying is compiled once, in its own unit
 * (leaf_0134f620.cpp) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* derived names: the class whose vtable is at 0x16a8618
 * (config/vtables.derived.base.txt, stored by its constructor 0x325a50 and
 * FUN_00325ed0), registered "CondorAi2TailHangdown" (regs FUN_002370b0
 * 0x259ab7: 0x100 bytes, parent Object): the condor's tail let down as a
 * rope: a body, a constraint and a node for each of its parts, made while it
 * hangs (FUN_003073c0) and given back by FUN_00326200. */
class Object016a8618 : public Object016b9108 /* derived name */
{
  public:
    Object016a8618(const Name &name); /* 0x325a50 */
    virtual ~Object016a8618();

    /* 0x326200: the parts taken out of the world and let go */
    void FUN_00326200();

  private:
    int hangdownState; /* +0x24: registered */
    int actionCommand; /* +0x28: registered */
    int active;        /* +0x2c: derived name: the parts are made */
    int unknown30;     /* +0x30 */
    float unknown34;   /* +0x34 */
    float attachSpan;  /* +0x38: registered */
    u8 unknown3c[0x4];
    Float4A unknown40;                  /* +0x40 */
    Float4A unknown50;                  /* +0x50 */
    float termCheckHeight;              /* +0x60: registered */
    int unknown64;                      /* +0x64 */
    float restLength;                   /* +0x68: registered */
    Ref00503fb0<Object016b9108> held70; /* +0x70: registered "Entity" */
    /* +0x78: registered "RigidBodyExt"; emptied by the same copy of clear()
     * as the array below (0x325cca, 0x325cd3) */
    RefArray0134f620<RigidBodyExt> bodies78;
    RefArray0134f620<RigidBodyExt> bodies; /* +0x90: derived name: a body for each part */
    /* +0xa8: derived name: the constraints between them (made by
     * FUN_003073c0: 0x134c610 and 0x134c6f0 at 0x30b839) */
    RefArray0134f620<Constraint> constraints;
    Array01343a80<Ref00503fb0<Object016b9108>> nodes; /* +0xc0: derived name: the parts' nodes */
    /* +0xd8: derived name: 25 of them, of the element with no constructor:
     * the zero is appended from the frame, under the stack guard (0x325cf0,
     * 0x325daa), as FUN_013609d0's */
    Array01343a80<Rotation01225c30> points;
    int enableDebug;                    /* +0xf0: registered */
    PoolRef01343090<Pool016a8618> pool; /* +0xf8 */
};

static_assert(sizeof(Object016a8618) == 0x100, "Object016a8618");

#endif
