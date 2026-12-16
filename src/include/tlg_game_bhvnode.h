/* src/include/tlg_game_bhvnode.h: the nodes of an animation graph (game
 * region; docs/TARGETS.md). The type and field names are the
 * registrations' (FUN_00cbb0e0): "BhvNode" (FUN_00e03660, 0xe0387f; size
 * 0x28), "AnimationClip" (FUN_00bde850, 0xbdfcc1; 0xa0, parent BhvNode),
 * "AnimationState" (FUN_00bf1e30, 0xbf561e; 0x110), "AnimationGraph"
 * (FUN_00be8ef0, 0xbe9c7f; 0xa8), "CustomAnimationClip" (FUN_005ccd60,
 * 0x5cd99a; 0x138, parent AnimationClip, the global D_57fbe40) and
 * "DeltaTimeModifier" (FUN_005ccd60, 0x5d4091; 0x48, the global D_57fbeb8),
 * "BhvSwitch" (FUN_00e03660, 0xe05699; 0x48, the global D_59381b0); the
 * global D_58b6970 holds AnimationState's type.
 * A field the registration calls by its type ("BhvNode") carries a derived
 * name; only the members a written function reads are laid out. */
#ifndef TLG_GAME_BHVNODE_H
#define TLG_GAME_BHVNODE_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b7c98.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_readlock.h"

class Object016b85e0;

/* the types "CustomAnimationClip", "DeltaTimeModifier", "AnimationState"
 * and "BhvSwitch" register */
extern Type00503fb0 *D_57fbe40;
extern Type00503fb0 *D_57fbeb8;
extern Type00503fb0 *D_58b6970;
extern Type00503fb0 *D_59381b0;

class BhvNode : public Object016b9108
{
  public:
    /* the base built from the name, then +0x24 cleared: the word the
     * derived constructors set after their members (0xbdc098 then 0xbdc0dc,
     * the first store kept by the array's owner lookup between them) */
    BhvNode(const Name &name) : Object016b9108(name), nodeKind(0) {}

    /* slots 5 to 8: not traced */
    virtual void slot5(); /* derived name */
    virtual void slot6(); /* derived name */
    virtual void slot7(); /* derived name */
    virtual void slot8(); /* derived name */
    /* slot 9 (`call [rax+0x48]`), handed the scene node the graph plays on
     * (FUN_004c0160, its result not used) */
    virtual void slot9(Object016b85e0 *node); /* derived name */

    /* +0x24: 0 from the constructor, then each derived class's own value
     * (0x26 for AnimationBlend2, 0xbdc0dc; 1 for AnimationBhvExtern,
     * 0xbdbb0d) */
    int nodeKind; /* derived name */
};

class AnimationClip : public BhvNode
{
  public:
    Name animName; /* +0x28 */
    u8 unknown2c[0x4];
    u32 flags; /* +0x30: bit 0, the clip loops (FUN_00586470) */
    /* +0x34: not registered: seconds added to the time the clip is started
     * at (FUN_00586470) */
    float startOffset; /* derived name */
    int startFrame;    /* +0x38 */
    int endFrame;      /* +0x3c */
    float duration;    /* +0x40 */
    int durFrames;     /* +0x44 */
    float speed;       /* +0x48 */
    int rootIndex;     /* +0x4c */
    /* +0x50: not registered: taken as a reader while the markers are read
     * (FUN_00586470, FUN_00587d10) */
    ReadLock01331c10 lock; /* derived name */
    u8 unknown54[0xc];
    /* +0x60: not registered: the key FUN_00be3040 makes the clip's record
     * for (FUN_004c0160) */
    Key00be3040 *key; /* derived name */
    u8 unknown68[0x8];
    Array05943280<Ref00503fb0<Object016b7c98>> AnimationMarker; /* +0x70 */
    u8 unknown88[0x18];
};

/* the registered "AnimationAssociationData" (FUN_00ad9d20, 0xae5919; 0x210):
 * a clip's association, its proxy state read for the demo test
 * (FUN_002dbfe0: 36 to 38) */
class AnimationAssociationData : public Object016b9108
{
  public:
    Name controlMode; /* +0x24: "ControlMode" */
    int proxyState;   /* +0x28: "ProxyState" */
    u8 unknown2c[0x210 - 0x2c];
};

class CustomAnimationClip : public AnimationClip
{
  public:
    u8 unknowna0[0x8];
    /* +0xa8: "AnimationAssociationData" */
    Array05943280<Ref00503fb0<AnimationAssociationData>> animationAssociationDatas;
    u8 unknownc0[0x78];
};

static_assert(__builtin_offsetof(AnimationAssociationData, proxyState) == 0x28 &&
                  sizeof(AnimationAssociationData) == 0x210 &&
                  __builtin_offsetof(CustomAnimationClip, animationAssociationDatas) == 0xa8 &&
                  sizeof(CustomAnimationClip) == 0x138,
              "the registered layouts");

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

/* a switch among the nodes it holds ("BhvNode", +0x30) */
class BhvSwitch : public BhvNode
{
  public:
    u32 flags; /* +0x28 */
    u8 unknown2c[0x4];
    Array05943280<Ref00503fb0<BhvNode>> nodes; /* +0x30: "BhvNode"; derived name */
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
                  sizeof(BhvSwitch) == 0x48 &&
                  __builtin_offsetof(AnimationClip, duration) == 0x40 &&
                  __builtin_offsetof(AnimationGraph, nodes) == 0x48,
              "the animation nodes' registered layout");

#endif
