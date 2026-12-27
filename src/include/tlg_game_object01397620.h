/* The class whose vtable is at 0x16b5c48 (config/vtables.derived.base.txt;
 * stored by FUN_00b404d0 and its destructor 0x1397620) and its derived class
 * at 0x16b5ce8, over Class137ba70 (tlg_game_multibase.h; all names
 * derived). */
#ifndef TLG_GAME_OBJECT01397620_H
#define TLG_GAME_OBJECT01397620_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_multibase.h"

/* 0x68 bytes: Class137ba70's slots and slot 9 of its own (0x42d0's `return
 * 0`), two counted references at +0x58 and +0x60. Its destructor is
 * 0x1397620 (its row named for it, D15): the vptrs stored, the references
 * released last to first, then Class137ba70's bases'; slot 0 of the vtable
 * (0x1397a90) runs it as a tail call. */
/* The class whose vtable is at 0x16cf3a0 (config/vtables.derived.base.txt;
 * stored by FUN_00b3ec10, FUN_00b404d0 and FUN_00b40d10 after the root's
 * constructor): the slots of Class137ba70 (no slot 9: 0x16cf3f8 is the next
 * group's offset to top); its members follow its vptr stores in the
 * creators: two pointers at +0x40 cleared in one 16-byte store, then the
 * lock at +0x50, which slot 9 of the class at 0x16b5a40 takes (FUN_00b3f8e0:
 * `lock cmpxchg [r15+0x50]` at 0xb3f911) and whose volatile store keeps this
 * class's vptr stores (0xb40612). */
class Object016cf3a0 : public Class137ba70 /* derived name */
{
  public:
    Object016cf3a0(const Name &name) : Class137ba70(name), child40(0), child48(0) {}

  protected:
    Class137ba70 *child40; /* +0x40, derived name: asked when bit 0 is set */
    Class137ba70 *child48; /* +0x48, derived name: asked when bit 2 is set */
    Lock059458a4 lock50;   /* +0x50 */
};

/* creator FUN_00b404d0 (0x68 bytes): Object016cf3a0's members, this class's
 * vptrs, then the two references cleared in one 16-byte store (0xb40656) */
class Object016b5c48 /* derived name */ : public Object016cf3a0
{
  public:
    Object016b5c48(const Name &name) : Object016cf3a0(name) {}

    virtual ~Object016b5c48();
    virtual int slot9();              /* derived name; 0x42d0, not traced */
    void FUN_0137ba50();              /* slot 5, 0xb407f0 */
    int FUN_00004340(int mask) const; /* slot 6, 0xb406d0 */

  protected:
    Ref00503fb0<Class137ba70> unknown58; /* +0x58 */
    Ref00503fb0<Class137ba70> unknown60; /* +0x60 */
};

/* creator FUN_00b40d10 (0x88 bytes): Object016b5c48's members (its vptr
 * stores dead under this class's), this class's vptrs, the array at +0x68
 * empty with its heap the current one and its lock made free, then +0x80
 * (0xb40e86..0xb40ece) */
class Object016b5ce8 /* derived name */ : public Object016b5c48
{
  public:
    Object016b5ce8(const Name &name) : Object016b5c48(name) {}

    virtual ~Object016b5ce8();
    void FUN_0137ba50();              /* slot 5, 0xb41640 */
    int FUN_00004340(int mask) const; /* slot 6, 0xb414a0 */

  private:
    Array01343a80<Ref00503fb0<Object016b9108>> unknown68; /* +0x68, its lock at +0x7c */
    Ref00503fb0<Class137ba70> unknown80;                  /* +0x80 */
};

/* derived name: a pair copied number by number between the two blocks of
 * Params016b5a40's copy (0xb3faa1 to 0xb3fab5); Float2 (tlg_game_float2.h) has no copy of its own and goes whole
 * with the fields beside it */
struct Ratio016b5a40 {
    Ratio016b5a40(float x, float y) : x(x), y(y) {}

    Ratio016b5a40(const Ratio016b5a40 &other) : x(other.x), y(other.y) {}

    float x;
    float y;
};

