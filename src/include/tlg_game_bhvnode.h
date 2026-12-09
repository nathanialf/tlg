/* src/include/tlg_game_bhvnode.h: the nodes of an animation graph (game
 * region; docs/TARGETS.md). The type and field names are the
 * registrations' (FUN_00cbb0e0): "BhvNode" (FUN_00e03660, 0xe0387f; size
 * 0x28), "AnimationClip" (FUN_00bde850, 0xbdfcc1; 0xa0, parent BhvNode),
 * "AnimationState" (FUN_00bf1e30, 0xbf561e; 0x110), "AnimationGraph"
 * (FUN_00be8ef0, 0xbe9c7f; 0xa8), "CustomAnimationClip" (FUN_005ccd60,
 * 0x5cd99a; 0x138, parent AnimationClip, the global D_57fbe40) and
 * "DeltaTimeModifier" (FUN_005ccd60, 0x5d4091; 0x48, the global D_57fbeb8).
 * A field the registration calls by its type ("BhvNode") carries a derived
 * name; only the members a written function reads are laid out. */
#ifndef TLG_GAME_BHVNODE_H
#define TLG_GAME_BHVNODE_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

class Object016b85e0;

/* the types "CustomAnimationClip" and "DeltaTimeModifier" register */
extern Type00503fb0 *D_57fbe40;
extern Type00503fb0 *D_57fbeb8;

class BhvNode : public Object016b9108
{
  public:
    /* slots 5 to 8: not traced */
    virtual void slot5(); /* derived name */
    virtual void slot6(); /* derived name */
    virtual void slot7(); /* derived name */
    virtual void slot8(); /* derived name */
    /* slot 9 (`call [rax+0x48]`), handed the scene node the graph plays on
     * (FUN_004c0160, its result not used) */
    virtual void slot9(Object016b85e0 *node); /* derived name */

    u8 unknown24[0x4];
};

class AnimationClip : public BhvNode
{
  public:
    Name animName; /* +0x28 */
    u8 unknown2c[0x4];
    u32 flags; /* +0x30 */
    u8 unknown34[0x4];
    int startFrame; /* +0x38 */
    int endFrame;   /* +0x3c */
    float duration; /* +0x40 */
    int durFrames;  /* +0x44 */
    float speed;    /* +0x48 */
    int rootIndex;  /* +0x4c */
    u8 unknown50[0x10];
    /* +0x60: not registered: the key FUN_00be3040 makes the clip's record
     * for (FUN_004c0160) */
    Key00be3040 *key; /* derived name */
    u8 unknown68[0x38];
};

class CustomAnimationClip : public AnimationClip
{
  public:
    u8 unknowna0[0x98];
};

class DeltaTimeModifier : public BhvNode
{
  public:
    u32 modifierFlags; /* +0x28 */
    u8 unknown2c[0x4];
    Ref00503fb0<BhvNode> node; /* +0x30: "BhvNode", the node it modifies; derived name */
    float fixedRatio;          /* +0x38 */
    float minRatio;            /* +0x3c */
    float maxRatio;            /* +0x40 */
    u8 unknown44[0x4];
};

class AnimationState : public BhvNode
{
  public:
    u8 unknown28[0x30];
    Ref00503fb0<BhvNode> node; /* +0x58: "BhvNode", what the state plays; derived name */
    float transitionTime;      /* +0x60 */
    float distance;            /* +0x64 */
    u8 unknown68[0xa8];
};

class AnimationGraph : public BhvNode
{
  public:
    u8 unknown28[0x20];
    Array05943280<Ref00503fb0<BhvNode>> nodes; /* +0x48: "BhvNode", the states; derived name */
    u8 unknown60[0x48];
};

static_assert(sizeof(BhvNode) == 0x28 && sizeof(AnimationClip) == 0xa0 &&
                  sizeof(CustomAnimationClip) == 0x138 && sizeof(DeltaTimeModifier) == 0x48 &&
                  sizeof(AnimationState) == 0x110 && sizeof(AnimationGraph) == 0xa8 &&
                  __builtin_offsetof(AnimationClip, duration) == 0x40 &&
                  __builtin_offsetof(AnimationGraph, nodes) == 0x48,
              "the animation nodes' registered layout");

#endif
