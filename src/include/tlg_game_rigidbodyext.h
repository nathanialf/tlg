/* src/include/tlg_game_rigidbodyext.h: the component classes whose types
 * register as "PhysicsExt", "VolumeExt" and "RigidBodyExt" (game region;
 * docs/TARGETS.md). The class and field names in quotes are the
 * registrations' strings; every other name here is derived. */
#ifndef TLG_GAME_RIGIDBODYEXT_H
#define TLG_GAME_RIGIDBODYEXT_H

#include <stddef.h>

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_object00cef230.h"
#include "tlg_game_node.h"
#include "tlg_game_physicsshape.h"
#include "tlg_math.h"

/* FUN_00ceb0b0 registers it (FUN_00cbb0e0 at 0xcebc99: the name
 * "PhysicsExt", the parent "EntityExt", the size 0x60) with the field
 * records named in quotes below (each of record kind 0, an int); the
 * derived classes put their first fields at +0x5c, in this one's tail
 * padding. Its vtable is 0x16b96c8: slots 5 and 6 are Object01343880's, 7
 * and 8 its own (FUN_00cebe40, FUN_00cebf30). The classes derived from it
 * tail-call its destructor 0xced570 from their own. The destructor is the
 * key function (leaf_00ced570.cpp). Its constructor, inlined in the
 * creators of the derived classes, sets its fields BEFORE the derived
 * class's vptr store (0xceeb1f to 0xceeb4d: the base's pointer and int, the
 * 24 bytes from +0x38 cleared in `vmovdqu [r15+0x38], xmm0; mov qword
 * [r15+0x48], 0`, a run of zero stores made one memset, then 8, -1 and 1
 * from +0x50); a derived constructor that assigns +0x50 to +0x5c again
 * leaves those three dead (0xcd6690: the four ints from a constant in one
 * store). The 16 bytes at +0x38 are the link Base016d2068
 * (tlg_game_base016cbbf8.h) of its class's list: FUN_00ce2500 takes an
 * object of it in only while both are null (0xce2526, 0xce2531) and puts it
 * in the list its +0x50 chooses, the insertion through the link (0xce262f
 * to 0xce2655: the link at +0x38, the head stored as the link less 0x38),
 * out of line for some lists (FUN_013b0db0). */
class PhysicsExt : public Object01343880, public Base016d2068
{
  public:
    /* physicsType from the derived class where it is not 8 (2 from
     * VolumeExt: one 8-byte store of 2 and -1 at 0x7b28a7) */
    PhysicsExt(const Name &name, int physicsType = 8)
        : Object01343880(name), body(0), physicsType(physicsType), phase(-1), active(1)
    {
    }

    virtual ~PhysicsExt();

    /* slot 7, FUN_00cebe40: named as the base's slot is (an override
     * carries the base's name); not traced */
    virtual void FUN_001af750();
    /* slot 8, FUN_00cebf30 (leaf_00cebf30.cpp, an empty body); not traced */
    virtual void slot8();

    /* "active" set and its change marked in bit 0 of `flags` (FUN_00acfd10
     * and FUN_00acfea0 on an OverlapSensorExt, FUN_002c4300, RigidBodyExt's
     * slot 7) */
    void setActive(int value) /* derived name */
    {
        active = value;
        flags |= 1;
    }

    Object00cef230 *body; /* +0x48: null from the constructor; detached by the destructor */
    int physicsType;      /* +0x50: "physicsType" */
    int phase;            /* +0x54: "phase" */
    int active;           /* +0x58: "active" */
};

/* cuts the link from both ends where a component is attached (`mov rcx,
 * [rax+0x20]; test rcx, rcx; je; mov qword [rcx+0x48], 0; mov qword
 * [rax+0x20], 0`) */
inline void Object00cef230::detach()
{
    if (ext20 != 0) {
        ext20->body = 0;
        ext20 = 0;
    }
}

extern bool D_5946608; /* derived name: picks the constructor's targetFilter */

/* derived name: the point (0, 0, 0, 1) the volumes' vectors start from, a
 * constant each unit sees: the copies are integer constants before the
 * unit's vectoriser (`mov eax, 0x3f800000; vmovd` at 0xcd75ee and 0xe8eef7),
 * where float literals load 1 from the pool (`vmovss`) */
static const Float4Data VOLUME_ORIGIN = {0.0f, 0.0f, 0.0f, 1.0f};

