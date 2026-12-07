/* src/include/tlg_game_object016b0408.h: the class whose vtable is at 0x16b0408
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B0408_H
#define TLG_GAME_OBJECT016B0408_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b0408 : public Object016a76f8 /* derived name */
{
};

/* derived name: an element of the first two arrays below: a point or a
 * direction of three floats, 12 bytes aligned to 4 (the constructor reserves
 * four, `mov edx, 0x30; mov ecx, 4`, and clears each word; the registration
 * gives both arrays record kind 6) */
struct Element016b0408 { /* derived name */
    float x;             /* +0x0 */
    float y;             /* +0x4 */
    float z;             /* +0x8 */
};

class RigidBodyExt; /* tlg_game_rigidbodyext.h */

/* derived names: the class whose vtable is at 0x16b0408
 * (config/vtables.derived.base.txt, stored by FUN_008e3e00 FUN_008e4270), 0xb0 bytes
 * (`mov edi, 0xb0` before operator new in its creator FUN_008e3ca0),
 * derived from Object016b9108 (its constructor 0x8e3e00 first calls 0xcb6310, that
 * class's constructor). Its type is the one FUN_008c25c0 registers as
 * "MissionImpulse" (FUN_00cbb0e0 at 0x8c3db9, the record D_581f728 its
 * creator FUN_008e3ca0 leaves for the constructor: the size 0xb0), the
 * fields below under the registration's names; the two bodies' records
 * are both named "RigidBodyExt". The script function "GetImpulse"
 * (FUN_008d3550) fills the one Object016b02e0 holds at +0xa8. */
class Object016b0408 : public Object016b9108 /* derived name */
{
  public:
    Object016b0408(const Name &name); /* 0x8e3e00, its row named after it (D15) */
    virtual ~Object016b0408();
    virtual void slot5(); /* derived name; FUN_008e45a0, an empty body */

  private:
    u8 unknown24[0x4];
    PoolRef01343090<Pool016b0408> pool; /* +0x28 */

  public:
    /* +0x30 to +0x4f: zero from the constructor (one 32-byte clear,
     * `vmovups ymmword [rbx+0x30]`) */
    RigidBodyExt *rigidBodyA; /* +0x30: "RigidBodyExt" (derived name) */
    RigidBodyExt *rigidBodyB; /* +0x38: "RigidBodyExt" (derived name) */
    int attributeA;           /* +0x40: "attributeA" */
    int attributeB;           /* +0x44: "attributeB" */
    int isNewManifold;        /* +0x48: "isNewManifold" */
    unsigned numContacts;     /* +0x4c: "numContacts" */
    /* four made by the constructor, each array with its lock (the
     * constructor's `mov dword [rbx+0x64], 0` after the first's fields), 0x18
     * bytes apart */
    Array01343a80<Element016b0408> contactPoints;  /* +0x50: "contact_points" */
    Array01343a80<Element016b0408> contactNormals; /* +0x68: "contact_normals" */
    Array01343a80<float> overlap;                  /* +0x80: "overlap" */
    Array01343a80<float> impulses;                 /* +0x98: "impulses" */
};

#endif
