/* src/include/tlg_game_object016b64f8.h: the class whose vtable is at
 * 0x16b64f8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B64F8_H
#define TLG_GAME_OBJECT016B64F8_H

#include "tlg_game_name.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016ba7f8.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b64f8 : public Object016a76f8
{
};

/* derived names: the class whose vtable is at 0x16b64f8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00b4aed0, a
 * 0x1c0-byte object, and its destructor FUN_00b4b060), derived from
 * Object016ba7f8 (the destructor tail-calls 0xd5c340). Slot 8 is
 * FUN_00b4b950 (leaf_00b4b950.cpp), which the destructor runs first; then
 * the pool at +0x190 is given up and the five Names from +0x1a0 released.
 * Its type registers as "SndxEmitterExt" (0x1c0 bytes, parent
 * SoundEmitterExt; the registered fields are named beside the names already
 * used). The constructor, inlined into the creator (0xb4afd8 to 0xb4b025):
 * the base's out of line, then the vptr, the fields from +0x180 to +0x1b4
 * zero but +0x198's 1.0, and bit 0 of the root's flags set. */
class Object016b64f8 : public Object016ba7f8 /* derived name */
{
  public:
    Object016b64f8(const Name &name)
        : Object016ba7f8(name), unknown180(0), unknown184(0), debugable(0), ticks18c(0),
          distance_bias(1.0f), state19c(0)
    {
        flags16 |= 1;
    }

    virtual ~Object016b64f8();
    /* slot 7, in place of the base's empty body: FUN_00b4b730
     * (leaf_00b4b730.cpp; the vtable's entry at 0x16b6540) */
    virtual void FUN_001af750();

    int unknown180; /* +0x180 */
    int unknown184; /* +0x184 */
    int debugable;  /* +0x188: registered */
    /* +0x18c: the updates counted up to 300, then the end marker posted
     * once (FUN_00b4b3d0); cleared while the node is marked */
    unsigned ticks18c;
    PoolRef01343090<Pool016b64f8> pool; /* +0x190 */
    float distance_bias;                /* +0x198: registered */
    /* +0x19c: a state FUN_00b4b9b0 steps: below a release threshold 0 to 1
     * and 2 to 3, at a play threshold 1 to 2; registered "phase" */
    int state19c;
    Name name1a0; /* +0x1a0: registered "force_parent" */
    Name name1a4; /* +0x1a4: registered "force_asset" */
    Name name1a8; /* +0x1a8: registered "sender_name" */
    Name name1ac; /* +0x1ac: registered "command" */
    Name name1b0; /* +0x1b0: registered "command_sub" */
    u8 unknown1b4[0xc];
};

static_assert(offsetof(Object016b64f8, ticks18c) == 0x18c &&
                  offsetof(Object016b64f8, pool) == 0x190,
              "Object016b64f8");

/* slot 8 (leaf_00b4b950.cpp) */
void FUN_00b4b950(Object016b64f8 *self); /* derived name */

/* derived names: what slot 14 is given: two speeds */
struct Motion00b4b9b0 { /* derived name */
    u8 unknown0[0x20];
    float velocity; /* +0x20 */
    u8 unknown24[0x1c];
    float angularVelocity; /* +0x40 */
};

#endif