/* FUN_00cebf60 registers it (FUN_00cbb0e0 at 0xced3c4: the name
 * "VolumeExt", the parent "PhysicsExt", the size 0xb0) with the field
 * records named in quotes below (selfFilter to nonContactGroup and the
 * three flags of record kind 1, unsigned; "PhysicsShape" a reference, kind
 * 12; the two vectors kind 7). Its vtable is 0x16cb7d0, stored by its
 * complete destructor FUN_013671a0 (the key function, leaf_013671a0.cpp),
 * which releases the two counted references at +0x68 and +0x70, the last
 * first, and tail-calls 0xced570. The classes derived from it tail-call
 * that destructor from their own. */
class VolumeExt : public PhysicsExt
{
  public:
    /* out of line (leaf_013671a0.cpp, the unit of its destructor), so that
     * only the link inlines it into the derived classes' constructors
     * (0x7b2850 and the creators FUN_00cd7490, FUN_00ccafe0, FUN_00e8ed90):
     * physicsType from the derived class (2, 1, 2 and 3: the 8-byte store
     * of it and -1 at +0x50), targetFilter chosen by the flag at 0x5946608
     * (`cmovne`), +0x80 to +0xab (0, 0, 0, 1) twice and three zeros, then
     * selfFilter 2 after them (0xccb193; a derived body that sets it again
     * leaves it dead, 0xcd7648). Its own unit vectorises +0x8c..+0x9b alone
     * (its 16 stores end at +0xa4), the link +0x9c..+0xab: two 16-byte
     * stores of (1, 0, 0, 0) where a unit that sees this body makes one
     * 32-byte store (0xcd762b, 0xcd7633); the executable has no copy of it */
    VolumeExt(const Name &name, int physicsType);

    virtual ~VolumeExt();

    /* the reference to the shape let go (leaf_013671a0.cpp, the class's own
     * unit): only the link puts it in line, so its exchange still reads the
     * pointer in one block with the loop's test when the unit turns its
     * loops (0xcf55fa to 0xcf5622, entered at the exchange) */
    void clearPhysicsShape(); /* derived name */

    /* another shape put in by compare-and-swap, out of line (FUN_00ced6d0,
     * leaf_00ced6d0.cpp): FUN_00e8db10 hands an OverlapSensorExt's one, the
     * constructor 0x7a8b20 a RigidBodyExt's */
    void setPhysicsShape(class PhysicsShape *value); /* derived name */

    /* a change to either sets the root's flag bit 2 (`or byte [r14+0x20],
     * 4` only where the value differs, 0x7b2a4a and 0x7b2a5e; the makers of
     * a volume set them on it from outside: 0xe8dc4f, 0x7a8da3), as the
     * state of tlg_game_object00774560.h does at +0x60 and +0x64 */
    void setSelfFilter(unsigned value) /* derived name */
    {
        if (selfFilter != value) {
            selfFilter = value;
            flags |= 4;
        }
    }

    /* derived name: read by FUN_00766c90 (0x766cca), which sets bit 0 of it (0x766cd6), and by
     * FUN_0079e430 (0x79ec7a) */
    unsigned getTargetFilter() const
    {
        return targetFilter;
    }

    void setTargetFilter(unsigned value) /* derived name */
    {
        if (targetFilter != value) {
            targetFilter = value;
            flags |= 4;
        }
    }

    /* derived name; FUN_007633f0 sets bit 25 of it for two bodies (0x763c3f,
     * 0x763c5f), FUN_00763d70 clears it (0x763ea3, 0x763ec3) */
    unsigned getNonContactGroup() const
    {
        return nonContactGroup;
    }

    /* derived name; the same of the group at +0x64 (Object0077bac0's overrides of slot 6) */
    void setNonContactGroup(unsigned value)
    {
        if (nonContactGroup != value) {
            nonContactGroup = value;
            flags |= 4;
        }
    }

