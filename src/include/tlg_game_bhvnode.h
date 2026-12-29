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
#include "tlg_game_object016b3d68.h"
#include "tlg_game_object016b7a40.h"
#include "tlg_game_object016b43d0.h"
#include "tlg_game_object016b7c98.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_readlock.h"
#include "tlg_math.h"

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
          durFrames(0), speed(1.0f), rootIndex(0), lock()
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

    /* the data bind (leaf_00be0150.cpp): a function of the class's own file,
     * which the link takes in line (FUN_0057d360: the bind read at 0x57d473
     * is joined to the exchange loop's own read only there, 0x57d48e, after
     * the unit's loops were rotated) */
    Object016c7fb0 *getDataBind() const; /* derived name */

    /* the count at +0x8c of the data bind held, 0 for none: both slot 9s
     * begin with it (0xbe0c54 to 0xbe0c6c, 0x57de11 to 0x57de2f) */
    int dataBindUses() const /* derived name */
    {
        const Object016c7fb0 *bound = dataBind.get();
        return bound ? bound->unknown8c : 0;
    }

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

/* derived name: what a sensor's shape is set from (FUN_0075ee90,
 * leaf_0075f0b0.cpp): the four fields an association registers at +0x1d0,
 * +0x1e0, +0x1f0 and +0x1f4 as "FrontSensor_Rotation",
 * "FrontSensor_Translation", "FrontSensor_halfHeight" and
 * "FrontSensor_Radius". The field names are the registered names behind the
 * prefix; that the developers held the four as one record is inferred from
 * the one address FUN_00719c40 hands on (0x71b7ca to 0x71b7fd) */
struct Source0075ee90 {     /* derived name */
    Float4Data Rotation;    /* +0x0 */
    Float4Data Translation; /* +0x10: scaled by the first factor, its w as it is */
    float halfHeight;       /* +0x20: scaled by the third factor */
    float Radius;           /* +0x24: scaled by the second factor */
};

/* the registered "AnimationAssociationData" (FUN_00ad9d20, 0xae5919; 0x210):
 * a clip's association, its proxy state read for the demo test
 * (FUN_002dbfe0: 36 to 38) */
class AnimationAssociationData : public Object016b9108
{
  public:
    Name controlMode; /* +0x24: "ControlMode" */
    int proxyState;   /* +0x28: "ProxyState" */
    /* +0x2c: "DynamicsTransitTime"; below zero FUN_0057ff30 takes its node's own */
    float dynamicsTransitTime;
    /* +0x30, +0x40, +0x44: the ray that looks for the ground (registered names): what it is moved by
     * (0x71cb4d, 0x71cbbd), its start and its end; FUN_00719c40 takes the character's own where the
     * last two are below zero (0x71c72d to 0x71c743, 0x71c865) */
    Float4A GroundDetectRayOffsetMs;
    float GroundDetectRayStartOffset;
    float GroundDetectRayEndOffset;
    /* +0x48: how far the stick is moved before its direction counts (FUN_007525d0) */
    float YawRotationValidThreshold;
    u8 unknown4c[0x1d0 - 0x4c];
    Source0075ee90 FrontSensor; /* +0x1d0: "FrontSensor_..." (above); derived name */
    u8 unknown1f8[0x200 - 0x1f8];
    /* +0x200: "ColliderRigidBodyShapeInterpolateTime" (registered); the character's default where it is
     * below zero (0x71c780 to 0x71c794) */
    float ColliderRigidBodyShapeInterpolateTime;
    u8 unknown204[0x210 - 0x204];
};

/* the registered "PhysicsAssociationData" (FUN_005ccd60, 0x5d05f7; 0x30
 * bytes) with its three registered fields: FUN_0072bd40 tests bit 0 of the
 * flag, FUN_0072d250 looks for the list named ImpactParamName. INFERRED: the
 * flag's type, from its width */
class PhysicsAssociationData : public Object016b9108
{
  public:
    int Flag;              /* +0x24 */
    Name ImpactParamName;  /* +0x28 */
    Name ImpulseParamName; /* +0x2c */
};

/* the registered "AnimationExtraTrack" (0x5d8a5a; 0xd8): what a custom clip's
 * last array but one holds; not traced */

class AnimationExtraTrack : public Object016b9108
{
    u8 unknown24[0xd8 - 0x24];
};

/* derived names: the typed layer (tlg_game_array01343a80.h's
 * RefArray0134f620) over an array of a class's own references: the emptying
 * and the append are members the callers call (FUN_0057e570 at 0x57d6b1 and
 * 0x57dde5, FUN_0057e770 at 0x57d81d), the destructor is the array's own, in
 * line in the holder's (0x57dfda to 0x57e0cb), where RefArray0134f620's is the
 * shared 0x134f620 */
template <class T> class RefArray0057e570 : public Array01343a80<Ref00503fb0<T>> /* derived name */
{
  public:
    void clear();
    void push(const Ref00503fb0<T> &value);
};

template <class T> void RefArray0057e570<T>::clear()
{
    for (unsigned i = 0; i < this->count; ++i)
        this->data[i].~Ref00503fb0<T>();
    this->count = 0;
    if (this->capacity != 0) {
        this->capacity = 0;
        this->data = static_cast<Ref00503fb0<T> *>(reallocateBlock(
            this->data, 0, alignof(Ref00503fb0<T>), D_5943280[this->allocator].get()));
    }
}