/* derived name: the fields "TricoTextureAnimationNormal" registers (regs.txt:
 * FUN_0092ddb0 0x941e4e, 0xd0 bytes, parent "TricoTextureRotationNormal", the
 * 0x68 bytes of Object016b5c48), set by a constructor of their own that runs
 * BEFORE the root's (FUN_00b3ec10: 0xb3ed19..0xb3ed43, then the call to
 * 0xcb6310): a non-polymorphic first base, laid out after the polymorphic
 * one at +0x68. The four ints from +0x68 in one 16-byte store of {0, 1, 0,
 * -1} (0x1540f40), the run from +0x78 to +0x9f cleared, tileRatio {1.0f,
 * 1.0f}, rotationType 0; the fields from +0xac are not stored. The kinds of
 * the fields marked u32 are not read. */
struct Params016b5a40 /* derived name */
{
    Params016b5a40()
        : dir8symmetry(0), sceneNum(1), startIndexRandom(0), stillNum(-1), stillInt(0),
          stillIntRange(0), stillTime(0), stillTimeRange(0), orientTime(0), orientTimeRange(0),
          velocityA(0), velocityARange(0), velocityB(0), velocityBRange(0), tileRatio(1.0f, 1.0f),
          rotationType(0)
    {
    }

    int dir8symmetry;            /* +0x68: "dir8symmetry" */
    unsigned sceneNum;           /* +0x6c: "sceneNum" */
    int startIndexRandom;        /* +0x70: "startIndexRandom" */
    int stillNum;                /* +0x74: "stillNum" */
    float stillInt;              /* +0x78: "stillInt" */
    float stillIntRange;         /* +0x7c: "stillIntRange" */
    float stillTime;             /* +0x80: "stillTime" */
    float stillTimeRange;        /* +0x84: "stillTimeRange" */
    float orientTime;            /* +0x88: "orientTime" */
    float orientTimeRange;       /* +0x8c: "orientTimeRange" */
    float velocityA;             /* +0x90: "velocityA" */
    float velocityARange;        /* +0x94: "velocityARange" */
    float velocityB;             /* +0x98: "velocityB" */
    float velocityBRange;        /* +0x9c: "velocityBRange" */
    Ratio016b5a40 tileRatio;     /* +0xa0: "tileRatio" */
    u32 rotationType;            /* +0xa8: "rotationType" */
    u32 rotationOffset;          /* +0xac: "rotationOffset" */
    u32 rotationOffsetRange;     /* +0xb0: "rotationOffsetRange" */
    u32 rotationVelocity;        /* +0xb4: "rotationVelocity" */
    u32 rotationVelocityRange;   /* +0xb8: "rotationVelocityRange" */
    u32 rotationCoff;            /* +0xbc: "rotationCoff" */
    u32 rotationLowInitVelocity; /* +0xc0: "rotationLowInitVelocity" */
    u32 alphaRotateMin;          /* +0xc4: "alphaRotateMin" */
    u32 alphaRotateMax;          /* +0xc8: "alphaRotateMax" */
    u32 alphaRotateCoff;         /* +0xcc: "alphaRotateCoff" */
};

/* "TricoTextureAnimationNormal", the class whose vtable is at 0x16b5a40
 * (config/vtables.derived.base.txt): creator FUN_00b3ec10 (`mov edi, 0xd0`):
 * Params016b5a40's fields, the root's constructor, Object016cf3a0's members
 * after its vptrs, kept by the lock at +0x50 (0xb3eda9), Object016b5c48's
 * references (0xb3edb0; its own vptr stores dead), then this class's vptrs
 * (0xb3edc1, 0xb3edc8). Slot 0 its destructor (0x1397a90, the key function,
 * leaf_01397a90.cpp; its body empty, so the base's runs as a tail call),
 * slots 5 and 6 Object016b5c48's (0xb407f0, 0xb406d0), slot 9 0xb3f8e0
 * (takes the lock at +0x50: `lock cmpxchg [r15+0x50]` 0xb3f911). */
class Object016b5a40 /* derived name */ : public Params016b5a40, public Object016b5c48
{
  public:
    Object016b5a40(const Name &name) : Object016b5c48(name) {}

    virtual ~Object016b5a40();
    void *FUN_00b3f8e0(void *context); /* derived name; slot 9 of the vtable */
};

#endif