    unsigned selfFilter;   /* +0x5c: "selfFilter" */
    unsigned targetFilter; /* +0x60: "targetFilter"; a change sets flag 4 of `flags` (0x48f788) */
    /* +0x64: "nonContactGroup"; bit 28 is set by FUN_00abb6d0 and cleared
     * by FUN_00abbbe0, each time with flag 4 of `flags` at +0x20 (`and ecx,
     * 0xefffffff; cmp edx, ecx; je` at 0xabbc7a) */
    unsigned nonContactGroup;
    /* +0x68: "PhysicsShape"; emptied by Object016b9a30's slot 7 */
    AtomicRef0045c470<class PhysicsShape> PhysicsShape;
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
    u8 unknown78[0x8];
    Float4 centerOfMass;     /* +0x80: "centerOfMass" */
    Float4 invInertiaTensor; /* +0x90: "invInertiaTensor" */
    unsigned volumeFlags;    /* +0xa0: "volumeFlags" */
    unsigned impulseFlags;   /* +0xa4: "impulseFlags" */
    unsigned userFlags;      /* +0xa8: "userFlags" */
};

/* the class of the type D_5946a58 points to: FUN_00cf2ea0 registers it
 * (FUN_00cbb0e0 at 0xcf52ff: the name "RigidBodyExt", the parent
 * "VolumeExt", the size 0x160), its own field records from +0xac. Its
 * vtable is 0x16b9a30 (config/vtables.derived.base.txt), stored by its
 * creator FUN_00cf2bb0 (`mov edi, 0x160`, the type D_5946a58 left at
 * 0xcf2cb1, the root's constructor 0xcb6310 out of line, the rest in line)
 * and its destructors FUN_013b3380 and FUN_013b3430 (leaf_013b3380.cpp,
 * where the destructor, the key function, emits the vtable) */
class RigidBodyExt : public VolumeExt
{
  public:
    /* out of line with the creator FUN_00cf2bb0, which holds it in line
     * (0xcf2cbd to 0xcf2e5c; leaf_00cf2ea0.cpp, the unit whose VECTOR_W it
     * copies) */
    RigidBodyExt(const Name &name);

    virtual ~RigidBodyExt();
    /* slot 5: 0xcf54b0; not traced */
    virtual int FUN_000058a0(Object016b85e0 *node);
    /* slot 7: 0xcf5530 (it calls PhysicsExt's slot 7 first) */
    virtual void FUN_001af750();
    /* slot 8: 0xcf56b0 */
    virtual void slot8();

    void setUnknownac(int value) /* derived name */
    {
        if (unknownac != value) {
            unknownac = value;
            flags |= 0x10;
        }
    }

    /* a mass that differs by more than 0.0001 is set and marked in bit 1
     * (0x7a8dcb, the constructor 0x7a8b20) */
    void setMass(float value) /* derived name */
    {
        if (fabsf(mass - value) > 0.0001f) {
            mass = value;
            flags |= 2;
        }
    }

    /* the same of the gravity factor and of the angular damping, 0xa0bfb6
     * and 0xa0bff7 (FUN_00a092d0) */
    void setGravityFactor(float value) /* derived name */
    {
        if (fabsf(gravityFactor - value) > 0.0001f) {
            gravityFactor = value;
            flags |= 2;
        }
    }

    void setLinearDamping(float value) /* derived name; 0x7721ae to 0x7721dd in FUN_007720f0 */
    {
        if (fabsf(linearDamping - value) > 0.0001f) {
            linearDamping = value;
            flags |= 2;
        }
    }

    void setAngularDamping(float value) /* derived name */
    {
        if (fabsf(angularDamping - value) > 0.0001f) {
            angularDamping = value;
            flags |= 2;
        }
    }

    /* derived names: the same of the greatest angular velocity (0x72e458 to 0x72e483 in FUN_0072d3d0),
     * and the inverse inertia set and marked where x, y or z differs by 0.0001 or more (0x72e487 to
     * 0x72e524) */
    void setMaxAngularVelocity(float value)
    {
        if (fabsf(maxAngularVelocity - value) > 0.0001f) {
            maxAngularVelocity = value;
            flags |= 2;
        }
    }

    void setInverseInertia(const Float4A &value)
    {
        if (distance(inverseInertia.x, value.x) >= 0.0001f ||
            distance(inverseInertia.y, value.y) >= 0.0001f ||
            distance(inverseInertia.z, value.z) >= 0.0001f) {
            inverseInertia = value;
            flags |= 2;
        }
    }

    /* derived name: the magnitude of a difference, as PhysicsShape's */
    static float distance(float a, float b)
    {
        const float d = a - b;
        return d > 0.0f ? d : -d;
    }