/* never in line (D106), as RefArray0134f620's push: the base's one instance is
 * called from its one site (0x57d81d), where a local function is inlined at
 * its last call, and no copy of its body stands in that caller; without
 * the mark this build puts it in line there (FUN_0057d360 at 2,765 bytes for
 * the base's 2,587) */
template <class T> NOINLINE void RefArray0057e570<T>::push(const Ref00503fb0<T> &value)
{
    unsigned index = this->count++;
    if (this->count > this->capacity)
        this->grow(this->count);
    new (&this->data[index]) Ref00503fb0<T>(value);
}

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

    virtual ~CustomAnimationClip(); /* FUN_0057def0 */
    /* slot 7, FUN_0057d340 (its pointer at 0x16ab7a0): AnimationClip's, then
     * the attributes of the data bind it found taken in (FUN_0057d360) */
    virtual void slot7(); /* derived name */
    /* slot 8, FUN_0057dd80 (its pointer at 0x16ab7a8): the name at +0xa0 and
     * the influences emptied, then AnimationClip's */
    virtual void slot8();                    /* derived name */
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
    /* +0x120: "AnimationPaInfluence" (Object016b3d68: its type at 0x582e848,
     * registered at 0x5d90bd) */
    RefArray0057e570<Object016b3d68> animationPaInfluences;
};

/* the clip's markers and influences filled from its data bind, then each
 * marker placed on the bound animation's frames (leaf_0057d360.cpp) */
void FUN_0057d360(CustomAnimationClip *self); /* derived name */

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

/* "AnimationStateLink" (FUN_00bf5f90, 0xbf7928; 0x70 bytes, parent
 * Object): the links an AnimationState holds at +0x28. Its fields are not
 * traced. */
class AnimationStateLink : public Object016b9108
{
};

/* "AnimationState": the class whose vtable is at 0x16b7d50
 * (config/vtables.derived.base.txt, stored by its creator FUN_00bf1b20 and
 * its destructor FUN_00bf57d0, leaf_00bf57d0.cpp); AnimationStateMachine
 * holds an array of them (tlg_game_object016b7dd0.h). Every array is a
 * locked one (the lock word at +0x14 of each cleared by the creator: 0xbf1c6e
 * for +0x28, 0xbf1d5f for +0xc8). The reference at +0x58 is emptied by
 * compare-and-swap in the destructor's body (0xbf5977) and in reset(), and
 * read plainly where a state's node is looked at (0x3d8b2b). */
class AnimationState : public BhvNode
{
  public:
    /* inlined in the creator FUN_00bf1b20 (0xbf1c28 to 0xbf1df2): the
     * base's members, the arrays and references empty and the eight words
     * from +0x68 zero, then in the body the kind (36), the transition time
     * (0.0) and the distance (1.0) */
    AnimationState(const Name &name)
        : BhvNode(name), linMotion(0), ignoreLinMotion(0), rotMotion(0), ignoreRotMotion(0),
          conditionOp(0), motionOp(0), ratioOp(0), flags(0)
    {
        nodeKind = 36;
        transitionTime = 0.0f;
        distance = 1.0f;
    }

    virtual ~AnimationState();

    /* every array emptied with its block kept and every reference emptied
     * by compare-and-swap, in the order of the fields (FUN_00bf8e10 on each
     * state of the machine's array) */
    void reset() /* derived name */
    {
        links.removeAll();
        conditions.removeAll();
        node.clear();
        ratiosOverride.clear();
        blendOpOverride.clear();
        nodes98.removeAll();
        inputs.removeAll();
        plugsC8.removeAll();
        plugsE0.removeAll();
        userData.removeAll();
    }

    Array01343a80<Ref00503fb0<AnimationStateLink>>
        links; /* +0x28: "AnimationStateLink"; derived name */
    Array01343a80<Ref00503fb0<Object016b9108>>
        conditions;            /* +0x40: "AnimationCondNode"; derived name */
    Ref00503fb0<BhvNode> node; /* +0x58: "BhvNode", what the state plays; derived name */
    float transitionTime;      /* +0x60 */
    float distance;            /* +0x64 */
    int linMotion;             /* +0x68 (record kind 0) */
    int ignoreLinMotion;       /* +0x6c (record kind 0) */
    int rotMotion;             /* +0x70 (record kind 0) */
    int ignoreRotMotion;       /* +0x74 (record kind 0) */
    int conditionOp;           /* +0x78 (record kind 0) */
    int motionOp;              /* +0x7c (record kind 0) */
    int ratioOp;               /* +0x80 (record kind 0) */
    u32 flags;                 /* +0x84 */
    /* +0x88: "AnimationRatiosOverride"; derived name */
    AtomicRef0045c470<Object016b9108> ratiosOverride;
    /* +0x90: "AnimationBlendOpOverride"; derived name */
    AtomicRef0045c470<Object016b9108> blendOpOverride;
    Array01343a80<Ref00503fb0<Object016b9108>> nodes98; /* +0x98: "BhvNode"; derived name */
    Array01343a80<Ref00503fb0<Object016b9108>> inputs;  /* +0xb0: "AnimationInput"; derived name */
    Array01343a80<Ref00503fb0<Object016b9108>> plugsC8; /* +0xc8: "FlowPlug"; derived name */
    Array01343a80<Ref00503fb0<Object016b9108>> plugsE0; /* +0xe0: "FlowPlug"; derived name */
    Array01343a80<Name> userData;                       /* +0xf8 */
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
