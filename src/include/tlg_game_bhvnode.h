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
#include "tlg_game_array01343a80.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b7a40.h"
#include "tlg_game_object016b43d0.h"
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
/* the type "AnimationClip" registers (FUN_00bde850, 0xbdfcc1) */
extern Type00503fb0 *D_58b62f8;

class BhvNode : public Object016b9108
{
  public:
    /* the base built from the name, then +0x24 cleared: the word the
     * derived constructors set after their members (0xbdc098 then 0xbdc0dc,
     * the first store kept by the array's owner lookup between them; 0 at
     * +0x24 before AnimationClip's vptr, 0xbde748, 0xbde74f) */
    BhvNode(const Name &name) : Object016b9108(name), nodeKind(0) {}

    /* slots 5 to 8: not traced */
    virtual void slot5(); /* derived name */
    virtual void slot6(); /* derived name */
    virtual void slot7(); /* derived name */
    virtual void slot8(); /* derived name */
    /* slot 9 (`call [rax+0x48]`), handed the scene node the graph plays on
     * (FUN_004c0160, its result not used; AnimationClip's returns whether
     * it bound its data) */
    virtual int slot9(Object016b85e0 *node); /* derived name */

    /* +0x24: not registered: 0 from the constructor, then each derived
     * class's own value (0x26 for AnimationBlend2, 0xbdc0dc; 1 for
     * AnimationBhvExtern, 0xbdbb0d; 40 for AnimationClip, `mov dword
     * [rbx+0x24], 0x28` at 0xbde809, the creator's last store;
     * AnimationState 36 at 0xbf1de4) */
    int nodeKind; /* derived name */
};

/* the vtable at 0x16b7938 (stored by FUN_0057cf50, FUN_00bde630 and the
 * destructor FUN_00bdfe70, the class's key function: leaf_00bdfe70.cpp
 * emits the vtable); slots 5 to 11 its own (bodies not written but slots 7
 * and 8) */
class AnimationClip : public BhvNode
{
  public:
    /* inlined in the creators FUN_00bde630 and FUN_0057cf50 after the
     * root's constructor: the vptr, the 16 bytes from +0x28 zero, -1 at
     * +0x38 and +0x3c, 1.0 at +0x48, the lock's dword at +0x50, +0x54 left
     * as it is, the references from +0x58 empty, the two arrays with their
     * heaps (+0x80, +0x98), then the node kind (0xbde809) */
    AnimationClip(const Name &name)
        : BhvNode(name), flags(0), startOffset(0.0f), startFrame(-1), endFrame(-1), duration(0.0f),
          durFrames(0), speed(1.0f), rootIndex(0), lock{0}
    {
        nodeKind = 40;
    }

    virtual ~AnimationClip();
    virtual void slot5(); /* derived name; FUN_00c1b340, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */
    /* slot 7, FUN_00be0150: the data bind at +0x60 set to the one
     * FUN_00be0220 finds for animName */
    virtual void slot7(); /* derived name */
    /* slot 8, FUN_00be09c0 (leaf_00be09c0.cpp): under the reader lock at
     * +0x50 the markers dropped, the references at +0x58 and +0x60 emptied
     * by compare-and-swap, the name at +0x2c emptied */
    virtual void slot8(); /* derived name */
    /* slot 9, FUN_00be0c40: the data bind for animName found again and
     * handed to slot 10, then held at +0x60, the name at +0x2c made the
     * same; 0 when nothing was done */
    virtual int slot9(Object016b85e0 *node); /* derived name */
    /* slot 10, FUN_00be0e20: given the data bind slot 9 found; not traced */
    virtual void slot10(Object016b85e0 *node, Object016b7a40 *found); /* derived name */
    virtual void slot11(); /* derived name; FUN_00be0c30, not traced */

