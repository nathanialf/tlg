/* src/include/tlg_game_object016adec8.h: the class whose vtable is at
 * 0x16adec8, registered as "RagdollRootPenetrationSolver" (game region;
 * docs/TARGETS.md). The field names are the registration's (FUN_007b3320,
 * 0x7c87f6: 0x330 bytes, parent "RagdollExt"); every other name is
 * derived. */
#ifndef TLG_GAME_OBJECT016ADEC8_H
#define TLG_GAME_OBJECT016ADEC8_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba058.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_part0134af20.h"

/* derived name: an element of the array the class below owns at +0x318:
 * 0xb0 bytes (`imul rax, rax, 0xb0` over the count before the block), a
 * counted reference at +0x98 the only part with a destructor; 16-aligned
 * (the array's cookie is 16 bytes: the count at -0x8, the block from
 * -0x10), as Element00d1e230 (leaf_00d1e230.cpp). The rest is not traced. */
struct alignas(16) Element007af0d0 { /* derived name */
    u8 unknown0[0x98];
    Ref00503fb0<Object016b9108> held; /* +0x98 */
    u8 unknowna0[0x10];
};

/* derived names: the class whose vtable is at 0x16adec8
 * (config/vtables.derived.base.txt, stored by its creator FUN_007aeee0),
 * derived from Object016ba058. Its complete destructor FUN_007af0d0 (the
 * class's key function, so leaf_007af0d0.cpp emits the vtable) deletes the
 * array of elements at +0x318 and the block at +0x320, each then cleared;
 * the members then destroy the object at +0x120 (0x135e680) and the one at
 * +0x60 (its counted reference at +0xf8 released), and the base's
 * destructor runs as a tail call. FUN_007af2a0, slot 1, is the deleting
 * one, which calls it. */
class Object016adec8 : public Object016ba058 /* derived name */
{
  public:
    /* inlined in the creator FUN_007aeee0 after RagdollExt's (the object
     * handed to the holder, `call 0xd1da80` at 0x7af034): the vptr, the
     * sixteen bytes from +0x48, lengthOfOffsetFromHitLocation, the two
     * members' constructors called (0x13455b0, 0x615670), radius 0.1 and the
     * zeros after it, then the base's priority set to 4 (0x7af093) */
    Object016adec8(const Name &name)
        : Object016ba058(name), unknown48(0), unknown4c(0), checkType(0), ignoreFilterTarget(0),
          lengthOfOffsetFromHitLocation(0.00001f), radius(0.1f), elements(0), block320(0),
          unknown328(0), DebugPrimFlags(0)
    {
        priority = 4;
    }

    virtual ~Object016adec8();

  private:
    int unknown48;          /* +0x48: zero from the constructor; not traced */
    int unknown4c;          /* +0x4c: zero from the constructor; not traced */
    int checkType;          /* +0x50 */
    u32 ignoreFilterTarget; /* +0x54 */
    u8 unknown58[0x4];
    float lengthOfOffsetFromHitLocation; /* +0x5c */
    Member013455b0 member60;             /* +0x60 */
    u8 unknown110[0x10];
    Object016cb358 member120; /* +0x120 */
    float radius;             /* +0x310 */
    u8 unknown314[0x4];
    Element007af0d0 *elements; /* +0x318 */
    int *block320;             /* +0x320: deleted with delete[]; its contents not traced */
    int unknown328;            /* +0x328: zero from the constructor; not traced */
    u32 DebugPrimFlags;        /* +0x32c */
};

static_assert(sizeof(Object016adec8) == 0x330, "Object016adec8: the registered size");

#endif
