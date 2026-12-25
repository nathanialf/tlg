/* src/include/tlg_game_object007ac460.h: the class whose vtable is at
 * 0x16ade58, registered as "RagdollConstraintController" (game region;
 * docs/TARGETS.md). The field names are the registration's (FUN_007b3320,
 * 0x7c7ad8: 0x80 bytes, parent "RagdollExt"); every other name is derived. */
#ifndef TLG_GAME_OBJECT007AC460_H
#define TLG_GAME_OBJECT007AC460_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8c98.h"
#include "tlg_game_object016ba058.h"

/* derived names: the class whose vtable is at 0x16ade58
 * (config/vtables.derived.base.txt, stored by its creator FUN_007a6f20 and
 * its destructor FUN_007ac460), derived from Object016ba058 (RagdollExt,
 * whose destructor is 0xd157e0). The destructor is the class's key function
 * (leaf_007ac460.cpp). */
class Object007ac460 : public Object016ba058 /* derived name */
{
  public:
    /* inlined in the creator FUN_007a6f20 after RagdollExt's (the object
     * handed to the holder, `call 0xd1da80` at 0x7a7074): the vptr, the
     * sixteen bytes at +0x48 and the array (its heap, its lock free) in
     * one 32-byte store and the index, DebugPrimFlags; then the base's
     * priority set to 3 and the two registered values (0x7a70c1..0x7a70cf);
     * DebugFlags is not set */
    Object007ac460(const Name &name)
        : Object016ba058(name), unknown48(), character(0), DebugPrimFlags(0)
    {
        priority = 3;
        TransitTime = -1.0f;
        PredictInitialPositionUseType = 1;
    }

    virtual ~Object007ac460();

    /* slot 10 (0x7acf80; leaf_007acf80.cpp) */
    virtual void FUN_00d15950(Object016b85e0 *ragdoll, float elapsed);

  public:
    /* +0x48 and +0x50 public: FUN_00719c40, a member of the character's class, sets both and
     * the mark (0x71af85 to 0x71af8d). +0x48: zero from the constructor; FUN_00719c40 stores the
     * character's CharacterAnimationExt's pose (its +0xa0) here (0x71af89: [rsp + 0xb8]); nothing
     * traced reads it, so its type is left */
    void *unknown48;
    /* +0x50: derived name: the character's Model (0x59453d8): FUN_00719c40
     * stores its CustomProxyExt's owner here once it is found to be of that
     * type (0x719dae, 0x71af85); slot 10 looks the CustomProxyExt up in it
     * (0x7acfbb); zero from the constructor */
    Object016b8c98 *character;

  private:
    /* +0x58: "RagdollNodeConstraint", torn down by the destructor (0x134f620) */
    Array01343a80<Ref00503fb0<Object016b9108>> RagdollNodeConstraint;
    float TransitTime;                 /* +0x70 */
    int PredictInitialPositionUseType; /* +0x74 */
    u32 DebugFlags;                    /* +0x78 */
    u32 DebugPrimFlags;                /* +0x7c */
};

static_assert(sizeof(Object007ac460) == 0x80, "Object007ac460: the registered size");

#endif