    Name animName; /* +0x28 */
    /* +0x2c: not registered: the name the data bind at +0x60 was found
     * for (slot 9), released by the destructor */
    Name boundName; /* derived name */
    /* +0x30: bit 0, the clip loops (FUN_00586470); bit 4 keeps the
     * markers empty when FUN_0057d360 fills them (`test byte [r13+0x30],
     * 0x10`) */
    u32 flags;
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
     * (FUN_00586470, FUN_00587d10, slot 8); a writer holds it by
     * exchanging 0 for 0x10000 and gives it back by exchanging it for 0
     * (FUN_0057d360) */
    ReadLock01331c10 lock; /* derived name */
    u8 unknown54[0x4];
    /* +0x58: not registered: a counted reference, released by the
     * destructor */
    Ref00503fb0<Object016b9108> held58; /* derived name */
    /* +0x60: not registered: the data bind of animName (slot 7, slot 9:
     * exchanged by compare-and-swap), the key FUN_00be3040 makes the clip's
     * record for (FUN_004c0160); released by the destructor */
    AtomicRef0045c470<Object016c7fb0> dataBind;            /* derived name */
    Ref00503fb0<Object016b9108> MultipleAnimationDataBind; /* +0x68 */
    /* +0x70: torn down by the destructor (`lea rdi, [rbx+0x70]; call
     * 0x134f620`) */
    RefArray0134f620<Object016b7c98> AnimationMarker;
    /* +0x88: released by the destructor (`mov rax, [rbx+0x88]; ... cmp
     * ecx, 0xa`) */
    Array01343a80<float> ratios;
};

/* derived name: the data bind for a name, made through its type's record
 * at 0x58b6458 (`mov rsi, [0x58b6458]` before FUN_00cbc5a0) when it is not
 * found (1,942 bytes, not written; its third argument is zero from slot 7) */
Object016b7a40 *FUN_00be0220(AnimationClip *self, const Name &name, Object016b85e0 *node);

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

/* the registered "PhysicsAssociationData" (FUN_005ccd60, 0x5d05f7; 0x30
 * bytes), "AnimationExtraTrack" (0x5d8a5a; 0xd8) and "AnimationPaInfluence"
 * (0x5d90bd; 0x30): what a custom clip's arrays hold; not traced */
class PhysicsAssociationData : public Object016b9108
{
    u8 unknown24[0x30 - 0x24];
};

class AnimationExtraTrack : public Object016b9108
{
    u8 unknown24[0xd8 - 0x24];
};

class AnimationPaInfluence : public Object016b9108
{
    u8 unknown24[0x30 - 0x24];
};

/* the vtable at 0x16ab758 (stored by its creator FUN_0057cf50 and the
 * destructor FUN_0057def0, the class's key function: leaf_0057de00.cpp
 * emits the vtable). The arrays' element types are the registration's;
 * each array's destructor is in line in the class's own (cookbook 6801),
 * the one at +0xc0 the shared 0x134f620 (`lea rdi, [rbx+0xc0]; call`) */
class CustomAnimationClip : public AnimationClip
{
  public:
    /* inlined in its creator FUN_0057cf50 after AnimationClip's
     * constructor: the vptr (0x16ab768 at 0x57d13a), the name at +0xa0, the
     * six arrays with their heaps, then the kind again (0x57d2ac) */
    CustomAnimationClip(const Name &name) : AnimationClip(name)
    {
        nodeKind = 40;
    }

    virtual ~CustomAnimationClip();          /* FUN_0057def0 */
    virtual int slot9(Object016b85e0 *node); /* derived name: FUN_0057de00 */

    /* +0xa0: not registered: released by the destructor */
    Name namea0; /* derived name */
    u8 unknowna4[0x4];
    /* +0xa8: "AnimationAssociationData" */
    Array01343a80<Ref00503fb0<AnimationAssociationData>> animationAssociationDatas;
    /* +0xc0: "RagdollAssociationData" (its class not modelled) */
    Array01343a80<Ref00503fb0<Object016b9108>> ragdollAssociationDatas;
    /* +0xd8: "PhysicsAssociationData" */
    Array01343a80<Ref00503fb0<PhysicsAssociationData>> physicsAssociationDatas;
    /* +0xf0: "PaAssociationData" (Object016b43d0) */
    Array01343a80<Ref00503fb0<Object016b43d0>> paAssociationDatas;
    /* +0x108: "AnimationExtraTrack" */
    Array01343a80<Ref00503fb0<AnimationExtraTrack>> animationExtraTracks;
    /* +0x120: "AnimationPaInfluence" */
    Array01343a80<Ref00503fb0<AnimationPaInfluence>> animationPaInfluences;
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