    /* derived name: the velocity of a point the body carries: its own and what its turning adds at that
     * point, about the node's place, or this vector's zeros without a node (0x722428 to 0x7224ec in
     * FUN_007204d0, 0x750254 to 0x750332 in FUN_00742080, both in line by the link: the zeros are leaf_00cf2ea0.cpp's VECTOR_W, 0x5946aa0;
     * the executable keeps no copy) */
    Float4 velocityAt(const Float4 &point) const;

    /* +0xac: a field record with no name (an int); a change sets flag 0x10
     * of `flags` (0x48f771, 0xac50c0); slot 7 hands the node's components
     * whether it is set */
    int unknownac;
    int simulation;             /* +0xb0: "simulation" */
    int useBodyQuality;         /* +0xb4: "useBodyQuality" */
    float mass;                 /* +0xb8: "mass" */
    float gravityFactor;        /* +0xbc: "gravityFactor"; a change sets flag 2 of `flags` */
    float linearDamping;        /* +0xc0: "linearDamping" */
    float angularDamping;       /* +0xc4: "angularDamping" */
    float maxLinearVelocity;    /* +0xc8: "maxLinearVelocity" */
    float maxAngularVelocity;   /* +0xcc: "maxAngularVelocity" */
    Float4A inverseInertia;     /* +0xd0: "inverseInertia" */
    Float4 inverseInertiaRatio; /* +0xe0: "inverseInertiaRatio" */
    float restitution;          /* +0xf0: "restitution" */
    float friction;             /* +0xf4: "friction" */
    float dynfric_coeff;        /* +0xf8: "dynfric_coeff" */
    /* +0x100: "PhysicsMaterial", a counted reference, released by the
     * destructor (the pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the
     * count dropped) */
    Ref00503fb0<Object016b9108> PhysicsMaterial;
    Float4A
        originalPosition; /* +0x110: "originalPosition": the node's position, copied by slot 7 */
    Float4A
        originalRotation;    /* +0x120: "originalRotation": the node's rotation, copied by slot 7 */
    Float4A velocity;        /* +0x130: "velocity" */
    Float4A angularVelocity; /* +0x140: "angularVelocity" */
    int isSleeping;          /* +0x150: "isSleeping" */
    unsigned errorResetCount; /* +0x154: "errorResetCount" */
};

/* FUN_00cd7680 registers it (FUN_00cbb0e0 at 0xcd7d2a: the name
 * "OverlapSensorExt", the parent "VolumeExt", the size 0xb0, the type at
 * D_5945fa0; its creator FUN_00cd7490, 0xcd7cd8) with the field record
 * "sensorFlags" at +0xac. Its vtable is 0x16d1cf8; its destructor the
 * empty one folded at 0x13cbb10 (leaf_013cbb10.cpp). */
class OverlapSensorExt : public VolumeExt
{
  public:
    /* inlined into the creator: physicsType 1, then after the vptr store
     * sensorFlags 7 (0xcd763e) and selfFilter 0x12 (0xcd7648) */
    OverlapSensorExt(const Name &name) : VolumeExt(name, 1), sensorFlags(7)
    {
        selfFilter = 0x12;
    }

    virtual ~OverlapSensorExt();

    unsigned sensorFlags; /* +0xac: "sensorFlags" */
};

/* FUN_00ccb200 registers it (FUN_00cbb0e0 at 0xccb939: the name
 * "CharacterProxyExt", the parent "VolumeExt", the size 0xf0, the type at
 * D_5945c00; its creator FUN_00ccafe0, 0xccb8ea) with the field records
 * "velocity" at +0xb0, "angularVelocity" +0xc0 and "mass" +0xd0. Its vtable
 * is 0x16d1930; its destructor the empty one folded at 0x13cbb10. */
class CharacterProxyExt : public VolumeExt
{
  public:
    /* inlined into the creator: physicsType 2; after the vptr store the
     * two vectors from one 32-byte constant (0x14e8440), mass 1 and the
     * ints at +0xd4, +0xdc and +0xe0 cleared (+0xd8 and +0xe4 on are not
     * stored) */
    CharacterProxyExt(const Name &name)
        : VolumeExt(name, 2), velocity(VOLUME_ORIGIN), angularVelocity(VOLUME_ORIGIN), mass(1.0f),
          unknownd4(0), unknowndc(0), unknowne0(0)
    {
    }

    virtual ~CharacterProxyExt();

