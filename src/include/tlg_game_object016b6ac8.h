/* src/include/tlg_game_object016b6ac8.h: the class whose vtable is at
 * 0x16b6ac8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6AC8_H
#define TLG_GAME_OBJECT016B6AC8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object01343880.h"
#include "tlg_math.h"

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b6ac8 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class of the references in the array at +0xd8 of
 * the class below (their array's destructor inlined there, not 0x134f620);
 * nothing of it is traced but its base */
class Item016b6ac8 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b6ac8
 * (config/vtables.derived.base.txt, stored by its creator FUN_00b56280,
 * which allocates 0x150 bytes and builds it in place, and by its destructor
 * FUN_00b5b3f0), derived from Object01343880 (the creator clears +0x28 and
 * +0x30 after the root's constructor; slots 5 and 6 are that class's, 0x58a0
 * and 0x1343880), and the link Base016d2068 at +0x38, as Object016ba7f8
 * (the creator clears +0x38 to +0x48 before the vptr store, 0xb563b5;
 * FUN_00a50a90 puts the object in its list through it). Slots 7 to 10 are its own (FUN_00b5bc40, FUN_00b5bc80,
 * FUN_00b5db20, FUN_00b5db10; the matched ones written as free functions on
 * views of their own); 7 and 8 are not declared here. */
class Object016b6ac8 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    /* defined in leaf_00b56280.cpp, inlined in the creator FUN_00b56280
     * after the root's (0xcb6310): EntityExt's +0x28 and +0x30, the link at
     * +0x38 (one 16-byte store of zero BEFORE the vptr, 0xb563b5), the vptr,
     * the registered fields (flags 7, minInterval and interval 3.0,
     * debugDistance 99999.0, dirLevel0 1.0 and dirAngle1 180.0 from one
     * 16-byte constant, distanceBias 1.0), then the object handed to the
     * game's sounds when there are any (0xb5646e..0xb564c0) */
    Object016b6ac8(const Name &name);

    virtual ~Object016b6ac8(); /* FUN_00b5b3f0 */
    virtual void slot9();      /* derived name; FUN_00b5db20 */
    virtual void slot10();     /* derived name; FUN_00b5db10 */

    /* the node's "_snd_buss" records replaced by a new one */
    void FUN_00b5bc90();

  private:
    /* the field names are the registration's ("SoundTag", FUN_00b56500,
     * 0xb5b240: 0x150 bytes, parent "EntityExt") */
    PoolRef01343090<Pool016b6ac8> pool48; /* +0x48 */
    unsigned flags;                       /* +0x50 */
    int tagType;                          /* +0x54 */
    u8 unknown58[0x4];
    Name file;           /* +0x5c */
    Name request;        /* +0x60 */
    float maxDistance;   /* +0x64 */
    float minInterval;   /* +0x68 */
    float rate;          /* +0x6c */
    Name command;        /* +0x70 */
    int subType;         /* +0x74 */
    Name proc_file;      /* +0x78 */
    Name name7c;         /* +0x7c: unregistered */
    Name proc_request;   /* +0x80 */
    float debugDistance; /* +0x84 */
    float interval;      /* +0x88 */
    int posted;          /* +0x8c */
    int removed;         /* +0x90 */
    int active;          /* +0x94 */
    float debugValueA;   /* +0x98 */
    float debugValueB;   /* +0x9c */
    int use_limit;       /* +0xa0 */
    float limit_put;     /* +0xa4 */
    float limit_del;     /* +0xa8 */
    int use_limit_ang;   /* +0xac */
    float limit_ang_put; /* +0xb0 */
    float limit_ang_del; /* +0xb4 */
    unsigned release;    /* +0xb8 */
    u8 unknownbc[0x4];
    /* +0xc0: "SndxEmitterExt", a component the destructor takes out of the
     * node that holds it (at its +0x28) when bit 0 of the node's +0x24 is
     * set */
    AtomicRef0045c470<Object01343880> childc0;
    Name emitter_name; /* +0xc8 */
    u8 unknowncc[0x4];
    Ref00503fb0<Object016b9108> WindRecvExt;                 /* +0xd0 */
    Array01343a80<Ref00503fb0<Item016b6ac8>> SoundTag_Param; /* +0xd8 */
    int force_away;                                          /* +0xf0 */
    Name oneshot_command;                                    /* +0xf4 */
    Name oneshot_arg;                                        /* +0xf8 */
    Name oneshot_arg_ext;                                    /* +0xfc */
    float dirLevel0;                                         /* +0x100 */
    float dirLevel1;                                         /* +0x104 */
    float dirAngle0;                                         /* +0x108 */
    float dirAngle1;                                         /* +0x10c */
    float distanceBias;                                      /* +0x110 */
    float impulse_time;                                      /* +0x114 */
    int signal;                                              /* +0x118 */
    int unknown11c;        /* +0x11c: zero from the constructor; not traced */
    Name particle_name;    /* +0x120 */
    Name particle_emitter; /* +0x124 */
    u8 unknown128[0x8];
    Float4 oldWPos; /* +0x130 */
    int unknown140; /* +0x140: zero from the constructor; not traced */
    float diff;     /* +0x144 */
    u8 unknown148[0x8];
};

static_assert(sizeof(Object016b6ac8) == 0x150, "Object016b6ac8: the registered size");

#endif
