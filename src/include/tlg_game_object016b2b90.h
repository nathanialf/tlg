/* src/include/tlg_game_object016b2b90.h: the class whose vtable is at
 * 0x16b2b90 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016B2B90_H
#define TLG_GAME_OBJECT016B2B90_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: zero, defined with tlg_math.h's constants (float4_points.cpp) */
extern const float FLOAT_ZERO;

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b2b90 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b2b90
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a99070
 * and its complete destructor FUN_00a991f0), derived from Object016b85e0:
 * two Names at +0x254 and +0x258, a counted reference at +0x260 and a
 * counted reference to a pool at +0x268. The destructor gives the pool up
 * (PoolRef01343090::shutdown()); then the members are released, last
 * first, and the base's destructor
 * 0xc55550 runs as a tail call. FUN_00a994a0, slot 1, is the deleting one.
 * The destructor is the class's key function, so leaf_00a991f0.cpp emits the
 * vtable. The other members are not traced.
 * Registered as "Ai2InstructionEntity" (regs.txt: 0x270 bytes, parent
 * "Entity", FUN_002370b0 0x24db67); its creator FUN_00a99070 inlines the
 * constructor after the base's 0xc55320. */
class Object016b2b90 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, then every field
     * zero, the angle a copy of FLOAT_ZERO (an integer store at stage 1: the
     * references' zero is a memset of its own there, and the link's memset of
     * +0x238..+0x25b follows it, 0xa99192..0xa991a8) */
    Object016b2b90(const Name &name)
        : Object016b85e0(name), angle(FLOAT_ZERO), flags(0), satisfyingDist(0.0f),
          satisfyingTime(0.0f), gazeExclDist(0.0f), gazeExclTime(0.0f), randomGazeRate(0.0f)
    {
    }

    virtual ~Object016b2b90();

    /* read by FUN_0041c7c0 (0x41e819, 0x41e671, 0x41e755) */
    float angleValue() const /* derived name */
    {
        return angle;
    }

    unsigned flagsValue() const /* derived name */
    {
        return flags;
    }

    float satisfyingDistance() const /* derived name */
    {
        return satisfyingDist;
    }

  private:
    float angle;          /* +0x238: "angle" */
    unsigned flags;       /* +0x23c: "flags" */
    float satisfyingDist; /* +0x240: "satisfyingDist" */
    float satisfyingTime; /* +0x244: "satisfyingTime" */
    float gazeExclDist;   /* +0x248: "gazeExclDist" */
    float gazeExclTime;   /* +0x24c: "gazeExclTime" */
    float randomGazeRate; /* +0x250: "randomGazeRate" */
    Name nextInstEntName; /* +0x254: "nextInstEntName" */
    Name prevInstEntName; /* +0x258: "prevInstEntName" */
    u8 unknown25c[0x4];
    Ref00503fb0<Object016b9108> held260; /* +0x260: "Ai2InstructionEntityParams" */
    PoolRef01343090<Pool016b2b90> pool;  /* +0x268 */
};

extern Type00503fb0 *D_5829b28; /* derived name: the type of Object016b2b90 */

#endif