    Float4A velocity;        /* +0xb0: "velocity" */
    Float4A angularVelocity; /* +0xc0: "angularVelocity" */
    float mass;              /* +0xd0: "mass" */
    int unknownd4;           /* +0xd4 */
    u8 unknownd8[0x4];
    int unknowndc; /* +0xdc */
    int unknowne0; /* +0xe0, the last member: a derived class's +0xe8 is in the tail padding (0xf0 is the size) */
};

/* the class of the type D_5a8d750 points to: FUN_00e8efc0 registers it
 * (FUN_00cbb0e0 at 0xe90187: the name "CharacterBodyExt", the parent
 * "VolumeExt", the size 0xf0; its creator FUN_00e8ed90, 0xe90138) with the
 * field records named in quotes below. Its vtable is 0x16be190; its
 * destructor the empty one folded at 0x13cbb10. */
class CharacterBodyExt : public VolumeExt
{
  public:
    /* inlined into the creator: physicsType 3; after the vptr store the
     * two vectors from one 32-byte constant (0x14e8f00), +0xd0 to +0xdf
     * from a 16-byte one (0x15487c0: 100, 0, 0, 1), then 60, 1000, and
     * 10 with 0.1 in one 8-byte store. The vectors are copies (integer
     * lanes), the floats after them literals: the two runs are vectorised
     * apart, 32 bytes and 16 (0xe8ef5f, 0xe8ef67) */
    CharacterBodyExt(const Name &name)
        : VolumeExt(name, 3), velocity(VOLUME_ORIGIN), angularVelocity(VOLUME_ORIGIN), mass(100.0f),
          dynamicFriction(0.0f), staticFriction(0.0f), restitution(1.0f), maxSlope(60.0f),
          maxForce(1000.0f), maxSpeed(10.0f), supportDistance(0.1f)
    {
    }

    virtual ~CharacterBodyExt();

    Float4A velocity;        /* +0xb0: "velocity" */
    Float4A angularVelocity; /* +0xc0: "angularVelocity" */
    float mass;              /* +0xd0: "mass" */
    float dynamicFriction;   /* +0xd4: "dynamicFriction" */
    float staticFriction;    /* +0xd8: "staticFriction" */
    float restitution;       /* +0xdc: "restitution" */
    float maxSlope;          /* +0xe0: "maxSlope" */
    float maxForce;          /* +0xe4: "maxForce" */
    float maxSpeed;          /* +0xe8: "maxSpeed" */
    float supportDistance;   /* +0xec: "supportDistance" */
};

static_assert(offsetof(CharacterBodyExt, velocity) == 0xb0 &&
                  offsetof(CharacterBodyExt, mass) == 0xd0 &&
                  offsetof(CharacterBodyExt, supportDistance) == 0xec &&
                  sizeof(CharacterBodyExt) == 0xf0 &&
                  offsetof(OverlapSensorExt, sensorFlags) == 0xac &&
                  sizeof(OverlapSensorExt) == 0xb0 && offsetof(CharacterProxyExt, mass) == 0xd0 &&
                  offsetof(CharacterProxyExt, unknowne0) == 0xe0 &&
                  sizeof(CharacterProxyExt) == 0xf0,
              "CharacterBodyExt");

static_assert(offsetof(PhysicsExt, body) == 0x48 && offsetof(PhysicsExt, physicsType) == 0x50 &&
                  offsetof(PhysicsExt, active) == 0x58 && sizeof(PhysicsExt) == 0x60 &&
                  offsetof(Object00cef230, unknown30) == 0x30 && sizeof(Object00cef230) == 0x38 &&
                  offsetof(VolumeExt, selfFilter) == 0x5c &&
                  offsetof(VolumeExt, nonContactGroup) == 0x64 &&
                  offsetof(VolumeExt, PhysicsShape) == 0x68 &&
                  offsetof(VolumeExt, centerOfMass) == 0x80 &&
                  offsetof(VolumeExt, volumeFlags) == 0xa0 &&
                  offsetof(VolumeExt, userFlags) == 0xa8 && sizeof(VolumeExt) == 0xb0 &&
                  offsetof(RigidBodyExt, unknownac) == 0xac &&
                  offsetof(RigidBodyExt, PhysicsMaterial) == 0x100 &&
                  offsetof(RigidBodyExt, errorResetCount) == 0x154 && sizeof(RigidBodyExt) == 0x160,
              "RigidBodyExt");

#endif
