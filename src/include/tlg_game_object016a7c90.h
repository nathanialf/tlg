/* src/include/tlg_game_object016a7c90.h: the class whose vtable is at
 * 0x16a7c90, registered as "Ai2FloorHeightGridExt" (game region;
 * docs/TARGETS.md). The field names are the registration's (FUN_002a65f0,
 * 0x2a7710: 0xb0 bytes, parent "EntityExt"); every other name is derived. */
#ifndef TLG_GAME_OBJECT016A7C90_H
#define TLG_GAME_OBJECT016A7C90_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_element0134aa10.h"
#include "tlg_game_node.h"
#include "tlg_math.h"

/* the array's destructor (0x134aa10) and clear(unsigned) (0x134a8c0) are
 * compiled once, in leaf_0134aa10.cpp: the creator calls clear (`call
 * 0x134a8c0` at 0x2a65ac) */
extern template Array05943280<Element0134aa10>::~Array05943280();
extern template void Array05943280<Element0134aa10>::clear(unsigned);

/* derived names: the class whose vtable is at 0x16a7c90
 * (config/vtables.derived.base.txt, stored by its creator FUN_002a63d0 and
 * its destructors): slot 5 is EntityExt's FUN_000058a0. Its destructor is
 * the class's key function (leaf_0134aa10.cpp). */
class Object016a7c90 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_002a63d0 after the root's constructor:
     * EntityExt's +0x28 and +0x30, the vptr, the array with its heap, then
     * the body: the 32 zero bytes from +0x40 and the registered values after
     * the array's heap read (0x2a6579 on; +0x64 from one 16-byte constant:
     * 10, 6, 0, 0), the array cleared to no room last */
    Object016a7c90(const Name &name) : Object01343880(name)
    {
        unknown40 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        unknown50 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        gridSize = 1.0f;
        gridCountZ = 10;
        gridCountX = 6;
        isRequest = 0;
        isReady = 0;
        rayCastLimit = 10;
        raycastFilterPhase1 = 0x4000;
        raycastFilterPhase2 = 0x8000000;
        raycastOffsetPhase1 = 5.0f;
        raycastOffsetPhase2 = 1.0f;
        elements78.clear(0);
    }

    virtual ~Object016a7c90();

    void request(const Float4A &position, const Float4A &direction, float size, int countZ,
                 int countX, int force); /* derived name; FUN_002a7a00 */

  private:
    u8 unknown34[0xc];
    Float4A unknown40; /* +0x40: zero from the constructor; not traced */
    Float4A unknown50; /* +0x50: zero from the constructor; not traced */
    float gridSize;    /* +0x60 */
    u32 gridCountZ;    /* +0x64 */
    u32 gridCountX;    /* +0x68 */
    int isRequest;     /* +0x6c */
    int isReady;       /* +0x70 */
    u8 unknown74[0x4];
    Array01343a80<Element0134aa10> elements78; /* +0x78 */
    u32 rayCastLimit;                          /* +0x90 */
    u32 raycastFilterPhase1;                   /* +0x94 */
    u32 raycastFilterPhase2;                   /* +0x98 */
    float raycastOffsetPhase1;                 /* +0x9c */
    float raycastOffsetPhase2;                 /* +0xa0 */
    u8 unknowna4[0xc];
};

static_assert(sizeof(Object016a7c90) == 0xb0, "Object016a7c90: the registered size");

#endif
