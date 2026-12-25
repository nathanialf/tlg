/* Library-region objects of unknown class, each reached by two matched
 * accessors of one field, the pair shown by a caller that uses both on the
 * same object. derived names throughout. */
#ifndef TLG_LIB_UNKNOWN_H
#define TLG_LIB_UNKNOWN_H

#include "tlg_hk_reflect.h"
#include "tlg_hk_thread.h"
#include "tlg_sce_fios.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* FUN_00180f50 reads +0x10 through FUN_00004580 and, when it differs from
 * the value it computed, writes it through FUN_00004590. */
struct Value10Owner {
    u8 unknown0[0x10];
    s32 value;
};

/* FUN_0000b660 and FUN_0000b670 sit in adjacent vtable slots (0x168d600,
 * 0x168d608): a setter and a getter of the int at +0x40. FUN_00061f40
 * compares the value against 1. */
struct Mode40Owner {
    u8 unknown0[0x40];
    s32 mode;
};

/* FUN_0003d7d0 reads +8 through FUN_00010650 and +0xc through FUN_00034840
 * on the same object (its own +0x18) and sign-extends the first.
 * FUN_00161cc0 reads the byte at +2 (FUN_000348c0), +8, +0xc and the byte
 * at +5 (FUN_00034890) of one object. The functions at 0x2b010 to 0x2b120
 * walk `count` 32-byte entries from +0x40 (floats at +0xc and +0x1c of
 * each); FUN_0002b0b0 sets the byte at +5 to 3, FUN_00072dc0 then clears
 * the pointer at +0x38 through FUN_00034950, and FUN_0002b180 adds into the
 * object it points to. The forwarders at 0x34810 to 0x34970 call the
 * 0x2b0xx functions from another file. */
/* What the record's pointer at +0x38 points at (derived names): FUN_0002b180
 * adds a velocity scaled by the half at +0x20 into the vector at +0x40. */
struct Pair08Target /* derived name */
{
    u8 unknown0[0x20];
    hkHalf scale; /* derived name */
    u8 unknown22[6];
    /* Where the record that points here was last written: its block and
     * its byte offset in it (slot 19 of the world's object at +0x380,
     * 0x3337b). derived names. */
    const struct hkBlockStreamBlock *recordBlock;
    u16 recordOffset;
    u8 unknown32[0xe];
    Vec4 sum; /* derived name */
};

struct Pair08Owner {
    /* Bit 3 cleared and bit 5 set by FUN_0002b0c0. derived name. */
    u8 flags0;
    u8 flags; /* bit 2 set and cleared by FUN_0002b390; derived name */
    u8 count;
    u8 type; /* indexes the tail sizes at 0x14b8690 (FUN_0002af30); derived name */
    u8 unknown4;
    u8 state;
    u8 unknown6[2];
    s32 first;
    s32 second;
    /* FUN_0002b0c0 sets the mode at +0x1d, 0xff at +0x1c and a float at
     * +0x18, and bit 5 of flags0 for modes 2 and 3 when both ints at +0x10
     * and +0x14 are nonzero. derived names. */
    s32 value10;
    s32 value14;
    float value18;
    u8 value1c;
    u8 mode;
    u8 unknown1e[2];
    /* The direction the entries' rows act along (FUN_00031740 projects the
     * motions' linear velocities on it). derived name. */
    Vec4 direction;
    u8 unknown30[8];
    Pair08Target *target;
};

/* One of the 32-byte entries after the owner's 0x40 bytes: two vectors,
 * each with a value in its w (valueA and valueB below). FUN_0002b0f0 scales
 * valueA of each, FUN_0002b120 valueB where it is positive; FUN_0002b010
 * and FUN_0002b030 return their addresses by index. FUN_0002b620 takes
 * valueB from the whole second vector (its loop's address is the vector's,
 * +0x50, with the lane at +0xc). */
struct Pair08Entry {
    Vec4 vectorA; /* derived name; valueA in its w */
    Vec4 vectorB; /* derived name; valueB in its w */
};

/* What a record of type 3 or 4 carries after its entries, 144 bytes
 * (FUN_0002af30 skips them): three rows of three vectors 48 bytes apart,
 * the first two of each with a value in their w that FUN_0002b040 scales,
 * the first factor taking the second vector's of rows 0 and 1 and the
 * first's of row 2. derived names. */
struct Pair08Extra /* derived name */
{
    struct Row {
        Vec4 vectorA; /* derived name */
        Vec4 vectorB; /* derived name */
        Vec4 vectorC; /* derived name */
    };

    Row rows[3]; /* derived name */
};

float *FUN_0002b010(Pair08Owner *self, int index);                /* derived name */
float *FUN_0002b030(Pair08Owner *self, int index);                /* derived name */
void FUN_0002b040(Pair08Owner *self, float scaleA, float scaleB); /* derived name */
void FUN_0002b0b0(Pair08Owner *self);                             /* derived name */
void FUN_0002b0c0(Pair08Owner *self, int mode, float value);      /* derived name */
/* The same through a forward of its own (0x34970; the character proxy's
 * contact, 0x1773dc). derived name. */
void FUN_00034970(Pair08Owner *self, int mode, float value); /* derived name */
void FUN_0002b0f0(Pair08Owner *self, float scale);           /* derived name */
void FUN_0002b120(Pair08Owner *self, float scale);           /* derived name */
/* Out-of-line forwarders to the two scales (0x34900, 0x34910). derived
 * names. */
void FUN_00034900(Pair08Owner *self, float scale); /* derived name */
void FUN_00034910(Pair08Owner *self, float scale); /* derived name */
/* Out-of-line forwarders to the state's set (0x34930) and the target's
 * store (0x34950). derived names. */
void FUN_00034930(Pair08Owner *self);                       /* derived name */
void FUN_00034950(Pair08Owner *self, Pair08Target *target); /* derived name */

/* A modifier as the cache callbacks reach it (derived names): slot 5
 * takes the thread's context, the shared data, the two bodies, the cache
 * and an int. */
class CacheModifier0017a000 /* derived name */
{
  public:
    virtual void unknownVirtual0();
    virtual void unknownVirtual1();
    /* Slot 2: a bit for each callback the modifier takes part in, the
     * index of its set in the manager (0x66650). derived name. */
    virtual u32 unknownVirtual2();
    virtual void unknownVirtual3();
    virtual void unknownVirtual4();
    virtual void unknownVirtual5(const void *threadContext, const void *sharedData,
                                 const void *bodyA, const void *bodyB,
                                 hknpManifoldCollisionCache *cache, int value) const;
    virtual void unknownVirtual6();
    virtual void unknownVirtual7();
    virtual void unknownVirtual8();
    /* Slot 9: a motion's gravity's change over the step, by its id, given
     * to the modifiers of set 5 to change (the solver's velocities,
     * 0xcd738). derived name. */
    virtual void unknownVirtual9(const hknpWorldContextPool::Context *threadContext, int motionId,
                                 Vec4 *velocityChange);
};

/* Slot 5 of every modifier whose mask meets the cache's, when any does: a
 * set whose masks meet the cache's has at least one modifier. Inline in
 * the collision detectors' slot 3 (0x72d30) and out of line as 0x17a000.
 * derived name. */
inline void fireCacheModifiers(hknpManifoldCollisionCache *cache, /* derived name */
                               const hknpWorldContextPool::Context *threadContext,
                               const void *sharedData, const void *bodyA, const void *bodyB,
                               int value)
{
    const u32 enabled = cache->enabledModifiers;
    const hknpModifierManager::ModifierSet *modifiers =
        &threadContext->modifierManager->modifierSets[0];
    if (modifiers->enabledModifiers & enabled) {
        int i = 0;
        do {
            if (modifiers->entries[i].mask & enabled) {
                modifiers->entries[i].modifier->unknownVirtual5(threadContext, sharedData, bodyA,
                                                                bodyB, cache, value);
            }
        } while (++i < modifiers->numModifiers);
    }
}

void FUN_0017a000(hknpManifoldCollisionCache *cache,
                  const hknpWorldContextPool::Context *threadContext, const void *sharedData,
                  const void *bodyA, const void *bodyB, int value); /* derived name */

/* A motion's velocities as the solver keeps them, 32 bytes (derived names):
 * the world's arrays at +0x4d0 and +0x4e0 hold one per active motion. The
 * linear velocity's three lanes, the angular one's x in the w, its y and z,
 * then the inverse inertia's four halves (0xcd79d to 0xcd7cd); zeroed as
 * two vectors (0xcf1e8). */
struct SolverVelocity000cf140 /* derived name */
{
    /* The angular velocity's three lanes from +0xc, w zero: an unaligned
     * load of four floats, the fourth blended out (0x1484b7). derived
     * name. */
    Vec4 getAngular() const
    {
        const float *angularXYZ = reinterpret_cast<const float *>(this) + 3;
        return _mm_blend_ps(
            _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i *>(angularXYZ))),
            _mm_setzero_ps(), 8);
    }

    /* The inverse inertia's four halves as floats, from the second
     * vector's upper words unpacked over zero (0x148604). derived name. */
    Vec4 getInverseInertia() const
    {
        return _mm_castsi128_ps(_mm_unpackhi_epi16(_mm_setzero_si128(), _mm_castps_si128(angular)));
    }

    Vec4 linear;

    union {
        Vec4 angular;

        struct {
            float angularYZ[2];
            hkHalf inverseInertia[4];
        };
    };
};

/* The velocity sums the solver gathers beside them, 32 bytes (derived
 * names): zeroed, then the motion's id, its motion properties' id and its
 * scaled rotation limit at the end of the second vector (0xcd7e1 to
 * 0xcd825). */
struct SolverSumVelocity000cf140 /* derived name */
{
    /* The angular sum's three lanes from +0xc, w zero (0x1484ac), and
     * stored back as three floats over the linear one's w and the two
     * after (0x1485e3, 0x1485e8). derived names. */
    Vec4 getAngular() const
    {
        const float *angularXYZ = reinterpret_cast<const float *>(this) + 3;
        return _mm_blend_ps(
            _mm_castsi128_ps(_mm_lddqu_si128(reinterpret_cast<const __m128i *>(angularXYZ))),
            _mm_setzero_ps(), 8);
    }

    void setAngular(const Vec4 &v)
    {
        float *angularXYZ = reinterpret_cast<float *>(this) + 3;
        _mm_storel_pd(reinterpret_cast<double *>(angularXYZ), _mm_castps_pd(v));
        *reinterpret_cast<int *>(angularXYZ + 2) = _mm_extract_ps(v, 2);
    }

    Vec4 linear;

    union {
        Vec4 angular;

        struct {
            float angularYZ[2];
            int motionId;
            u16 motionPropertiesId;
            hkHalf maxRotationPerStep;
        };
    };
};

/* The solve's step of the motions' velocities (0x148400; the solve at
 * 0x3fe84 and 0x19908c): each motion's change of velocity since the sums
 * reduced by its properties' stabilization (unless it passes their speed
 * threshold) and clamped to their largest speeds, the sums moved by the
 * changes over the step's time, the gravity of the step added for a motion
 * with a mass, the modifiers of set 5 its properties enable told of it, and
 * the velocities set to the change past the new sums with the gravity.
 * derived name. */
void FUN_00148400(const hknpWorldContextPool::Context *threadContext, const hknpSolverStep &step,
                  SolverVelocity000cf140 *velocities, SolverSumVelocity000cf140 *sums,
                  int numMotions, const hknpSolverInfo &solverInfo,
                  const hknpMotionProperties *properties);

/* The solve's last sub-integration of the motions' velocities (0x148720;
 * the solve at 0x3ffea and 0x199159), over the ranges of a stage: with the
 * record at +0x220 of the context, its data, the first motion and its
 * count when the world's flag at +0x4f0 is set, else nulls and zeros.
 * derived name. */
void FUN_00148720(const hknpSolverStep &step, SolverVelocity000cf140 *velocities,
                  SolverSumVelocity000cf140 *sums, int numMotions, const void *argument5,
                  const void *argument6, const hknpMotionProperties *properties,
                  const SolverStages0018ef40 *stages,
                  const hknpWorldContextPool::Context *threadContext, void *argument10,
                  void *recordData, int firstMotion, int recordCount);

/* The velocities of the motions from the second id on (0xcd5f0; the
 * solver's 0xcf21e and the solve task's 0x16e33d). derived name. */
void FUN_000cd5f0(const hknpWorldContextPool::Context *threadContext, const hknpWorld *world,
                  const u32 *motionIds, int numMotionIds, SolverVelocity000cf140 *velocitiesOut,
                  SolverSumVelocity000cf140 *sumsOut);

/* The collision detector of vtable 0x169b220 (address point 0x169b230,
 * 16 bytes, no type info; built in place at +0x98 of the default modifier
 * set, 0x49e6c, its int at +0xa0 zero; derived names): slots 0 and 2 are
 * the shared empty 0x3b640, slot 1 the 16-byte delete 0x13e50. Slot 3
 * (0x72d30) passes a cache of three quads or more to the callback, slot 5,
 * of every modifier of the shared data's list (+0x38) whose mask meets the
 * cache's; slot 4 (0x72dc0) first lets the cache's solver record go
 * (0x34930), unbinds its target and clears the cache's reference. The
 * fourth and fifth arguments are not read. */
class CollisionDetector169b230 /* derived name */
{
  public:
    virtual ~CollisionDetector169b230();
    virtual void unknownVirtual2();
    virtual void FUN_00072d30(const hknpWorldContextPool::Context *threadContext,
                              const void *sharedData, hknpManifoldCollisionCache *cache,
                              const void *argument4, const void *argument5, const void *bodyA,
                              const void *bodyB, int value); /* derived names */
    virtual void FUN_00072dc0(const hknpWorldContextPool::Context *threadContext,
                              const void *sharedData, hknpManifoldCollisionCache *cache,
                              const void *argument4, const void *argument5, const void *bodyA,
                              const void *bodyB, int value); /* derived names */

    int unknown8;
};

/* A new manifold's points (derived names): their count at +0 and their
 * positions from +0x40 (hknpSurfaceVelocityModifier's slot 7, 0x16d22a,
 * averages them). */
/* A manifold's first 0x80 bytes (derived names): the manifold status
 * event carries a copy of them, assigned member by member, the vectors one
 * at a time and the two ints before the first as one word (0x154a60: `mov
 * rax, [r9]`, the eight bytes before the normal not copied). */
struct hknpManifoldBase /* derived name */
{
    int numPoints; /* derived name */
    /* The manifold's smallest distance, below zero once the shapes
     * overlap (the trigger modifier's slot 4, 0x162175). derived name. */
    float minDistance;
    /* The contact normal (the surface velocity modifier's slot 7 hands it
     * to each surface velocity, 0x16d29c). derived name. */
    hkVector4 normal;
    hkVector4 unknown20;
    /* Each point's distance, a lane each (0x156e90). derived name. */
    float distances[4];
    hkVector4 positions[4]; /* derived name */
};

struct hknpManifold : public hknpManifoldBase /* derived name */
{
    /* Every quad cleared from the constants' zero, then the two flags at
     * +0x92 and +0x93 set, both shape keys invalid and the mass scales one
     * (inline in the character proxy's contact, 0x1771e0: the clears the
     * contact's values overwrite whole are gone). derived name. */
    void init()
    {
        hkString::memSet16(this, &D_14b2060[2], sizeof(*this) / 16);
        flag92 = 1;
        flag93 = 1;
        shapeKeyA = 0xffffffff;
        shapeKeyB = 0xffffffff;
        massScaleA = D_14b2060[3];
        massScaleB = D_14b2060[3];
    }

    u8 unknown80[0x10];
    /* Set by the trigger modifier's slot 4 (0x162270) once it has looked
     * at the manifold. derived name. */
    u8 byte90;
    u8 unknown91;
    u8 flag92; /* derived name */
    /* Set for a manifold the status event reports as status 1, else 2
     * (0x154a60). derived name. */
    u8 flag93;
    /* Nonzero for a manifold the triangle welding looks at (0x69cb7).
     * derived name. */
    int weldingType;
    const struct hknpMaterial *material;        /* derived name (0x1771e0 sets it) */
    u32 shapeKeyA;                              /* derived name */
    u32 shapeKeyB;                              /* derived name */
    hknpManifoldCollisionCache *collisionCache; /* derived name */
    u8 unknownB0[0x30];
    /* The bodies' mass scales, each broadcast (the mass changer's slot 4,
     * 0x69450, writes them). derived names. */
    Vec4 massScaleA;
    Vec4 massScaleB;
};

/* A surface velocity modifier (derived name; vtable 0x16a5600, its row in
 * config/vtables.derived.base.txt; constructor 0x16d1f0): built by the world
 * at +0x68 of its modifier set. Of the modifier interface's callbacks it
 * implements only slot 7 (mask bit 3). */
class hknpSurfaceVelocityModifier /* derived name */
{
  public:
    hknpSurfaceVelocityModifier();
    virtual ~hknpSurfaceVelocityModifier();

    /* Slot 7 (0x16d200): the manifold's points averaged, each body's
     * material asked for its surface velocity there, and the first body's
     * minus the second's applied to the contact jacobian. derived name. */
    void FUN_0016d200(const void *threadContext, const hknpSolverInfo *solverInfo,
                      const hknpCdBody &cdBodyA, const hknpCdBody &cdBodyB,
                      hknpManifoldCollisionCache *cache, const hknpManifold *manifold,
                      Pair08Owner *jacobian, int jacobianIndex);
};

/* The welding of a mesh's triangles (derived name, from its timer
 * "TtTriangleWelding"; vtable 0x169a910, address point 0x169a920, no type
 * info, built by the world's constructor 0x48b20 with two others of the
 * same shape at 0x169a940 and 0x169a970): slot 0 the shared empty 0x3b640,
 * slot 1 the shared 0xd900. */
class hknpTriangleWeldingModifier /* derived name */
{
  public:
    /* Slot 2 (0x69c10), timed: each manifold the welding looks at whose
     * normal leans off the triangle's by more than the cosine 0.99, while
     * the bodies close along it faster than 1/255 and drift along the
     * triangle's normal less than the relative speed's half: the points
     * moved by the difference of the normals scaled by each point's
     * distance plus the convex radius, the distances measured along the
     * triangle's normal, the smallest kept, and the triangle's normal
     * taken as the manifold's. The third argument is not read. derived
     * name. */
    void FUN_00069c10(const void *threadContext, const void *sharedData, const void *argument3,
                      const hknpCdBodyForCollide &cdBodyA, const hknpCdBodyForCollide &cdBodyB,
                      hknpManifold *HK_RESTRICT manifolds, int numManifolds);
};

/* The modifier of vtable 0x169a5a0 (address point 0x169a5b0, no type info,
 * 8 bytes: slot 1 is the shared 0xd900; derived name after the materials'
 * mass changer members it reads). Slot 4 (0x69450), as a manifold is
 * processed: when one body's material is debris, the other's heavy object
 * factor f splits the masses, (1 + x) for the debris and (1 - x) for the
 * other, x = (f - 1) / (f + 1). */
class hknpMassChangerModifier /* derived name */
{
  public:
    void FUN_00069450(const void *threadContext, const void *sharedData, const hknpCdBody &bodyA,
                      const hknpCdBody &bodyB,
                      hknpManifold *manifold); /* vtable slot 4; derived name */
};

/* What slot 10 of the modifier interface receives second (0x161cc0,
 * 0x1623a0; derived names): the contact's jacobian record, the manifold's
 * collision cache at +0x10 and a value at +0x18. */
struct SolverCallbackInput001623a0 /* derived name */
{
    Pair08Owner *record;
    u8 unknown8[8];
    hknpManifoldCollisionCache *collisionCache;
    int value18;
};

/* The modifier of vtable 0x16a5010 (address point 0x16a5020; derived name),
 * one of the twenty FUN_00048b20 builds for the world: slots 2 to 5
 * 0x161fc0, 0x161fd0, 0x1620c0 and 0x1622a0, slot 7 (0x162350) sets valueA
 * of each of the manifold's points in the jacobian to 1, slot 10 0x1623a0.
 * Slot 7's arguments follow hknpSurfaceVelocityModifier's (0x16d200): the
 * manifold seventh, the jacobian eighth, both on the stack. */
class Modifier16a5020 /* derived name */
{
  public:
    /* Slot 3 (0x161fd0), when a manifold is created: the cache marked;
     * when either body raises trigger events, a contact solver trigger
     * (its material's type) leaves the manifold without impulse, else the
     * modifier's bit 9 is enabled and an event of the manifold created
     * posted with the shape keys, the cache's flags at +0x22 given bit 3;
     * with neither body a trigger, only the bit enabled. derived name. */
    void FUN_00161fd0(CommandOwner00171180 *context, const void *sharedData,
                      const hknpCdBody *cdBodyA, const hknpCdBody *cdBodyB,
                      ManifoldCreatedInput *input) const;
    /* Slot 5 (0x1622a0), as a cache's modifiers are fired: when the
     * cache's flags at +0x22 have bit 3, an event of the bodies' manifold
     * going posted with their shape keys; bits 3 and 4 cleared either
     * way. derived name. */
    void FUN_001622a0(CommandOwner00171180 *context, const void *sharedData,
                      const hknpCdBody *cdBodyA, const hknpCdBody *cdBodyB,
                      hknpManifoldCollisionCache *cache) const;
    /* Slot 4 (0x1620c0), as a manifold is processed: with either body
     * raising trigger events, the cache's flags at +0x22 given bit 4 while
     * the shapes overlap (an event of the manifold entered posted, once,
     * bit 3 kept), else bit 4 cleared; the distance the cache looks within
     * the smaller trigger tolerance plus the overlap's depth, else row 33
     * of the constant table, scaled by the solver's vector and clamped to
     * 16 bits; the manifold marked. derived name. */
    void FUN_001620c0(CommandOwner00171180 *context, const ModifierSharedData *sharedData,
                      const hknpCdBody *cdBodyA, const hknpCdBody *cdBodyB,
                      hknpManifold *manifold) const;
    void FUN_00162350(const void *threadContext, const void *sharedData, const void *bodyA,
                      const void *bodyB, hknpManifoldCollisionCache *cache,
                      const hknpManifold *manifold, Pair08Owner *jacobian,
                      int jacobianIndex); /* vtable slot 7; derived name */
    /* Slot 10 (0x1623a0), after the contact solve (0x161cc0's arguments):
     * the record's bodies and keys read first; while the cache's flags at
     * +0x22 lack bit 3, a nonzero value posts a validate command of the
     * bodies and the record; with bit 3, a zero value and no bit 4, the
     * trigger's exit is posted with the keys and bits 3 and 4 cleared. The
     * cache's solver record is let go either way. derived name. */
    void FUN_001623a0(CommandOwner00171180 *context, const SolverCallbackInput001623a0 *input,
                      const Vec4 *contactImpulses, float frictionFactor) const;
};

/* An event of a manifold's status (derived names; primary type 4,
 * secondary type 1, 0xb0 bytes padded): each body as its byte at +0x7f
 * and its id, as the manifold events give them, the status at +0x18, the
 * bodies' shape keys, the cache, and from +0x30 the manifold, whose point
 * count reads -1 when there is none (the modifier slots 0x154bc0 and
 * 0x154ca0; 0x154a60 copies a manifold there). */
struct ManifoldStatusEvent00154bc0 : public hkCommand /* derived name */
{
    /* The header filled in order, then the bodies' words, the status, the
     * cache and the keys, then the manifold's copy when there is one, else
     * its point count -1. */
    ManifoldStatusEvent00154bc0(u32 bodyByte7fA, u32 idA, u32 bodyByte7fB, u32 idB,
                                u8 manifoldStatus, hknpManifoldCollisionCache *cache_,
                                u32 shapeKeyA, u32 shapeKeyB, const hknpManifoldBase *manifold_)
    {
        sizePaddedTo16 = 0xb0;
        unknown2 = 0;
        primaryType = 4;
        secondaryType = 1;
        byte7fA = bodyByte7fA;
        bodyIdA = idA;
        byte7fB = bodyByte7fB;
        bodyIdB = idB;
        status = manifoldStatus;
        cache = cache_;
        keyA = shapeKeyA;
        keyB = shapeKeyB;
        if (manifold_) {
            manifold = *manifold_;
        } else {
            manifold.numPoints = -1;
        }
    }

    u32 byte7fA;
    u32 bodyIdA;
    u32 byte7fB;
    u32 bodyIdB;
    u8 status; /* derived name */
    u32 keyA;
    u32 keyB;
    hknpManifoldCollisionCache *cache; /* derived name */
    hknpManifoldBase manifold;         /* derived name */
};

/* The modifier of vtable 0x16a4570 (address point 0x16a4580; derived name),
 * slot 1 the shared 0xd900, slot 2 0x7c980, slot 4 0x154a60, slot 6 the
 * shared 0x69440: slots 5 (0x154ca0) and 8 (0x154bc0), as a cache's
 * modifiers are fired, post a manifold status event to the context's
 * dispatcher when the cache's flags at +0x22 have bit 7, and bit 6,
 * respectively. */
class Modifier16a4580 /* derived name */
{
  public:
    /* Slot 4 (0x154a60), when a manifold is processed: an event of status 1
     * for a manifold flagged at +0x93, else of status 2 when the cache's
     * flags at +0x22 have bit 5, with the cache and a copy of the
     * manifold. derived name. */
    void FUN_00154a60(CommandOwner00171180 *context, const void *sharedData,
                      const hknpCdBody *cdBodyA, const hknpCdBody *cdBodyB,
                      const hknpManifold *manifold) const;
    /* Slot 5 (0x154ca0): status 8, the bodies' ids from the cache, no
     * cache in the event. derived name. */
    void FUN_00154ca0(CommandOwner00171180 *context, const void *sharedData,
                      const hknpCdBody *cdBodyA, const hknpCdBody *cdBodyB,
                      const hknpManifoldCollisionCache *cache) const;
    /* Slot 8 (0x154bc0): status 4, the bodies' ids from the bodies, the
     * cache in the event. derived name. */
    void FUN_00154bc0(CommandOwner00171180 *context, const void *sharedData,
                      const hknpCdBody *cdBodyA, const hknpCdBody *cdBodyB,
                      hknpManifoldCollisionCache *cache) const;
};

/* The modifier of vtable 0x16a4f90 (address point 0x16a4fa0; derived
 * name), slot 1 the shared 0xd900, slot 10 0x161cc0: slot 5 (0x161f10), as
 * a cache's modifiers are fired (fireCacheModifiers' arguments), posts a
 * body pair event to the context's dispatcher when the cache's flags at
 * +0x22 have bits 0 and 2 both set. */
class Modifier16a4fa0 /* derived name */
{
  public:
    void
    FUN_00161f10(CommandOwner00171180 *context, const void *sharedData, const hknpCdBody *cdBodyA,
                 const hknpCdBody *cdBodyB,
                 const hknpManifoldCollisionCache *cache) const; /* vtable slot 5; derived name */
    /* Slot 10 (0x161cc0), after the contact solve: unless the record's
     * state is set, whether any of its points took a positive impulse,
     * kept in bit 0 of the cache's flags at +0x22; a contact begun (bits 1
     * and 2 then cleared), ended (when bit 2 is set) or kept (when bit 1
     * is) posts the body pair event with the record, the change, the
     * friction factor and the impulses; without a cache, any positive
     * impulse posts it with the change 4. derived name. */
    void FUN_00161cc0(CommandOwner00171180 *context, const SolverCallbackInput001623a0 *input,
                      const Vec4 *contactImpulses, float frictionFactor) const;
};

/* The second argument of the modifier slot 0x156e90: a vector at +0x20 of
 * the object at +0x18 (derived names). */
struct ModifierVector00156e90 /* derived name */
{
    u8 unknown0[0x20];
    Vec4 vector; /* derived name */
};

struct ModifierSharedData00156e90 /* derived name */
{
    u8 unknown0[0x18];
    const ModifierVector00156e90 *object; /* derived name */
};

/* What the modifier of vtable 0x16a4850 keeps in a manifold's cache under
 * property key 2, set from the softer material when the manifold is
 * created (0x156dc0): its soft contact separation velocity, its force
 * factor over its damping factor at most one, and the damping factor
 * (derived names). */
struct ManifoldScaleProperty /* derived name */
{
    float separationVelocity; /* derived name */
    float scaleB;             /* derived name */
    float scaleA;             /* derived name */
};

/* The modifier of vtable 0x16a4850 (address point 0x16a4860, 8 bytes: slot
 * 1 is the shared 0xd900; derived name): slot 7 (0x1570a0) scales the
 * jacobian's valueA and valueB of every point by the two factors its cache
 * keeps under property key 2. Its arguments are those of
 * Modifier16a5020's slot 7. */
class Modifier16a4860 /* derived name */
{
  public:
    /* Slot 3 (0x156dc0), when a manifold is created: the property above
     * reserved and set from the material of the smaller nonzero soft
     * contact force factor (a zero one compares as the largest). derived
     * name. */
    void FUN_00156dc0(const void *threadContext, const void *sharedData, const hknpCdBody *bodyA,
                      const hknpCdBody *bodyB,
                      ManifoldCreatedInput *input); /* vtable slot 3; derived name */
    void FUN_00156e90(const void *threadContext, const ModifierSharedData00156e90 *sharedData,
                      const void *bodyA, const void *bodyB,
                      hknpManifold *manifold); /* vtable slot 6; derived name */
    void FUN_001570a0(const void *threadContext, const void *sharedData, const void *bodyA,
                      const void *bodyB, hknpManifoldCollisionCache *cache,
                      const hknpManifold *manifold, Pair08Owner *jacobian,
                      int jacobianIndex); /* vtable slot 7; derived name */
    /* Slot 8 (0x156f40), after the contacts are solved: each point's value
     * of the cache's second array clipped by the point's impulse and the
     * separation velocity, the rest of the impulse handed back to the
     * jacobian. derived names. */
    void FUN_00156f40(const void *threadContext, const hknpSolverInfo *solverInfo,
                      const void *argument3, const void *argument4,
                      hknpManifoldCollisionCache *cache,
                      Pair08Owner *jacobian); /* vtable slot 8; derived name */
};

float *FUN_00034810(Pair08Owner *self, int index); /* derived name */
/* A point's target velocity in the record, by index (0x34820; the
 * restitution modifier's slot 7 sets it, 0x15da35). derived name. */
float *FUN_00034820(Pair08Owner *self, int index); /* derived name */
/* Called first by the restitution modifier's slot 7 (0x15d87c, with 0).
 * derived name. */
void FUN_000348d0(Pair08Owner *self, int value); /* derived name */
/* Two values of the record set (0x348f0; the restitution modifier's slot
 * 7 sets a quarter and zero, 0x15dadd). derived name. */
void FUN_000348f0(Pair08Owner *self, float value0, float value1); /* derived name */

/* What follows the record's entries (derived names): FUN_0002af30 returns
 * its address (past the 32-byte entries from +0x40 and a size the table at
 * 0x14b8690 gives for the byte at +3), FUN_0002af50 the address of an int
 * in it, 16 bytes further for each of the conditions its byte at +4 tells
 * (nonzero, bit 1, bit 0). */
struct Pair08Tail /* derived name */
{
    /* The tests are inline accessors: each and is done on the byte (the
     * base's `andb $2` at 0x2af62), as InstCombine narrows it inside the
     * accessor before the reads merge (cookbook 71). */
    bool hasFlags() const
    {
        return flags != 0;
    } /* derived name */

    bool hasFlag1() const
    {
        return (flags & 2) != 0;
    } /* derived name */

    bool hasFlag0() const
    {
        return (flags & 1) != 0;
    } /* derived name */

    u8 unknown0[4];
    u8 flags; /* derived name */
};

Pair08Tail *FUN_0002af30(const Pair08Owner *self); /* derived name */
const s32 *FUN_0002af50(const Pair08Tail *tail);   /* derived name */
s32 FUN_00034850(const Pair08Owner *self);         /* derived name */
s32 FUN_00034870(const Pair08Owner *self);         /* derived name */

/* One vector per entry of the record (derived names): FUN_00031740 writes
 * one vector per entry (its count) from the two motions' vectors at +0x40
 * and +0x50 and the record's vector at +0x20; FUN_000348a0, called at
 * 0x15d8e5, forwards to it with the record's count, its fourth argument
 * unused. */
void FUN_00031740(const Pair08Owner *self, int count, const hknpMotion *motionA,
                  const hknpMotion *motionB, Vec4 *out); /* derived name */
void FUN_000348a0(const Pair08Owner *self, const hknpMotion *motionA, const hknpMotion *motionB,
                  const void *argument4, Vec4 *out); /* derived name */

/* A range linked in after a cell's first one, or made the first when the
 * cell has none. derived name. */
inline void appendRange(CacheRange000331a0 &entry, CacheRange000331a0 *range)
{
    if (entry.numElements == 0) {
        entry = *range;
    } else {
        range->next = entry.next;
        entry.next = range;
    }
}

/* A range appended to a cell's list as appendLinkedRange does for a
 * linked range: copied into the cell's first when that is empty, else
 * written into the stream and linked in after it (the collide task's slot
 * 5). derived name. */
inline void appendLinkedRange(CacheRange000331a0 &list, const CacheRange000331a0 &range,
                              hkBlockStreamWriter &writer)
{
    if (list.numElements == 0) {
        list = range;
        return;
    }
    CacheRange000331a0 *added =
        static_cast<CacheRange000331a0 *>(writer.reserve(int(sizeof(CacheRange000331a0))));
    *added = range;
    appendRange(list, added);
    writer.advance(int(sizeof(CacheRange000331a0)));
}

/* A range filed at a cell of a grid: kept in place when the cell is empty,
 * otherwise copied by the grid's writer and linked in (0x331a0, 0x76ed0).
 * derived name. */
inline void addRange(hkArray<CacheRange000331a0> &grid, CacheWriter00031a30 *writer, int cell,
                     const CacheRange000331a0 &range)
{
    if (range.numElements == 0) {
        return;
    }
    CacheRange000331a0 &entry = grid[cell];
    if (entry.numElements == 0) {
        entry = range;
        return;
    }
    CacheRange000331a0 *copy =
        static_cast<CacheRange000331a0 *>(writer->reserve(sizeof(CacheRange000331a0)));
    *copy = range;
    appendRange(entry, copy);
    writer->advance(sizeof(CacheRange000331a0));
}

/* The record's whole size (derived names): FUN_00031a30 takes the record's
 * count, type and the byte at +4 (the flags whose blocks FUN_0002af50
 * skips), writes the record by the writer with the target given at +0x38,
 * moves the reader on when there is one, gives the block it wrote in when
 * asked, and returns the copy it wrote; FUN_000319f0, called at 0x77011,
 * hands them on from the record. */
Pair08Owner *FUN_00031a30(const Pair08Owner *self, Pair08Target *target, u8 count, u8 type,
                          u8 flags, hkBlockStreamReader *reader, CacheWriter00031a30 *writer,
                          hkBlockStreamBlock **blockOut); /* derived name */
void FUN_000319f0(const Pair08Owner *self, Pair08Target *target, hkBlockStreamReader *reader,
                  CacheWriter00031a30 *writer, hkBlockStreamBlock **blockOut); /* derived name */

void FUN_0002b390(Pair08Owner *self,
                  bool enable); /* derived name: sets or clears bit 2 of the byte at +1 */

/* The object handed to FUN_0002b180 and FUN_0002b3b0 before the record is
 * the world's solver settings at +0x390 (FUN_0003d7d0 passes the one
 * embedded at +0x390 of its second argument). */
typedef hknpSolverInfo Info0002b180;

/* The values B of the record's first four entries, scaled by the product of
 * the info's +0x130 and the first lane of its +0x40 and negated, into a
 * caller's array (FUN_0002b620), and an array of four, scaled by the info's
 * +0x110 and negated, back into them (FUN_0002b670); the modifier slot
 * 0x156f40 calls one before its vector loop and the other after it. */
void FUN_0002b620(const Pair08Owner *self, const Info0002b180 *info, float *out); /* derived name */
void FUN_0002b670(const Info0002b180 *info, const float *values,
                  Pair08Owner *self); /* derived name */

/* FUN_0002b3b0's output: an int at +0, a float at +4, a vector at +0x10,
 * floats from +0x30 and vectors from +0x40, one per entry (the character
 * proxy's contact handler 0x176d5e walks the floats from the count at +0;
 * a count of -1 marks one not computed yet, 0x409aa). derived names. */
struct Output0002b3b0 /* derived name */
{
    int numEntries;
    float value4;
    u8 unknown8[8];
    Vec4 vector10;
    u8 unknown20[0x10];
    Vec4 distances; /* derived name: the points' (0x3d860 reads them as one vector) */
    Vec4 vectors[4];
};

void FUN_0002b180(const Info0002b180 *info, Pair08Owner *self, const Vec4 &a,
                  const Vec4 &b); /* derived name */
/* The same from another file, the record first (0x348e0). derived name. */
void FUN_000348e0(Pair08Owner *self, const Info0002b180 *info, const Vec4 &a,
                  const Vec4 &b); /* derived name */
void FUN_0002b3b0(const Info0002b180 *info, Pair08Owner *self, const hknpMotion *motionA,
                  const hknpMotion *motionB, Output0002b3b0 *out); /* derived name */
void FUN_00034920(Pair08Owner *self, const Info0002b180 *info, const hknpMotion *motionA,
                  const hknpMotion *motionB, Output0002b3b0 *out); /* derived name */
/* The velocity of each of the output's points relative to the two motions,
 * along its normal (0x40070). derived name. */
void FUN_00040070(const Output0002b3b0 *output, const hknpMotion *motionA,
                  const hknpMotion *motionB, Vec4 *velocities); /* derived name */

/* What the character proxy's signal hands over second (derived names;
 * hknpCharacterProxy's slot 5, 0x176cc0, reads it): the two bodies' ids at
 * +0xc and +0x14, a pointer at +0x28 to where the pair's jacobian record
 * sits (a block and an offset in it, flags at +0x26), and the record's
 * output at +0x30 once computed. FUN_000409a0 returns that output,
 * computing it into the buffer first when it is not there yet (the count
 * -1). */
struct JacobianLocation000409a0 /* derived name */
{
    u8 unknown0[0x26];
    u8 flags; /* derived name: the handler skips the pair under 0x20 */
    u8 unknown27;
    char *block;     /* derived name */
    u16 blockOffset; /* derived name */

    Pair08Owner *record() const
    {
        return reinterpret_cast<Pair08Owner *>(block + blockOffset);
    }
};

struct hknpCharacterProxySignalData /* derived name */
{
    const Output0002b3b0 *FUN_000409a0(const hknpWorld *world, Output0002b3b0 *buffer) const;

    u8 unknown0[0xc];
    u32 bodyIdA; /* derived name */
    u8 unknown10[4];
    u32 bodyIdB; /* derived name */
    u8 unknown18[0x10];
    const JacobianLocation000409a0 *jacobian; /* derived name */
    Output0002b3b0 output;                    /* derived name */
};

/* The record's first and second ints (0x10650, 0x34840). derived names. */
int FUN_00010650(const Pair08Owner *self); /* derived name */
int FUN_00034840(const Pair08Owner *self); /* derived name */
/* The cells of the record's first and second bodies' motions
 * (0x34990 and 0x349a0, forwarding to another file). derived names. */
u8 FUN_00034990(const hknpWorld *world, const Pair08Owner *self); /* derived name */
u8 FUN_000349a0(const hknpWorld *world, const Pair08Owner *self); /* derived name */
/* The record's count at +2 and its state at +5 (0x348c0, 0x34890).
 * derived names. */
int FUN_000348c0(const Pair08Owner *self); /* derived name */
int FUN_00034890(const Pair08Owner *self); /* derived name */

/* What slot 11 of the modifier at 0x16a4e60 receives (derived name): the
 * pair whose bodies the event names first. */
struct ImpulseClippedInput0015db70 /* derived name */
{
    Pair08Owner *pair; /* derived name */
};

/* An event of two bodies and a pair (derived names; primary type 4,
 * secondary type 3, 0x30 bytes padded): each body as its byte at +0x7f
 * and its id, as the manifold events give them, then the pair and an
 * impulse (the modifier slot 0x15db70 posts one). */
struct ImpulseEvent0015db70 : public hkCommand /* derived name */
{
    /* The header filled in order, then the bodies' words; the pair and
     * the impulse are the poster's to set. */
    ImpulseEvent0015db70(u32 bodyByte7fA, u32 idA, u32 bodyByte7fB, u32 idB)
    {
        sizePaddedTo16 = 0x30;
        unknown2 = 0;
        primaryType = 4;
        secondaryType = 3;
        byte7fA = bodyByte7fA;
        bodyIdA = idA;
        byte7fB = bodyByte7fB;
        bodyIdB = idB;
    }

    u32 byte7fA;
    u32 bodyIdA;
    u32 byte7fB;
    u32 bodyIdB;
    Pair08Owner *pair; /* derived name */
    float impulse;     /* derived name */
};

/* A body as a 64-bit key (derived names): its byte at +0x7f in the low
 * word and its id in the high one, the same two words as the world
 * object's BodyRecord; 0x16e040 reads the id alone and compares the key
 * whole. */
union BodyKey0016e040 /* derived name */
{
    struct {
        u32 byte7f;
        int bodyId;
    };

    u64 key;
};

/* What the solver's step at 0xc4cd0 and 0xc5e30 holds the world in at
 * +0x148 (derived name): 0x16e040 asks whether both keys of a pair still
 * name live bodies, the same ones. */
struct WorldReference0016e040 /* derived name */
{
    bool FUN_0016e040(const BodyKey0016e040 *pair) const; /* derived name */

    const hknpWorld *world;
};

/* The physics' commands (derived names): an hkCommand of primary type 3,
 * their kind its secondary type, which the world's command printer
 * switches on (0x171040). */
struct hknpCommand : public hkCommand /* derived name */
{
    u8 unknown6[2];
};

/* The commands the printer writes by name (the names its strings give,
 * facts; the field names derived from the labels it prints). */
struct CellIndexModifiedCommand : public hknpCommand {
    u32 id;
    u32 motionIndex;
    u8 oldCellIndex;
    u8 newCellIndex;
};

struct hknpAtomSolverForceClippedCommand : public hknpCommand {
    u8 unknown8[4];
    float factor;
};

/* An event of two bodies (derived names; primary type 4): each body as its
 * byte at +0x7f and its id after the header, as the manifold events give
 * them. */
struct hknpBinaryBodyEvent : public hkCommand /* derived name */
{
    /* The header filled in order, then the bodies' words. */
    hknpBinaryBodyEvent(u16 type, u16 sizeInBytes, u32 bodyByte7fA, u32 idA, u32 bodyByte7fB,
                        u32 idB)
    {
        sizePaddedTo16 = sizeInBytes;
        unknown2 = 0;
        primaryType = 4;
        secondaryType = type;
        bodies[0].byte7f = bodyByte7fA;
        bodies[0].bodyId = idA;
        bodies[1].byte7f = bodyByte7fB;
        bodies[1].bodyId = idB;
    }

    u8 unknown6[2];
    hknpEventBody bodies[2]; /* derived name: the dispatcher takes each by its index (0x5a677) */
};

/* An event of one body (derived names; the types 10 to 18 to the event
 * dispatcher, 0x5a82d). */
struct hknpUnaryBodyEvent : public hkCommand /* derived name */
{
    hknpEventBody body; /* derived name */
};

/* A body's activation or deactivation event (derived name, after the text
 * its print writes, "BodyActivationEvent "): the body's id at +0xc and
 * whether it was activated at +0x10. The event dispatcher's print
 * (0x6c110, a switch on the event type at +4) jumps to its print. */
struct hknpBodyActivationEvent : public hknpUnaryBodyEvent /* derived name */
{
    /* The event written to a stream (0x155430). derived name. */
    void FUN_00155430(hknpWorld *world, hkOstream &stream) const;

    bool activated; /* derived name */
};

/* A trigger's event (derived name, after the text its print writes,
 * "TriggerEvent bodyIds="): the two bodies at +8 and +0x10, whether the
 * body left the trigger at +0x19 and two words the merged events are told
 * apart by as well (0x5a423, 0x5a42c), the bodies' shape keys by their
 * place in the manifold's status event. */
struct hknpTriggerEvent : public hknpBinaryBodyEvent /* derived name */
{
    void FUN_00040b70(hknpWorld *world, hkOstream &out) const; /* derived name */

    u8 unknown18;

    /* What its print writes after "Status=" (0x40b70); the third for a merged
     * event of as many entries as exits (0x5aa02). */
    enum Status {
        ENTERED = 0,
        EXITED = 1,
        ENTERED_AND_EXITED = 2, /* derived name */
    };

    u8 status;
    u8 unknown1a[2];
    u32 shapeKeyA; /* derived name */
    u32 shapeKeyB; /* derived name */
};

/* Posted by the trigger modifier's slot 10 (0x1623a0) with the contact's
 * jacobian record, 0x20 bytes padded: built as an event of the two bodies,
 * then given the physics' own commands' primary type 3 (the event's type
 * store is dead: 0x1624ee stores the 3 after the bodies' words). */
struct hknpValidateTriggerEventCommand : public hknpBinaryBodyEvent {
    hknpValidateTriggerEventCommand(u32 bodyByte7fA, u32 idA, u32 bodyByte7fB, u32 idB)
        : hknpBinaryBodyEvent(2, 0x20, bodyByte7fA, idA, bodyByte7fB, idB)
    {
        primaryType = 3;
    }

    Pair08Owner *record; /* derived name */
};

struct hknpAddContactConstraintRangeCommand : public hknpCommand {
    u32 idA;
};

/* hknpMotionWeldTOICommand (the name its print, 0x170f20, writes: a fact):
 * the bodies' ids at +0xc and +0x14, which the print writes, and the pair's
 * jacobian record at +0x18. Field names derived. */
struct hknpMotionWeldTOICommand : public hknpCommand {
    /* The record's output computed from the motions of its two bodies
     * (0x3d7d0; the print 0x170f20 writes its normal and positions).
     * derived name. */
    void FUN_0003d7d0(const hknpWorld *world, Output0002b3b0 *out) const;
    /* The command written to a stream (0x170f20; the command dispatch
     * 0x171040 jumps to it): the bodies' ids, then the record's normal and
     * four positions. derived name. */
    void FUN_00170f20(const hknpWorld *world, hkOstream &out) const;
    /* The fraction of the step at which the record's closest point would
     * reach the allowed distance (0x3d860; the command printer's slot 5,
     * 0x170aef, tests it against one): each point's distance against its
     * distance after the step's relative velocity, the smallest over the
     * record's points, one with none. derived name. */
    Vec4 FUN_0003d860(const hknpWorld *world, const Vec4 &allowedDistance) const;

    u8 unknown8[4];
    u32 bodyIdA; /* derived name */
    u8 unknown10[4];
    u32 bodyIdB;         /* derived name */
    Pair08Owner *record; /* derived name */
};

/* The world's command printer (derived name; vtable 0x16a5820, built by
 * the world's constructor 0x48b20, slot 5 0x170940): the world at +0x10. */
class CommandPrinter00171040 : public hkReferencedObject /* derived name */
{
  public:
    /* Slot 6 (0x171040): a command of the physics' own kinds written to a
     * stream, by its kind; the weld command through its own print. derived
     * name. */
    void FUN_00171040(const hkCommand &command, hkOstream &out) const;

    const hknpWorld *world; /* derived name */
};

/* The cell index of the motion of the record's first and second body (the
 * ints at +8 and +0xc index the world's bodies). */
u8 FUN_0002afa0(const hknpWorld *world, const Pair08Owner *self); /* derived name */
u8 FUN_0002afd0(const hknpWorld *world, const Pair08Owner *self); /* derived name */

/* FUN_000ae6a0 and FUN_000ae810 sit in slots 5 and 9 of one vtable
 * (0x16a3b00): getters of the ints at +0x38 and +0x48. FUN_000ae6a0 also
 * fills a slot of the vtables at 0x16a6330 and 0x16b1500, so +0x38 belongs
 * to a class those share. */
struct Values38Owner {
    u8 unknown0[0x38];
    s32 value38;
    u8 unknown3c[0xc];
    s32 value48;
};

/* The two polymorphic bases of the allocators below: the primary, whose slot
 * 12 (the shared FUN_00001620) returns the object as its second base, and a
 * second interface of eleven slots at +8. The interface's slots 2 to 10 are
 * overridden by every allocator met so far, so its vtable in each holds the
 * this-adjusting thunks of the overriders (or their folded bodies). Slot 8
 * returns a byte count (TwoBaseAllocator: FUN_000022d0, thunk FUN_00002300;
 * hkLargeBlockAllocator: FUN_00012e20, thunk FUN_00012e30). */
class AllocatorInterface;
struct MemoryStatistics;

class AllocatorBase /* derived name */
{
  public:
    /* Empty and out of line (0x8d60): every allocator's destructor ends in
     * a call or jump to it (0x4ac0, 0x14a79, 0x8f17b and a dozen more). The
     * same one-instruction body stands in the slots of other vtables
     * (hkDummySingleton's slots 0 and 5), which cite it by address. */
    virtual ~AllocatorBase();

    /* The class's own placement form (the memory setup FUN_00001140 builds
     * its allocators in static storage with it). A member, not the reserved
     * global form clang folds to its argument while it builds the IR, so
     * the pointers the setup records are calls' results when GlobalOpt runs,
     * before the inliner: the quit function FUN_00001200 then reaches each
     * vtable through the loaded pointer, not through the storage. */
    static void *operator new(unsigned long, void *where)
    {
        return where;
    }

    /* Its delete frees nothing: an allocator lives in storage its owner
     * gives it, so a deleting destructor is the complete destructor's body
     * (BlockListAllocator's slots 0 and 1 are one body, 0x8f120;
     * BufferAllocator's are two equal ones, 0x909a0 and 0x90930). */
    static void operator delete(void *, unsigned long) {}

    /* Slots 2 and 3 allocate and free a block of a given size; slots 4 and
     * 5 (FUN_00008d70, FUN_00008d80) are defaults the allocators keep that
     * forward to them (the layout of Havok's hkMemoryAllocator). */
    virtual void *blockAlloc(int numBytes) = 0;              /* slot 2; derived name */
    virtual void blockFree(void *pointer, int numBytes) = 0; /* slot 3; derived name */
    virtual void *FUN_00008d70(int &numBytes);               /* slot 4; derived name */
    virtual void FUN_00008d80(void *pointer, int numBytes);  /* slot 5; derived name */

    /* Slot 5 for a number of elements of a type (the arrays' frees): the
     * pointer and the count are the caller's arguments, read before the
     * call loads the slot (0x9ce1 after 0x9cde). derived name. */
    template <typename T> void freeElements(void *pointer, int numElements)
    {
        FUN_00008d80(pointer, numElements * sizeof(T));
    }

    /* Slot 5 for a size in bytes the caller has computed, the pointer read
     * before the call loads the slot as above (hkArray's storage). derived
     * name. */
    void freeBytes(void *pointer, int numBytes)
    {
        FUN_00008d80(pointer, numBytes);
    }

    /* Slot 6 (the default 0x8d90): a buffer resized, from its old size to
     * the size asked for, which the allocator may round up in place (the
     * slab allocator's 0xefd0). derived name. Slot 11's signature is not
     * recovered (the peak reset). */
    virtual void *FUN_00008d90(void *pointer, int oldNumBytes, int &numBytesInOut);
    /* Slot 7 (the default 0x8e00): numBlocks blocks of blockSize bytes,
     * each from slot 2, into blocksOut. derived name. */
    virtual void blockAllocBatch(void **blocksOut, int numBlocks, int blockSize);
    /* Slot 8 (the default 0x8e50): the non-null of numBlocks blocks of
     * blockSize bytes, each to slot 3. derived name. */
    virtual void blockFreeBatch(void **blocks, int numBlocks, int blockSize);
    /* Slot 9: the allocator's statistics into the caller's record
     * (MemoryStatistics, below). derived name. */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;
    /* Slot 10: the size a block of the given request occupies (the large
     * block allocator's 0x13500; the router adaptors forward it). derived
     * name. */
    virtual int getAllocatedSize(const void *pointer, int numBytes) const;
    /* Slot 11: the peak use reset to the current use (TwoBaseAllocator's
     * 0x2670, the buffer allocator's 0x910d0). derived name. */
    virtual void resetPeak();
    /* Slot 12: the allocator's second interface, null by default (the
     * shared 0x42d0); named after TwoBaseAllocator's overrider, which
     * returns its second base. */
    virtual AllocatorInterface *FUN_00001620();
};

template <typename T, typename Allocator> inline void hkArray<T, Allocator>::clearAndDeallocate()
{
    /* The elements destroyed first, from the last (nothing for an element
     * with no destructor; the string map's cleanup 0x360 runs each
     * string's). */
    this->clear();
    if ((this->capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
        /* The storage's size in bytes first, then the pointer: an array
         * destroyed in a loop keeps the data pointer's store behind a phi
         * (0x40dd0, 0x12a8c0: `mov rax, rbx` after the free, the address
         * rebuilt from the index on the other path), which a pointer read
         * first would let SimplifyCFG hoist away (cookbook 190). */
        const int numBytes = this->getCapacity() * sizeof(T);
        Allocator::get().freeBytes(this->data, numBytes);
    }
    this->data = 0;
    this->capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
}

template <typename T> inline void hkArrayBase<T>::clearAndDeallocate(AllocatorBase &allocator)
{
    clear();
    if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        const int numBytes = getCapacity() * sizeof(T);
        allocator.freeBytes(data, numBytes);
    }
    data = 0;
    capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

/* The memory copies at 0x910e0 to 0x91210 (derived names), each with a
 * signed int count: FUN_000910e0 forwards to memcpy, FUN_00091100 copies
 * backwards in the widest unit the count and both pointers' alignment allow,
 * and FUN_00091210 moves overlapping memory, backwards when the destination
 * is above the source. */
void FUN_000910e0(void *dst, const void *src, int n); /* derived name */
void FUN_00091100(void *dst, const void *src, int n); /* derived name */
void FUN_00091210(void *dst, const void *src, int n); /* derived name */

/* The array's storage set to a capacity, through an allocator, for elements
 * of a size (0xa70: reallocated in place by the allocator's slot 6 when the
 * array owns its storage, else allocated and copied); the result is
 * nonzero when the allocation failed. derived name. */
hkResult FUN_00000a70(AllocatorBase &allocator, void *array, int numElements,
                      int elementSize); /* derived name */

/* Room for n elements at least: the capacity doubled, or n when that is
 * more (hkArrayStreamWriter's terminator, 0x8ffa0). */
template <typename T> inline hkResult hkArrayBase<T>::reserve(AllocatorBase &allocator, int n)
{
    const int capacity = getCapacity();
    if (capacity < n) {
        const int doubled = 2 * capacity;
        return FUN_00000a70(allocator, this, n < doubled ? doubled : n, sizeof(T));
    }
    return HK_SUCCESS;
}

template <typename T> inline hkResult hkArrayBase<T>::trySetSize(AllocatorBase &allocator, int n)
{
    if (getCapacity() < n) {
        if (reserve(allocator, n) != HK_SUCCESS) {
            return HK_FAILURE;
        }
    }
    size = n;
    return HK_SUCCESS;
}

template <typename T>
inline T *hkArrayBase<T>::expandAt(AllocatorBase &allocator, int index, int numToInsert)
{
    const int numToMove = size - index;
    const int newSize = size + numToInsert;
    const int capacity = getCapacity();
    if (newSize > capacity) {
        const int doubled = 2 * capacity;
        FUN_00000a70(allocator, this, doubled > newSize ? doubled : newSize, sizeof(T));
    }
    FUN_00091210(data + index + numToInsert, data + index, numToMove * int(sizeof(T)));
    size = newSize;
    return data + index;
}

template <typename T>
void hkArrayBase<T>::spliceInto(AllocatorBase &allocator, int index, int numToDel,
                                const T *elements, int numToInsert)
{
    const int numToMove = size - (index + numToDel);
    const int newSize = size + numToInsert - numToDel;
    if (newSize > getCapacity()) {
        const int doubled = 2 * getCapacity();
        FUN_00000a70(allocator, this, doubled > newSize ? doubled : newSize, sizeof(T));
    }
    destructElements(data + index, numToDel);
    FUN_00091210(data + index + numToInsert, data + index + numToDel, numToMove * int(sizeof(T)));
    hkArrayUtil::constructWithArray(data + index, numToInsert, elements);
    size = newSize;
}

template <typename T, typename Allocator> inline T *hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->size;
    this->reserve(Allocator::get(), oldSize + n);
    hkArrayUtil::construct(this->data + this->size, n);
    this->size += n;
    return this->data + oldSize;
}

template <typename T, typename Allocator> inline void hkArray<T, Allocator>::setSize(int n)
{
    this->reserve(Allocator::get(), n);
    hkArrayUtil::destruct(this->data + n, this->size - n);
    hkArrayUtil::construct(this->data + this->size, n - this->size);
    this->size = n;
}

template <typename T> inline void hkArrayBase<T>::setSize(AllocatorBase &allocator, int n)
{
    reserve(allocator, n);
    hkArrayUtil::construct(data + size, n - size);
    size = n;
}

template <typename T>
inline void hkArrayBase<T>::setSize(AllocatorBase &allocator, int n, const T &fill)
{
    reserve(allocator, n);
    setSizeElements(n, fill, typename hkTrait::PodSelect<hkTrait::IsPodType<T>::result>::type());
    size = n;
}

template <typename T>
inline void hkArrayBase<T>::setSizeElements(int n, const T &fill, hkTrait::TypeIsPod)
{
    T *const added = data + size;
    const int numNew = n - size;
    for (int i = 0; i < numNew; i++) {
        added[i] = fill;
    }
}

template <typename T>
inline void hkArrayBase<T>::setSizeElements(int n, const T &fill, hkTrait::TypeIsClass)
{
    destructElements(data + n, size - n);
    const int numToConstruct = n - size;
    if (numToConstruct > 0) {
        hkArrayUtil::constructWithCopy(data + size, numToConstruct, fill);
    }
}

template <typename T, typename Allocator> inline void hkArray<T, Allocator>::reserveExactly(int n)
{
    if (this->getCapacity() < n) {
        FUN_00000a70(Allocator::get(), this, n, sizeof(T));
    }
}

template <typename T, typename Allocator> inline void hkArray<T, Allocator>::reserve(int n)
{
    hkArrayBase<T>::reserve(Allocator::get(), n);
}

template <typename T, typename Allocator>
inline void hkArray<T, Allocator>::insertAt(int index, const T *elements, int numElements)
{
    const int numToMove = this->size - index;
    const int newSize = this->size + numElements;
    const int capacity = this->getCapacity();
    if (newSize > capacity) {
        const int doubled = 2 * capacity;
        FUN_00000a70(Allocator::get(), this, doubled > newSize ? doubled : newSize, sizeof(T));
    }
    FUN_00091210(this->data + index + numElements, this->data + index, numToMove * int(sizeof(T)));
    T *const dst = this->data + index;
    for (int i = 0; i < numElements; i++) {
        dst[i] = elements[i];
    }
    this->size = newSize;
}

template <typename T, typename Allocator>
inline hkArray<T, Allocator>::hkArray(const hkArray &other)
{
    append(other.data, other.size);
}

template <typename T, typename Allocator>
inline void hkArray<T, Allocator>::append(const T *elements, int numElements)
{
    const int newSize = this->size + numElements;
    const int capacity = this->getCapacity();
    if (newSize > capacity) {
        const int doubled = 2 * capacity;
        FUN_00000a70(Allocator::get(), this, doubled > newSize ? doubled : newSize, sizeof(T));
    }
    T *dst = this->data + this->size;
    for (int i = 0; i < numElements; i++) {
        dst[i] = elements[i];
    }
    this->size = newSize;
}

template <typename T>
inline void hkArrayBase<T>::append(AllocatorBase &allocator, const T *elements, int numElements)
{
    const int newSize = size + numElements;
    const int capacity = getCapacity();
    if (newSize > capacity) {
        const int doubled = 2 * capacity;
        FUN_00000a70(allocator, this, doubled > newSize ? doubled : newSize, sizeof(T));
    }
    T *dst = data + size;
    for (int i = 0; i < numElements; i++) {
        dst[i] = elements[i];
    }
    size = newSize;
}

template <typename T, typename Allocator>
inline hkArray<T, Allocator> &hkArray<T, Allocator>::operator=(const hkArray &other)
{
    this->_copyFromArray(Allocator::get(), other);
    return *this;
}

template <typename T>
inline void hkArrayBase<T>::_copyFromArray(AllocatorBase &allocator, const hkArrayBase &other)
{
    if (hkTrait::IsPodType<T>::result) {
        /* Plain old data: storage too small given back and taken again at
         * the other's size, exactly, then the elements copied (the hardware
         * setup's thread id lists, 0x4cc0). */
        const int capacity = getCapacity();
        if (capacity < other.size) {
            if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
                allocator.freeBytes(data, capacity * int(sizeof(T)));
            }
            int numBytes = other.size * int(sizeof(T));
            data = static_cast<T *>(allocator.FUN_00008d70(numBytes));
            capacityAndFlags = numBytes / int(sizeof(T));
        }
        size = other.size;
        hkArrayUtil::copy(data, other.data, size);
        return;
    }
    const int oldSize = size;
    const int newSize = other.size;
    const int numAssigned = newSize > oldSize ? oldSize : newSize;
    reserve(allocator, newSize);
    destructElements(data + newSize, oldSize - newSize);
    hkArrayUtil::copy(data, other.data, numAssigned);
    hkArrayUtil::constructWithArray(data + numAssigned, newSize - numAssigned,
                                    other.data + numAssigned);
    size = newSize;
}

/* The array's grow by one more element at least, through an allocator, for
 * elements of a size (0xb40, 470 call sites; the capacity doubled, or one
 * when empty, by the allocator's slot 6). derived name. */
void FUN_00000b40(AllocatorBase &allocator, void *array, int elementSize); /* derived name */
/* An array's storage reduced to a number of elements, into the buffer given
 * when there is one and they fit (0xbf0; hkInplaceArray's optimizeCapacity).
 * derived name. */
void FUN_00000bf0(AllocatorBase &allocator, void *array, int elementSize, void *buffer,
                  int numElements);

template <typename T, typename Allocator>
inline void hkArray<T, Allocator>::pushBack(const T &element)
{
    if (this->size == this->getCapacity()) {
        FUN_00000b40(Allocator::get(), this, sizeof(T));
    }
    /* Copy-constructed in place, or assigned when the type is plain old
     * data (a skinned mesh part goes over whole, 0xae9a0, where its
     * assignment copies the handles one by one; a body's record goes member
     * by member, 0x63930). */
    hkArrayUtil::constructWithCopy(this->data + this->size, element);
    this->size++;
}

template <typename T, typename Allocator> inline T &hkArray<T, Allocator>::expandOneUnconstructed()
{
    if (this->size == this->getCapacity()) {
        FUN_00000b40(Allocator::get(), this, sizeof(T));
    }
    return this->data[this->size++];
}

template <typename T, typename Allocator> inline T &hkArray<T, Allocator>::expandOne()
{
    if (this->size == this->getCapacity()) {
        FUN_00000b40(Allocator::get(), this, sizeof(T));
    }
    hkArrayUtil::construct(this->data + this->size);
    return this->data[this->size++];
}

/* Storage for a number of elements from an allocator's slot 4, which may
 * round the bytes up: the elements they hold given back through the count
 * (the shape of Havok's hkMemHeapBufAlloc). Its own function: inlined into
 * hkArray(int n) first, the byte count's lifetime is the allocation's
 * block alone, so the array's member stores around it are scheduled
 * freely (0x1891e0's second and third arrays, cookbook 770). derived
 * name. */
template <typename T> inline T *allocateElements(AllocatorBase &allocator, int &numElements)
{
    int numBytes = numElements * int(sizeof(T));
    T *storage = static_cast<T *>(allocator.FUN_00008d70(numBytes));
    numElements = numBytes / int(sizeof(T));
    return storage;
}

template <typename T, typename Allocator> inline hkArray<T, Allocator>::hkArray(int n)
{
    int capacity = n;
    T *storage = HK_NULL;
    if (capacity) {
        storage = allocateElements<T>(Allocator::get(), capacity);
    }
    this->data = storage;
    this->size = n;
    this->capacityAndFlags = capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
}

inline hkBitField::hkBitField(int numBits, int initialValue) : storage((numBits + 31) >> 5, numBits)
{
    const int numWords = (numBits + 31) >> 5;
    storage.words.setSize(numWords);
    const u32 fill = initialValue ? 0xffffffffu : 0u;
    /* The words' pointer read once there are words to fill (0x140b6c, 0x140b6e). */
    if (numWords > 0) {
        u32 *words = storage.words.data;
        for (int i = 0; i < numWords; i++) {
            words[i] = fill;
        }
    }
}

template <typename T>
inline void hkArrayBase<T>::pushBack(AllocatorBase &allocator, const T &element)
{
    if (size == getCapacity()) {
        FUN_00000b40(allocator, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy(data + size, element);
    size++;
}

template <typename T> inline T &hkArrayBase<T>::expandOne(AllocatorBase &allocator)
{
    if (size == getCapacity()) {
        FUN_00000b40(allocator, this, sizeof(T));
    }
    return data[size++];
}

/* An array of 32-byte elements and the indices of the free ones (derived
 * names): FUN_00198a70 grows the elements, FUN_00198a20 hands an index
 * back; FUN_0013e090 builds one and walks it. The elements are the nodes
 * of the broad phase's trees (BroadPhaseTree00142a40, below). */
struct ElementPool00198a20 /* derived name */
{
    /* A node (derived names): its box; its two children, a leaf's first
     * the index of its bucket and its second NO_CHILD; the number of leaves
     * under it, which the refit 0x197610 counts. */
    struct Element {
        enum { NO_CHILD = 0x7fffffff };

        /* A child's index by value (the leaves' walk 0x198830 pushes each
         * one read before the push). derived name. */
        int getChild(int i) const
        {
            return children[i];
        }

        hkAabb16 aabb;
        int children[2];
        int numLeaves;
        u8 unknown1c[4];
    };

    void FUN_00198a20(int index); /* derived name */

    /* Room for numElements (0x196570): the elements grown to that size and
     * each new index handed to the free list, the highest first. The count
     * is unsigned: the first index, numElements - 1, is computed without
     * the signed no-wrap flag, so the loop's guard compares it with the old
     * size as the base does (InstCombineCompares.cpp:2495 folds the signed
     * form into the growth test). derived name. */
    void FUN_00196570(u32 numElements);

    /* The growth itself, inline in both 0x196570 and the allocation
     * 0x196630: declared `inline`, the hint its cost (250 to 275) needs in
     * the allocation (defined in func_00195ee0.cpp). derived name. */
    inline void growTo(u32 numElements);

    /* A free element taken (0x196630; the tree's builders at 0x13cae1,
     * 0x13cfd8, 0x196342 and 0x196f95): 128 more made first when none is
     * free, the last free index handed out and its element returned.
     * derived name. */
    Element *FUN_00196630(int *indexOut);

    /* Room for numFree free elements (0x198a70; the tree builder at
     * 0x13c2a4 calls it): the elements grown by what the free list lacks.
     * derived name. */
    void FUN_00198a70(u32 numFree);

    /* The boxes and the leaf counts of a subtree refitted from its leaves
     * (0x197610, recursive); its number of leaves back. derived name. */
    int FUN_00197610(Element *node);

    hkArray<Element> elements; /* derived name */
    hkArray<int> freeIndices;  /* derived name */
};

/* The interface's slots 2 to 10 in their vtable order, each named after
 * TwoBaseAllocator's overrider (primary slots 13 to 21) and typed from its
 * body. The executable holds no vtable of the interface itself (no run of
 * nine __cxa_pure_virtual slots after two destructors), and every allocator
 * met so far overrides all nine, so they are pure. */
/* A memory walk's callback (derived names): a block's start and size,
 * whether it is allocated, its pool, and the walker's parameter. */
typedef void (*MemoryWalkCallback)(void *start, unsigned long size, bool allocated, int pool,
                                   void *param);

class AllocatorInterface /* derived name */
{
  public:
    /* Empty and inline: hkLargeBlockAllocator's destructor (0x12370) calls
     * nothing for its second base. */
    virtual ~AllocatorInterface() {}

    virtual void FUN_00003140() = 0;             /* slot 2; derived name */
    virtual void FUN_000032e0(int value) = 0;    /* slot 3; derived name */
    virtual int FUN_000034a0(u64 limit) = 0;     /* slot 4; derived name */
    virtual u64 FUN_00003580() const = 0;        /* slot 5; derived name */
    virtual bool FUN_00002230(int numBytes) = 0; /* slot 6; derived name */
    virtual int FUN_00002f10(MemoryWalkCallback callback, void *param) = 0; /* slot 7 */
    virtual u64 allocatedBytes() const = 0;   /* slot 8; derived name */
    virtual void FUN_00002330(int value) = 0; /* slot 9; derived name */
    /* Slot 10: the allocator recorded in a memory snapshot under a parent
     * provider, its own provider's index returned (Havok's name). derived
     * name. */
    virtual int addToSnapshot(void *snapshot, int parentId) = 0;
};

struct FreeList;
class TwoBaseAllocator;

/* An allocator of blocks with a 0x20-byte header (vtable address points
 * 0x168e2a0 and, for the second base, 0x168e360), both stored by its
 * constructor FUN_00012160. The allocation paths add a block's size to the
 * total at +0x1a0 and its size less the header to the total at +0x1a8, the
 * free (slot 3, 0x133e0) subtracts both. Primary slots 13 to 18 override the
 * interface's slots 2 to 7, slot 19 its slot 10, slot 20 (FUN_00012e20) its
 * slot 8 and slot 21 its slot 9. */
/* Each block of hkLargeBlockAllocator sits after a 0x20-byte chunk header
 * whose second word holds the chunk's size, with flags in its low two bits
 * (derived names). */
struct LargeBlockChunk /* derived name */
{
    u64 prevFoot;          /* derived name */
    u64 head;              /* derived name */
    LargeBlockChunk *next; /* derived name */
    LargeBlockChunk *prev; /* derived name */
};

/* The allocator over one block at +0x138 of hkLargeBlockAllocator (derived
 * name; vtable 0x168e210, address point 0x168e220, stored in place by the
 * constructor FUN_00012160 at 0x12194, which clears +8 to +0x20; slots 0
 * and 1 the shared 0x4ac0): the block's start at +8 and the end of what is
 * handed out at +0x20. Slot 4 (0x120d0) hands out the whole block when
 * nothing is out, slot 5 (FUN_00012100) takes it back, slot 9 (0x12120)
 * reports its use. */
class SingleBlockAllocator : public AllocatorBase /* derived name */
{
  public:
    /* Inline: no block yet (0x12194 to 0x121bc). */
    SingleBlockAllocator() : start(HK_NULL), limit(HK_NULL), end(HK_NULL), top(HK_NULL) {}

    void *FUN_000120d0(int &numBytes);              /* vtable slot 4; derived name */
    void FUN_00012100(void *pointer, int numBytes); /* vtable slot 5; derived name */
    /* Slot 9 (0x12120): what is handed out is allocated, in use and the
     * peak; the rest of the block is available and the block the largest. */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;

    /* Slots 2 and 3, not read yet. */
    virtual void *blockAlloc(int numBytes);
    virtual void blockFree(void *pointer, int numBytes);

    char *start; /* derived name */
    char *limit; /* the block's end; derived name */
    char *end;   /* derived name */
    char *top;   /* derived name */
};

class hkLargeBlockAllocator : public AllocatorBase, public AllocatorInterface /* derived name */
{
  public:
    /* Out of line (0x12160): the allocator its chunks come from at
     * +0x160. */
    hkLargeBlockAllocator(AllocatorBase *server);
    virtual ~hkLargeBlockAllocator();

    /* The overriders not read yet, declared so the class is complete (slots
     * 2 and 3, 0x12910 and 0x133e0; primary slots 14 to 16, 18, 19 and 21). */
    virtual void *blockAlloc(int numBytes);
    virtual void blockFree(void *pointer, int numBytes);
    /* Primary slot 13 (0x131a0; the interface's slot 2, its thunk 0x133d0
     * a jump to the body): the top made a valid free chunk, every page
     * holding one free chunk only given back to the server; then, with the
     * block allocator's block at the first page, that page cut back to what
     * the block needs (once the top is 32 KiB or more), or without it the
     * top put back in its bin and the largest free chunk ending a page made
     * the top. derived name. */
    virtual void FUN_00003140();
    virtual void FUN_000032e0(int value);
    virtual int FUN_000034a0(u64 limit);
    virtual u64 FUN_00003580() const;
    /* Every chunk of every page handed to the callback with its payload,
     * its size and whether it is in use, the top chunk marked first
     * (0x12ee0, primary slot 18; the thunk 0x12fb0 holds a copy); a page
     * without chunks, or a chain that runs out before the page's footer,
     * ends the walk. derived name. */
    virtual int FUN_00002f10(MemoryWalkCallback callback, void *param);
    virtual void FUN_00002330(int value);
    /* Primary slot 19 (0x13060; the interface's slot 10, its thunk
     * 0x13190): the allocator recorded in a memory snapshot under a parent,
     * then each page's header, every chunk's header and payload (used or
     * not) and the footer; the allocator's provider index returned. The
     * snapshot is MemorySnapshot00011280. */
    virtual int addToSnapshot(void *snapshot, int parentId);

    /* Slot 10 (Havok's getAllocatedSize): the usable size of a block, its
     * chunk's size less the header. */
    int FUN_00013500(const void *pointer, int numBytes) const; /* derived name */

    virtual u64 allocatedBytes() const; /* vtable slot 20, FUN_00012e20; derived name */

    /* Slot 11 (0x13530): the pages' sizes as allocated, the payloads in
     * use, the difference available; the largest block the larger of the
     * top and the biggest free chunk of the highest tree bin from the top's
     * bin up, found down each bin's right children (dlmalloc's tree). */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;
    /* Slot 17 (0x12e60; the interface's slot 6): whether a block of the
     * size can be had, tried by allocating one and freeing it again. */
    virtual bool FUN_00002230(int numBytes);

    /* A chunk of a page (derived names, dlmalloc's): its head holds the
     * size with the in-use bits low (1 the previous chunk's, 2 its own);
     * the payload follows the 32-byte header. */
    struct Chunk {
        u64 prevFoot;
        u64 head;
        Chunk *next;
        Chunk *prev;
    };

    /* A page the allocator took from its server, kept on a ring through
     * +8 with its size at +0x14 (the destructor 0x12370 walks the ring
     * from the sentinel at +0x178). derived names. */
    struct Page {
        Page *prev; /* derived name */
        Page *next;
        u8 unknown10[4];
        /* Unsigned: the page's end is its address plus the size zero
         * extended (0x130d5). */
        u32 size;
        /* The page's first chunk and its end; the chunk before the end is
         * the footer the walk stops at. derived names. */
        Chunk *firstChunk;
        char *end;
    };

    /* A free chunk of a tree bin (dlmalloc's tree chunk, derived names):
     * its children, its parent, the bin it is in. */
    struct TreeChunk : public Chunk {
        TreeChunk *child[2];
        TreeChunk *parent;
        u32 index;
    };

    /* A free chunk taken off its tree bin (0x12550, dlmalloc's
     * unlink_large_chunk without the address checks; the allocation and
     * free paths 0x12620, 0x131a0 and 0x133e0 call it): from its ring when
     * it has siblings, else replaced by its rightmost leaf, the bin's bit
     * cleared when the bin empties. derived name. */
    void FUN_00012550(TreeChunk *chunk);

    /* A free chunk put into its tree bin by its size (0x12410, dlmalloc's
     * insert_large_chunk; the free 0x133e0 ends with it). derived name. */
    void FUN_00012410(TreeChunk *chunk, u64 size);

    /* A block of a large size from the tree bins (0x12620, dlmalloc's
     * tmalloc_large; the allocation 0x128b0 asks it): its payload, or null.
     * derived name. */
    void *FUN_00012620(u64 nb);

    /* dlmalloc's tree bins: sizes from 256 bytes, two bins a power of
     * two. */
    enum { TREEBIN_SHIFT = 8, NTREEBINS = 32 };

    /* The tree bin of a size (dlmalloc's compute_tree_index; the free's
     * insertion 0x12410 and the statistics 0x13530). derived name. */
    static int treeIndex(u64 size)
    {
        const u64 x = size >> TREEBIN_SHIFT;
        if (x == 0) {
            return 0;
        }
        if (x > 0xffff) {
            return NTREEBINS - 1;
        }
        u32 y = u32(x);
        u32 n = ((y - 0x100) >> 16) & 8;
        u32 k = (((y <<= n) - 0x1000) >> 16) & 4;
        n += k;
        n += k = (((y <<= k) - 0x4000) >> 16) & 2;
        k = 14 - n + ((y <<= k) >> 15);
        return int((k << 1) + ((size >> (k + (TREEBIN_SHIFT - 1))) & 1));
    }

    /* How far a size is shifted to put the bits that pick the children of
     * its bin's tree at the top (dlmalloc's leftshift_for_tree_index, over
     * a signed index: `sar`, 0x124c6). derived name. */
    static int leftShiftForTreeIndex(int index)
    {
        return index == NTREEBINS - 1 ? 0 : 63 - ((index >> 1) + TREEBIN_SHIFT - 2);
    }

    /* The head's in-use bits (dlmalloc's PINUSE_BIT and CINUSE_BIT). */
    enum { PREVIOUS_IN_USE = 1, IN_USE = 2, IN_USE_BITS = 3 };

    /* A chunk's header alone (derived name): the allocator's empty top
     * is one (0x12211: no size, both in-use bits set). */
    struct ChunkHeader {
        u64 prevFoot;
        u64 head;
    };

    /* An object the allocation asks, through its slot 2, before taking a
     * page from the server (0x129c1); none from the constructor. derived
     * name. */
    void *listener;
    u32 treemap; /* derived name: a bit for each tree bin in use */
    u8 unknown1c[4];
    void *pointer20;                     /* derived name; none from the constructor */
    Chunk *top;                          /* derived name */
    u64 topSize;                         /* derived name */
    TreeChunk *treebins[32];             /* derived name */
    SingleBlockAllocator blockAllocator; /* derived name; the constructor builds it in place */
    AllocatorBase *server;               /* derived name */
    ChunkHeader emptyTop;                /* derived name */
    Page pages;                          /* derived name: the ring's sentinel */
    u64 totalBlockBytes;                 /* derived name */
    u64 totalPayloadBytes;               /* derived name */
};

/* Primary slots 13, 14, 15, 18 and 21 (interface slots 2, 3, 4, 7 and 10),
 * each run under the spinning mutex at +0x10; reached through the second
 * base by the thunks 0x32d0, 0x3490, 0x3570, 0x3130 and 0x3700 (slot 18,
 * 0x2f10, and slot 21 are the class's members, their thunks emitted with
 * them). Slot 15
 * stores its limit at +0xb50 and returns 0. */
void FUN_00003140(TwoBaseAllocator *self);            /* derived name */
void FUN_000032e0(TwoBaseAllocator *self, int value); /* derived name */
int FUN_000034a0(TwoBaseAllocator *self, u64 limit);  /* derived name */

/* The filter TwoBaseAllocator's slot 7 (0x2f10) walks its base allocator
 * through (0x301d): the large blocks the allocator itself holds, sorted
 * (FUN_00001630 fills them), are left out, every other block is handed on
 * to the caller's callback with pool 0. derived names. */
struct MemoryWalkFilter000015c0 /* derived name */
{
    /* The blocks of the free lists given, the ones in use and the free
     * ones, counted, gathered into an array from the allocator (each
     * block's memory, or the block itself when it has none of its own
     * apart) and sorted (0x1630). */
    MemoryWalkFilter000015c0(AllocatorBase *allocator, FreeList *const *freeLists, int numFreeLists,
                             MemoryWalkCallback callback, void *param);

    AllocatorBase *allocator; /* derived name */
    void **ownBlocks;         /* derived name */
    int numOwnBlocks;         /* derived name */
    MemoryWalkCallback callback;
    void *callbackParam;
};

/* The default allocator over the system heap (derived name; Havok's
 * hkMallocAllocator keeps one): a pointer to the static instance 0x57b7b00
 * (func_00004b30.cpp), read by the walk 0x2f10 for its filter's blocks. */
extern AllocatorBase *D_16dc138;

void FUN_000015c0(void *start, unsigned long size, bool allocated, int pool,
                  void *param); /* derived name */

/* A reference-counted allocator of 4096-byte pages (vtable address point
 * 0x168e8f0; constructor FUN_000195c0: a lock at +0x10, an array of every
 * page at +0x20, an array of free pages at +0x30, the peak of the bytes in
 * use at +0x40; FUN_00019640 allocates the pages, 128-byte aligned, and adds
 * each to both arrays). Slot 5 (0x198a0) hands out pages, growing by at
 * least slot 9's amount, and updates the peak from slot 7; slot 6 (0x199f0)
 * takes them back; slot 8 (0xb670) returns the peak. */
class PageAllocator : public hkReferencedObject /* derived name */
{
  public:
    enum { PAGE_SIZE = 4096 }; /* derived name */

    virtual void FUN_000198a0(void **pagesOut, int numPages);    /* vtable slot 5; derived name */
    virtual void FUN_000199f0(void *const *pages, int numPages); /* vtable slot 6; derived name */
    virtual int FUN_00019b30() const;                            /* vtable slot 7; derived name */
    virtual int FUN_0000b670() const;                            /* vtable slot 8; derived name */
    virtual int FUN_00019b50() const;                            /* vtable slot 9; derived name */
    virtual void FUN_00019b60();                                 /* vtable slot 10; derived name */
    /* Slot 11 (0x19c80): the statistics from slots 9, 7 and 8, every
     * page free counted as available, the largest block a page. derived
     * name. */
    virtual void FUN_00019c80(MemoryStatistics &statistics) const; /* derived name */

    /* 0x195c0 (the game builds one at 0xe996d5 and 0xea4fdf): the lock
     * with no spin count, no pages, a zero peak, then the initial pages
     * when a size is given. */
    PageAllocator(int initialBytes);

    /* Out of line (0x19780, slot 0; the deleting one 0x19730, slot 1,
     * before it): every page given back to the thread's heap, then the
     * members. */
    virtual ~PageAllocator();

    /* The class allocator, inline: the thread's heap (0xea4fb2). */
    static void *operator new(unsigned long numBytes);

    /* The reference-counted class delete (freeReferencedObject). */
    static void operator delete(void *object, unsigned long numBytes);

    /* A page's header (derived names): the allocator it came from at +0x10
     * (0x196a9). */
    struct Page {
        u8 unknown0[0x10];
        PageAllocator *allocator;
    };

    /* Pages for numBytes more (0x19640): each a 128-byte aligned block of
     * the thread's heap, its header pointing back here, added to every
     * page and to the free ones. derived name. */
    void FUN_00019640(int numBytes);

    hkCriticalSection lock;    /* derived name */
    hkArray<void *> pages;     /* derived name */
    hkArray<void *> freePages; /* derived name */
    int peakBytesInUse; /* derived name; slot 8 returns it; the deleting destructor frees 0x48 */
};

/* The memory system (derived name): a polymorphic object whose instance
 * the global at 0x57b7ba0 holds. The startup at 0x11c3 installs it through
 * FUN_00006c40 and the shutdown at 0x17ae6 clears it; FUN_00006c50 returns
 * it to the callers of its slots (13 at 0x7350, 17 at 0xecb6, 4 at 0x8f5c5,
 * and the game code at 0xe993e5). */
/* hkHardwareInfo (the name its singleton record's string at 0x14c3f06
 * gives, the record built at 0x8fdc0): 0x18 bytes from the thread's heap,
 * created by 0x8faf0 and filled by 0x8fb30; the slot at 0x57c8728 holds the
 * instance. The count at +0xc is what a job queue's construction info takes
 * as its thread count. */
class hkHardwareInfo : public hkReferencedObject
{
  public:
    hkHardwareInfo(); /* out of line, 0x8fb30 */

    /* The class allocator inline, the thread heap's slot 2 called in
     * place (0x8faf6), where hkReferencedObject's goes through
     * FUN_0000bcc0. */
    static void *operator new(unsigned long numBytes);

    /* The processor's features (derived names), each a bit of the word at
     * +0x10 read from a CPUID leaf (0x8fbcd to 0x8fd7a): leaf 1's edx and
     * ecx, the extended leaf 0x80000001's ecx and leaf 7's ebx; bit 23 is
     * set before any is read. */
    enum CpuFeature {
        CPU_CX8 = 1 << 0,
        CPU_CX16 = 1 << 1,
        CPU_CMOV = 1 << 2,
        CPU_CLFLUSH = 1 << 3,
        CPU_PCLMULQDQ = 1 << 4,
        CPU_MOVBE = 1 << 5,
        CPU_POPCNT = 1 << 6,
        CPU_LZCNT = 1 << 7,
        CPU_F16C = 1 << 8,
        CPU_FMA = 1 << 9,
        CPU_AES = 1 << 10,
        CPU_MMX = 1 << 11,
        CPU_AVX = 1 << 12,
        CPU_AVX2 = 1 << 13,
        CPU_SSE = 1 << 14,
        CPU_SSE2 = 1 << 15,
        CPU_SSE3 = 1 << 16,
        CPU_SSSE3 = 1 << 17,
        CPU_SSE41 = 1 << 18,
        CPU_SSE42 = 1 << 19,
        CPU_BMI1 = 1 << 21,
        CPU_BMI2 = 1 << 22,
        CPU_DEFAULT = 1 << 23
    };

    int numThreads;  /* derived name */
    u32 cpuFeatures; /* derived name */
    u8 unknown14[4];
};

extern hkHardwareInfo *D_57c8728; /* hkHardwareInfo's singleton instance */

/* Its create function, the singleton record's (0x8faf0). derived name. */
hkReferencedObject *FUN_0008faf0(); /* derived name */

/* hknpGlobals (the name its singleton record's string at 0x14caf6c gives,
 * the record built at 0x1760c0, instance pointer 0x57c8818): 0x100 bytes
 * from the thread's heap, created by 0x175f30 and built by 0x175f70, which
 * stores the vtable 0x16a5aa0 (no type info). */
class hknpGlobals : public hkReferencedObject
{
  public:
    hknpGlobals(); /* out of line, 0x175f70 */

    /* Slot 0 (0x175e30): the directions given back; the triangle at +0x10
     * is storage the constructor builds a shape in (0x78270), not a
     * member, and nothing destroys it. */
    virtual ~hknpGlobals();

    /* The class allocator inline, as hkHardwareInfo's (0x175f36). */
    static void *operator new(unsigned long numBytes);

    /* The reference-counted delete (the deleting destructor 0x175e90,
     * slot 1). */
    static void operator delete(void *object, unsigned long numBytes);

    /* The triangle shape built in place in its own storage (0x78270, the
     * globals' first member, before the directions), the prototype each
     * in-place triangle copies (0x78160); nothing destroys it. derived
     * names. */
    struct TriangleShapePrototype {
        TriangleShapePrototype()
        {
            new (buffer) hknpTriangleShape(1);
        }

        Vec4 buffer[14];
    } triangleShapeStorage;

    /* 49 unit directions, the 7 by 7 grid the constructor maps through
     * 0xc05b0 (16-byte elements, grown by 0xb40). derived name. */
    hkArray<hkVector4> directions;
};

extern hknpGlobals *D_57c8818; /* hknpGlobals's singleton instance */

/* A unit direction from two coordinates in [0, 1] (0xc05b0, in the later
 * generation's stretch, D22; the globals' constructor maps a 7 by 7 grid of
 * them). derived name. */
void FUN_000c05b0(const hkVector4 &coordinates, hkVector4 &directionOut); /* derived name */

/* A run of vertices for the convex hull's build (derived names, after
 * Havok's hkStridedVertices): the first vertex, the count and the bytes
 * from one to the next, set from an array of vectors (the sphere's slot 29
 * stores the three on its stack, 0x3c81a). */
struct hkStridedVertices /* derived name */
{
    hkStridedVertices(const hkArrayBase<hkVector4> &vertices)
    {
        set(vertices.data, vertices.getSize());
    }

    void set(const hkVector4 *newVertices, int newNumVertices)
    {
        vertices = reinterpret_cast<const float *>(newVertices);
        numVertices = newNumVertices;
        striding = sizeof(hkVector4);
    }

    const float *vertices; /* derived name */
    int numVertices;       /* derived name */
    int striding;          /* derived name */
};

/* A convex shape built from vertices with a convex radius under the
 * settings (0x44710; the box's 0x451e0, the wheel shape 0x178620 and the
 * game call it). derived name. */
class hknpConvexShape *FUN_00044710(const hkStridedVertices &vertices, float convexRadius,
                                    const ConvexBuildConfig000451e0 &config); /* derived name */

/* The convex polytope of the vertices under a convex radius (0x1522a0; the
 * builder above calls it at 0x44c07): null for no vertices, for a negative
 * radius and for a hull under two dimensions. derived name. */
class hknpConvexPolytopeShape *
FUN_001522a0(const hkStridedVertices &vertices, float convexRadius,
             const ConvexBuildConfig000451e0 &config); /* derived name */

/* A reference-counted convex hull (derived names; the class takes its name
 * from the file hkgpConvexHull.cpp, whose assert FUN_000b8d50 cites, in the
 * later generation's stretch, D22): built and destroyed out of line (the
 * constructor 0xb3490 stores the vtable address point 0x16a3be0 and
 * allocates its 0x1f0-byte data, the destructor 0xb3670 frees it and
 * releases the object at +0x20), the data behind the pointer at +0x10 (the
 * homed FUN_000b8d50 reads the data's flags at +0x1ec and +0x1ee and its
 * dimension at +0x1e0, which FUN_000b8a80 returns). hknpConvexPolytopeShape's
 * builder (0x152593, 0x1527f8, 0x152866) compares the count at +0x38 against
 * its vertex limit (at most 252) and reduces the hull with FUN_000b4e50 when
 * it is over; it walks the triangles from the first (FUN_000b6d10, the
 * pointer at +0x48 of the data) and reads each one's three vertices
 * (FUN_000b6d20, the pointers from +0x10 of the triangle) into positions
 * (0xbc840). */
struct hkgpConvexHullVertex; /* derived name */
struct hkgpConvexHullTriangle;

/* An edge's neighbour: the triangle with the neighbour's edge in the
 * pointer's two low bits (0xb0660, 0xb07d5). derived names. */
struct hkgpConvexHullLink /* derived name */
{
    hkUlong value;

    hkgpConvexHullTriangle *getTriangle() const
    {
        return reinterpret_cast<hkgpConvexHullTriangle *>(value & ~hkUlong(3));
    }

    int getIndex() const
    {
        return int(value & 3);
    }
};

struct hkgpConvexHullTriangle /* derived name */
{
    hkgpConvexHullTriangle *next; /* derived name */
    void *unknown8;
    hkgpConvexHullVertex *vertices[3]; /* derived name */
    hkgpConvexHullLink links[3];       /* derived name */
    u8 unknown40[0x18];
    s32 plane; /* derived name */
};

/* A block of a hull's pool (derived names): its storage, then the links
 * of the pool's list of blocks; freed whole to the heap. */
template <int STORAGE>
struct hkgpConvexHullBlock /* derived name */
{
    /* Freed to the heap at the block's size. */
    static void operator delete(void *block, unsigned long numBytes)
    {
        hkContainerHeapAllocator::get().blockFree(block, int(numBytes));
    }

    u8 storage[STORAGE];
    hkgpConvexHullBlock *prev;
    hkgpConvexHullBlock *next;
    u8 unknownEnd[8];
};

/* The blocks' list unlinked from its head and each block freed (twice in
 * the reset, 0xaeb40 and 0xaebc0). derived name. */
template <int STORAGE> inline void freeBlocks(hkgpConvexHullBlock<STORAGE> *&head)
{
    while (hkgpConvexHullBlock<STORAGE> *block = head) {
        if (block->prev) {
            block->prev->next = block->next;
        } else {
            head = block->next;
        }
        if (block->next) {
            block->next->prev = block->prev;
        }
        delete block;
    }
}

struct hkgpConvexHullData /* derived name */
{
    /* Reset (0xaeb20; the constructor 0xaed70 runs it with false): both
     * pools' blocks freed, the counts and arrays emptied, the bounds empty,
     * the frames identity, no dimension; the vector at +0x100 cleared
     * unless asked to keep it. derived name. */
    void FUN_000aeb20(bool keep100);

    /* The faces' vertices (0xb02b0; 0xbce90 passes its own arguments on):
     * the count of each face, then every face's indices, the source's or
     * the hull's own; the number of faces. derived names. */
    int FUN_000b02b0(hkArray<int> &verticesPerFaceOut, hkArray<int> &indicesOut,
                     bool useSourceIndices, bool startAtLargestCorner);

    /* By value: 0xb0414 reads it ahead of the append's test. derived name. */
    int getNumVertices() const
    {
        return numVertices;
    }

    u8 unknown0[0x28];
    hkgpConvexHullBlock<0xa08> *vertexBlocks;    /* derived name */
    hkgpConvexHullVertex *firstVertex;           /* derived name */
    s32 numVertices;                             /* derived name */
    hkgpConvexHullBlock<0x1008> *triangleBlocks; /* derived name */
    hkgpConvexHullTriangle *firstTriangle;       /* derived name */
    s32 numTriangles;                            /* derived name */
    hkArray<u8> array58;                         /* derived name */
    hkArray<u8> array68;                         /* derived name */
    hkArray<u8> array78;                         /* derived name */
    Vec4 vector90;                               /* derived name */
    Vec4 vectorA0;                               /* derived name */
    hkAabb aabbB0;                               /* derived name */
    hkAabb aabbD0;                               /* derived name */
    Vec4 vectorF0;                               /* derived name */
    Vec4 vector100;                              /* derived name */
    Vec4 vector110;                              /* derived name */
    Vec4 vector120;                              /* derived name */
    void *pointer130;                            /* derived name */
    void *pointer138;                            /* derived name */
    hkMatrix3 frame140;                          /* derived name */
    Vec4 vector170;                              /* derived name */
    Vec4 vector180;                              /* derived name */
    hkMatrix3 frame190;                          /* derived name */
    Vec4 vector1c0;                              /* derived name */
    Vec4 vector1d0;                              /* derived name */
    s32 dimension;                               /* derived name */
    s32 value1e4;                                /* derived name */
    s32 value1e8;                                /* derived name */
    hkBool flag1ec;                              /* derived name */
    hkBool flag1ed;                              /* derived name */
    hkBool flag1ee;                              /* derived name */
};

class hkgpConvexHull /* derived name */ : public hkReferencedObject
{
  public:
    /* The build's settings (0xb3440: two flags clear, 0.99999 at +4, the
     * flags from +8 clear but for +9 and +0xb). derived names. */
    struct BuildConfig {
        BuildConfig();

        hkBool flag0;
        hkBool flag1;
        float value4;
        hkBool flag8;
        hkBool flag9;
        hkBool flagA;
        hkBool flagB;
        hkBool flagC;
        hkBool flagD;
        hkBool flagE;
    };

    /* The settings of a move of the hull's planes (0xb3470: 1, 0.00001 and
     * 0; hknpConvexPolytopeShape's builder sets 2 at 0x15280f to shrink and
     * its own setting's third float at 0x15281f). derived names. */
    struct ExpandConfig {
        ExpandConfig();

        int unknown0;
        float unknown4;
        float unknown8;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    /* The hull of the vertices (0xb3950): its dimension, 3 for a solid.
     * derived name. */
    int FUN_000b3950(const hkStridedVertices &vertices, const BuildConfig &config);

    /* The hull's triangles into a geometry (0xbcee0): the source, the
     * geometry, the material and a flag. derived name. */
    hkResult FUN_000bcee0(int source, hkGeometry &geometryOut, int material, bool flag);

    /* The hull moved out by a distance (0xb8d50, homed in hkgpConvexHull.cpp;
     * the geometry build 0x1698f0 calls it for a positive radius). derived
     * name. */
    void FUN_000b8d50(float distance);

    int FUN_000b6bf0() const;                     /* derived name */
    int FUN_000b8a80() const;                     /* derived name */
    hkgpConvexHullTriangle *FUN_000b6d10() const; /* derived name */
    hkgpConvexHullVertex *FUN_000b6d20(const hkgpConvexHullTriangle *triangle,
                                       int index) const; /* derived name */

    /* The members hknpConvexPolytopeShape's builder calls (0x1522a0), their
     * types as its call sites set and read them. derived names: the triangle
     * after one in the pool's list (0xb6d00), a vertex's position (0xbc840),
     * the hull simplified within an error and a vertex count (0xb4e50), its
     * second step for a solid (0xb6d50), whether it has mass properties
     * (0xbc7d0), a new hull like this one (0xb3700), the hull moved out by a
     * distance, the distance reached (0xb9f20), the frame and the inertia
     * about the principal axes (0xbcc20) and the volume (0xbca50). */
    hkgpConvexHullTriangle *FUN_000b6d00(const hkgpConvexHullTriangle *triangle) const;
    Vec4 FUN_000bc840(const hkgpConvexHullVertex *vertex) const;
    void FUN_000b4e50(float error, int maxVertices);
    void FUN_000b6d50(float error);
    bool FUN_000bc7d0() const;
    hkgpConvexHull *FUN_000b3700() const;
    float FUN_000b9f20(float distance, const ExpandConfig &config);
    void FUN_000bcc20(hkTransform &majorFrameOut, Vec4 &inertiaOut) const;
    float FUN_000bca50() const;

    /* The hull out into arrays (0x152925 to 0x152955): the positions
     * (0xb9dd0), the number of vertices of each face and all their indices
     * (0xbce90, which hands them to the data 0xb02b0) and the planes
     * (0xbcdc0). derived names. */
    void FUN_000b9dd0(int source, hkArray<Vec4> &positionsOut) const;
    int FUN_000bce90(int source, hkArray<int> &verticesPerFaceOut, hkArray<int> &indicesOut,
                     bool startAtLargestCorner) const;
    void FUN_000bcdc0(hkArray<Vec4> &planesOut) const;

    hkgpConvexHullData *data; /* derived name */
    void *unknown18;
    /* Released through its slot 1 by the destructor. derived name. */
    hkReferencedObject *userObject;
};

/* A triangle shape built in a buffer of its own (derived names): the
 * globals' prototype copied in, its convex radius set (0x78160, out of
 * line; the callers from 0x6ec63 build one on their stacks). */
struct InplaceTriangleShape00078160 /* derived name */
{
    InplaceTriangleShape00078160(float convexRadius);

    hknpTriangleShape *getTriangleShape()
    {
        return reinterpret_cast<hknpTriangleShape *>(buffer);
    }

    Vec4 buffer[14];
};

/* Its create function, the singleton record's (0x175f30). derived name. */
hkReferencedObject *FUN_00175f30(); /* derived name */

/* The other singletons' create functions (each record's second field) and
 * the instance pointers not declared with their classes: */
/* hkProcessFactory, the singleton registered by that name (the string at
 * 0x14cbab3; record 0x57c88f0 filled by 0x183f90, instance pointer
 * 0x57c88e8): 0x28 bytes from the thread's heap (0x183f29), vtable 0x16a6530
 * (no type info; slots 0 and 1 its destructors 0x183db0 and 0x183d60). */
class hkProcessFactory : public hkReferencedObject
{
  public:
    /* 24-byte entries, each releasing its string at +0 (0x183e53). derived
     * name. */
    struct Entry {
        hkStringPtr name; /* derived name */
        u8 unknown8[0x10];
    };

    /* A zero int, an empty array and a lock of 2000 spins (0x183f00). */
    hkProcessFactory() : unknownC(0), lock(new hkCriticalSection(2000)) {}

    /* The lock deleted, then the entries (0x183db0); the deleting
     * destructor is 0x183d60. */
    virtual ~hkProcessFactory();

    /* The class allocator: a block of the thread's heap (defined beside the
     * router). */
    static void *operator new(unsigned long numBytes);
    static void operator delete(void *object, unsigned long numBytes);

    int unknownC;            /* in the base's tail padding */
    hkArray<Entry> entries;  /* derived name */
    hkCriticalSection *lock; /* derived name; freed at 0x10 bytes (0x183e2b) */
};

extern hkProcessFactory *D_57c88e8; /* hkProcessFactory's instance */
hkReferencedObject *FUN_00183f00(); /* hkProcessFactory's; derived name */
hkReferencedObject *FUN_001845b0(); /* hkVtableClassRegistry's; derived name */
hkReferencedObject *FUN_00184e80(); /* hkTypeInfoRegistry's; derived name */
hkReferencedObject *FUN_00184f40(); /* hkDefaultClassNameRegistry's; derived name */
class hkVersionPatchManager;
extern hkVersionPatchManager *D_57c89b8; /* hkVersionPatchManager's instance */
hkReferencedObject *FUN_00199f80();      /* hkVersionPatchManager's; derived name */
extern hkSerializeDeprecated *D_57c89e0; /* hkSerializeDeprecated's instance */
hkReferencedObject *FUN_0019a5f0();      /* hkSerializeDeprecated's; derived name */

/* A job queue's hardware setup (derived names: no string names the
 * struct): the thread count from the hardware info, an empty list of the
 * thread id lists at +0x10 (16-byte elements, arrays of their own). The
 * queue keeps one at +0x60, built inline (0x56df). */
struct hkJobQueueHwSetup /* derived name */
{
    hkJobQueueHwSetup()
    {
        unknown0 = 1;
        numCpuThreads = D_57c8728->numThreads;
        unknown8 = 0;
        unknown4 = true;
    }

    /* Out of line (0x4b80; the queue's constructor calls it, 0x57b1), the
     * compiler's own body: the first 16 bytes as one copy, then the lists
     * through hkArray's assignment. */
    hkJobQueueHwSetup &operator=(const hkJobQueueHwSetup &other);

    int unknown0;
    hkBool unknown4;
    int unknown8;
    int numCpuThreads;               /* derived name */
    hkArray<hkArray<int>> threadIds; /* derived name */
};

/* A job queue's construction info (derived names), built by its
 * constructor (0x5640, the setup's inline) on the game's stack at 0xe997c8
 * and handed to the queue's constructor 0x56c0 after the game sets the
 * count at +0x20 (15). */
struct JobQueueCinfo /* derived name */
{
    JobQueueCinfo();

    hkJobQueueHwSetup hwSetup; /* derived name */
    int maxNumJobTypes;        /* derived name */
};

/* A worker thread pool's construction info (derived names: no string names
 * the struct). Its constructor (0x6d20) gives one thread, no hardware
 * thread ids, a 128 KiB stack and the name "HavokWorkerThread" (0x14b2cb5);
 * the game builds one on its stack at 0xe996eb and sets four threads and
 * the field at +0x1c (0 again) before it creates the pool. */
struct WorkerThreadPoolCinfo /* derived name */
{
    WorkerThreadPoolCinfo();

    int numThreads;                 /* derived name */
    hkArray<int> hardwareThreadIds; /* derived name */
    int stackSize;                  /* derived name */
    int unknown1c;
    const char *threadName; /* derived name */
};

struct hkMemoryRouter;

/* Slots 4 and 5 (the memory system's 0xc590 and 0xc810, vtable address
 * point 0x168d690): a thread's router set up under a name and the flags,
 * and taken down; the worker thread context (0x8f5c5, 0x8f621) passes 3.
 * Slots 6 to 12 are the memory system's (0xd230 to 0xd2b0), not read
 * here. derived names. */
/* A pair of ints (derived names): the memory system's constructor
 * builds one at its +0x10 from (0, 32768) with its constructor 0x6c30;
 * the game (0xe9963f) builds one on its stack from (1048576, 32768) and
 * hands it to the memory setup FUN_00001140, which passes it to the memory
 * system's slot 2. */
struct SizePair00006c30 {
    /* Out of line (0x6c30). */
    SizePair00006c30(int first, int second);

    s32 first;
    s32 second;
};

/* The memory system's interface and the free-list memory system over it
 * (0xc270's class); both defined after hkMemoryRouter, which the second
 * holds. */
class hkMemorySystem;
class hkFreeListMemorySystem;

extern hkMemorySystem *D_57b7ba0;

/* The memory system the setup FUN_00001140 built, and the function that
 * takes its allocators down (derived names); the quit FUN_00017ab0 runs
 * both. */
extern hkFreeListMemorySystem *D_57b99e0;
extern void (*D_57b99e8)();
hkResult FUN_00017ab0();                   /* derived name */
void FUN_00006c40(hkMemorySystem *system); /* derived name */
hkMemorySystem *FUN_00006c50();            /* derived name */

/* A global state word (derived name) and its setter FUN_00006640: the
 * allocation paths at 0x2958 and 0x2bde (TwoBaseAllocator's: the byte count
 * of the object at +0x38, less the base at +0x20, against the value at
 * +0xb50) set it to 1 when the limit is reached. */
extern int D_57b7b18;
void FUN_00006640(int state); /* derived name */

/* The base system's initialised flag (derived name): the initialiser at
 * 0x98d0 returns at once when it is set and sets it at the end, the
 * shutdown at 0x9ad0 does nothing unless it is set and clears it, and
 * FUN_00009c10 returns it (tested by 0x9353a before a teardown walk). */
extern bool D_57b80c0;
bool FUN_00009c10(); /* derived name */

/* Primary slot 20 (interface slot 9): stores its int argument into the
 * global at 0x16dc128 under the spinning mutex at +0x10. */
void FUN_00002330(TwoBaseAllocator *self, int value); /* derived name */

/* Blocks with a 16-byte header before the payload (owner, size):
 * FUN_0000bc30 allocates through the allocator's slot 2 (blockAlloc),
 * FUN_0000bc60 reads the size back, FUN_0000bc70 finds the header. */
struct ArenaBlockHeader {
    AllocatorBase *owner;
    s32 size;
    /* For an aligned block (FUN_0000bba0): how far the payload lies past the
     * start of the block the allocator returned. derived name. */
    s32 alignmentOffset;
};

/* A block of size bytes with that header, owned by the allocator
 * (0xbc30; the string duplicate 0x180c0 and the error report call it).
 * derived name. */
void *FUN_0000bc30(AllocatorBase &allocator, int size); /* derived name */

/* The size the header of such a block records (0xbc60; the allocator
 * argument is not read). derived name. */
u64 FUN_0000bc60(const AllocatorBase *allocator, const void *payload); /* derived name */

/* A copy of a string in such a block of the thread's heap (0x180c0).
 * derived name. */
char *FUN_000180c0(const char *string); /* derived name */

/* The string library's free of such a duplicate, to the allocator given
 * (0x18090). derived name. */
void FUN_00018090(char *string, AllocatorBase &allocator); /* derived name */

/* Frees a block with that header through an allocator's slot 3, the header
 * included: its owner cleared first (0xbc80; called by hkStringPtr's
 * destructor 0xe5d0 with the router's heap). derived name. */
void FUN_0000bc80(AllocatorBase &allocator, void *payload); /* derived name */

/* An aligned block from an allocator's slot 2, the header before the
 * payload (0xbba0; six callers, 0x8f2a to 0x16d5fe). derived name. */
void *FUN_0000bba0(AllocatorBase &allocator, int numBytes, int alignment); /* derived name */

/* Frees an aligned block (FUN_0000bba0's: the header records the block's
 * size less its own 16 bytes and the payload's offset into the block)
 * through the allocator's slot 3: 0xbc00. derived name. */
void FUN_0000bc00(AllocatorBase &allocator, void *payload); /* derived name */

/* An allocator over one fixed buffer (derived name; vtable address point
 * 0x16a3470, slots 0 and 1 0x909a0 and 0x90930, slots 2 to 5 0x90b20 to
 * 0x90dc0): the buffer's start at +8 and end at +0x10, the end of what is in
 * use at +0x18 and the peak use at +0x28. Slot 9 (0x910a0) reports the
 * buffer size, the free and used bytes and the peak; slot 11 (0x910d0)
 * resets the peak to the current use. FUN_00091090, not a slot, tells
 * whether the whole buffer could hold a block of a size; the memory system's
 * wrapper at 0xd270 asks it of the allocator at its +0x100. */
class BufferAllocator : public AllocatorBase /* derived name */
{
  public:
    /* 0x908d0: no buffer yet, the free list empty over its own storage, the
     * lock with no spinning (the memory system builds one at its +0x100,
     * 0xc2dd). */
    BufferAllocator();

    /* Out of line (0x909a0, slot 0; 0x90930, slot 1): the lock destroyed,
     * the free list left as it is. */
    virtual ~BufferAllocator();

    void *blockAlloc(int numBytes); /* slot 2 (0x90b20); derived name */
    /* The allocation under the lock at +0x440 (0x90b70): slot 2 asks for
     * the rounded size exactly, slot 4 (0x90db0) lets the size it gets back
     * differ. derived names. */
    void *FUN_00090b70(int &numBytesInOut, bool exactSize);
    void blockFree(void *pointer, int numBytes); /* slot 3 (0x90d90); derived name */
    /* Slot 5 (0x90dc0): a block given back under the lock: the buffer's
     * end pulled back over it, and over the freed blocks that then end
     * there, when it ends where the buffer's use does; else merged into
     * the freed block before it or after it, or put among them in address
     * order. derived name. */
    void FUN_00008d80(void *pointer, int numBytes);
    bool FUN_00091090(int numBytes) const; /* derived name */
    /* The buffer handed over under the lock (0x90a10; the memory system's
     * slots 2 and 3 set it and clear it). derived name. */
    void FUN_00090a10(void *buffer, int numBytes);
    void getMemoryStatistics(MemoryStatistics &statistics) const; /* slot 9 (0x910a0) */
    void FUN_000910d0();                                          /* vtable slot 11; derived name */

    /* A freed block the allocation takes back (0x90b70 scans them from
     * the last for the smallest that fits). derived names. */
    struct FreeBlock {
        char *start;
        int numBytes;
    };

    /* The freed blocks, an array over 64 entries of its own storage that
     * the destructor does not give back (the array's members without its
     * destructor; the allocation removes a block with removeAtAndCopy,
     * 0x90cea). derived name. */
    struct FreeBlockList : public hkArrayBase<FreeBlock> {
        FreeBlockList() : hkArrayBase<FreeBlock>(storage, 0, 64) {}

        FreeBlock storage[64];
    };

    char *bufferStart;        /* derived name */
    char *bufferEnd;          /* derived name */
    char *currentEnd;         /* derived name */
    int numAllocations;       /* derived name: counted by each allocation (0x90ccf, 0x90d21) */
    hkUlong peakUse;          /* derived name */
    FreeBlockList freeBlocks; /* derived name */
    hkCriticalSection lock;   /* derived name */
};

struct hkMemoryRouter;

/* Slot 13 of the memory system's vtable: with a thread allocator per
 * thread (flags bit 2), runs slot 13 of the router's one. derived name. */
void FUN_0000d080(hkFreeListMemorySystem *self, hkMemoryRouter &router); /* derived name */

void FUN_0000d0a0(hkFreeListMemorySystem *self); /* derived name */
/* Slots 6 and 7 of the memory system's vtable: hand an int to slot 4 of
 * the allocator interface at +0x20, and read slot 5 back as an int; 0
 * without one. derived names. */
int FUN_0000d230(hkFreeListMemorySystem *self, int value);     /* derived name */
int FUN_0000d250(hkFreeListMemorySystem *self);                /* derived name */
bool FUN_0000d290(hkFreeListMemorySystem *self, int numBytes); /* derived name */

/* Slot 8 of the memory system's vtable: whether its buffer allocator could
 * hold a block of a size. derived name. */
bool FUN_0000d270(hkFreeListMemorySystem *self, int numBytes); /* derived name */

/* Slot 20: hands an int to slot 9 of the allocator interface at +0x20, when
 * there is one. derived name. */
void FUN_0000d2c0(hkFreeListMemorySystem *self, int value); /* derived name */

/* A polymorphic class with an empty virtual destructor and the global
 * operator delete: its deleting destructor FUN_00021a00 (beside hkcdSimdTree's
 * code) is one shared body in slot 1 of 175 vtables, whose slot 0 is an
 * empty complete destructor (FUN_0003b640, FUN_000add50, FUN_001af750, ...). */
class PlainPolymorphic
{
  public:
    virtual ~PlainPolymorphic();
};

/* A reference-counted object, 0x50 bytes (vtable 0x16969d0, constructor
 * FUN_0003e840: takes a counted reference to the object at +0x10, stores the
 * int argument at +0x18 and +0x1c, clears the int at +0xc and the vector at
 * +0x30). The game code at 0xeaa625 sets +0xc to 1 through 0x3ea60;
 * 0x3ea80 returns the address of the vector. */

/* A body given a transform (0x5d6b0; the game's 0xea0a90 and 0xea1090
 * call it): nothing when it is the body's within epsilon, else the
 * rotation's quaternion taken, the transform set with the columns' w lanes
 * kept, the transform's update run with that orientation, the static body
 * moved signal fired for a body without a motion and the body changed
 * signal for any (as 0x5d330 for an orientation). derived names. */
void FUN_0005d6b0(hknpWorld *self, int bodyId, const hkTransform *transform,
                  int activation); /* derived name */

/* The body of an index given new velocities, the linear one and the
 * angular one (0x5dc50; 0x178545 passes the motion's linear velocity
 * again). derived name. */
void FUN_0005dc50(hknpWorld *self, int bodyId, const Vec4 &linearVelocity,
                  const Vec4 &angularVelocity); /* derived name */

/* The object whose FUN_00178580 the game calls (0xeb055f, 0xeb0e90): a
 * body's index at +0xc into the bodies of the world at +0x18 (derived
 * names). */
struct Object00178580 /* derived name */
{
    u8 unknown0[0xc];
    s32 index; /* derived name */
    u8 unknown10[8];
    hknpWorld *world; /* derived name */
    u8 unknown20[0x30];
    /* The linear velocity's change over the last step (0x178310). derived
     * name. */
    Vec4 acceleration;
};

void FUN_00178580(Object00178580 *self, const hkTransform *transform); /* derived name */

/* derived name: the body's angular velocity set to the one given, its
 * linear velocity kept, unless the motion's angular velocity in the world
 * already equals it within the constant table's tolerance (0x178460; the
 * game calls it at 0xeb059d, 0xeb0c79 and 0xeb0ef5). */
void FUN_00178460(Object00178580 *self, const Vec4 &angularVelocity);

/* derived name: the body's linear velocity set to the one given, its
 * angular velocity kept, the change over the step's time kept at +0x50;
 * when the motion already moves so within the constant table's tolerance,
 * only the body handed to the world's 0x4e0c0 when asked (0x178310; the
 * game calls it at 0xeb0590, 0xeb0c69 and 0xeb0ee7). */
void FUN_00178310(Object00178580 *self, const Vec4 &linearVelocity, const Vec4 &deltaTime,
                  bool activate);

/* A reference-counted object, 0x70 bytes (vtable 0x169ab20, constructor
 * FUN_0006bc50) holding arrays at +0x38 (16-byte elements, each releasing
 * the object at +8 of the element), +0x48 and +0x60. Its out-of-line
 * destructor (0x5a230) restores the vtable and frees the arrays; the
 * destructors of two derived classes (vtable 0x1699260 at 0x5a150, and
 * 0x5a14b's) end by running it. */
class RefArrays0005a230 : public hkReferencedObject /* derived name */
{
  public:
    /* What an event's slots get with it (0x5a535 to 0x5a555): the world, the
     * dispatcher's three pointers and which of the event's bodies the signal
     * is of (0x5a694). derived names. */
    struct EventInput {
        hknpWorld *world;
        void *pointer18;
        void *pointer20;
        void *pointer28;
        int bodyIndex;
    };

    /* 0x6bc50: over the world (stored at +0x10), the arrays sized from it
     * (the world builds it at 0x49594 and, under the derived class, at
     * 0x5a349). */
    RefArrays0005a230(hknpWorld *world);

    /* The destructor (0x5a230, its base variant, which stores the vtable
     * and frees the arrays; slot 0, 0x6b7c0, jumps to it and slot 1,
     * 0x6b7d0, calls it). */
    virtual ~RefArrays0005a230();

    /* The reference-counted class delete (freeReferencedObject; the
     * derived class's deleting destructor 0x5a150). */
    static void operator delete(void *object, unsigned long numBytes);

    /* A 16-byte entry (derived names): the next entry of its run, 0xffff
     * at the end, the type of event it is for, and a signal at +8 whose slots
     * take the input and the event (0x5a5f5, 0x5a5f8). */
    struct Entry {
        u16 next;
        u16 eventType;
        hkSignal2<const EventInput &, const hkCommand &> signal;
    };

    /* The signals of a run that are for the event's type fired (three times
     * in the dispatch: 0x5a565, 0x5a69b, 0x5a85a; 0x6b879, 0x6b9a5, 0x6bac5).
     * In line at every place at a cost of 285, over the inliner's 225 and
     * under the 325 of a function written inline (docs/DECISIONS-3.md
     * D174). derived name. */
    inline void fireRun(u16 first, const EventInput &input, const hkCommand &event)
    {
        for (u16 i = first; i != 0xffff; i = entries[i].next) {
            Entry &entry = entries[i];
            if (event.secondaryType == entry.eventType) {
                entry.signal.fire(input, event);
            }
        }
    }

    /* An event fired to the signals of one of its bodies, the body handed
     * over by value (its two words read as one, 0x6b984 and 0x6baa5) and
     * passed over beyond the bodies' runs (0x6b990, 0x6bab0). derived
     * name. */
    void fireBody(hknpEventBody body, int bodyIndex, EventInput &input, const hkCommand &event)
    {
        if (body.bodyId < u32(array48.getSize())) {
            input.bodyIndex = bodyIndex;
            fireRun(array48[body.bodyId], input, event);
        }
    }

    /* Slot 5 (0x6b820; the derived class's 0x5a3a0): an event handed to
     * the signals of every body (the run of body 0), then to each of its own
     * bodies', removals put off meanwhile and the runs put off given back.
     * derived name. */
    virtual void dispatchEvent(const hkCommand &event);

    /* A run of entries given back (0x6bd90; the dirty walks at 0x5a96b,
     * 0x5adbb and 0x5b1db): each entry's signal emptied, the run put at
     * the head of the free list. derived name. */
    void FUN_0006bd90(u16 first);

    /* Slot 6 (0x6c110): an event written to a stream by its type's
     * printer, with the world; the types without one print nothing.
     * derived name. */
    virtual void FUN_0006c110(const hkCommand &command, hkOstream &stream) const;

    /* Slot 7 (0x3b640, empty; the derived class's 0x5a9b0): the events put
     * off dispatched. derived name. */
    virtual void flushEvents() {}

    hknpWorld *world; /* derived name */
    /* Three pointers the constructor clears (0x6bcc3 to 0x6bcd3). derived
     * names. */
    void *pointer18;
    void *pointer20;
    void *pointer28;
    u16 freeHead;           /* derived name: the first free entry, 0xffff for none */
    hkArray<Entry> entries; /* derived name */
    /* Two arrays of 16-bit words, given back by the destructor (0x5a24b,
     * 0x5a284); the first sized by the constructor to the capacity of the
     * world's bodies, every word 0xffff. derived names. */
    hkArray<u16> array48;
    hkBool flag58; /* derived name: cleared by the constructor */
    u8 unknown59[7];
    hkArray<u16> array60;
};

/* Taken in line at every call whatever its cost, as the query dispatcher's two
 * dispatches are (docs/DECISIONS-3.md D174): the base holds the whole body in
 * line in the derived class's slot 5 (0x5a535 to 0x5a979) and twice in its slot
 * 7 (0x5aa1b to 0x5add1, 0x5ae2e to 0x5b1f1), and calls it nowhere but through
 * the vtable. LLVM 3.3 prices it at 1240 at the first of them and takes a hinted
 * function only under 325 (InlineCost.cpp:1132), so the keyword alone leaves a
 * call. */
FORCEINLINE void RefArrays0005a230::dispatchEvent(const hkCommand &event)
{
    EventInput input;
    input.world = world;
    input.pointer18 = pointer18;
    input.pointer20 = pointer20;
    input.pointer28 = pointer28;
    input.bodyIndex = 0;
    flag58 = true;
    fireRun(array48[0], input, event);
    /* The types to 8 name two bodies, 10 to 18 one (0x5a651, 0x5a82d). */
    if (event.secondaryType <= 8) {
        for (int i = 0; i < 2; i++) {
            fireBody(static_cast<const hknpBinaryBodyEvent &>(event).bodies[i], i, input, event);
        }
    } else if (event.secondaryType >= 10 && event.secondaryType <= 18) {
        fireBody(static_cast<const hknpUnaryBodyEvent &>(event).body, 0, input, event);
    }
    flag58 = false;
    for (int i = 0; i < array60.getSize(); i++) {
        FUN_0006bd90(array60[i]);
    }
    array60.clear();
}

/* The class built over it by hknpWorld's constructor (0x494ff) when the
 * world's construction info asks for it (+0x71): 0x90 bytes, two more
 * arrays (vtable 0x1699260, D14; destructors 0x5a0b0 and 0x5a150 end in
 * the base's 0x5a230). derived name after its constructor. */
class RefArrays0005a340 : public RefArrays0005a230 /* derived name */
{
  public:
    /* 0x5a340 */
    RefArrays0005a340(hknpWorld *world);

    /* Out of line (0x5a0b0, slot 0; 0x5a150, slot 1). */
    virtual ~RefArrays0005a340();

    /* Slot 5 (0x5a3a0): a trigger's or an activation's event counted on
     * the one kept for the same bodies, or kept; any other dispatched at
     * once as the base does. derived name. */
    virtual void dispatchEvent(const hkCommand &command);

    /* Slot 7 (0x5a9b0): the merged events dispatched as the base does, each
     * told what its count comes to, and none kept. derived name. */
    virtual void flushEvents();

    /* An event kept until the merged ones are dispatched, with the times it
     * was entered less those it was left (0x5a4c7, 0x5a81c). derived
     * names. */
    template <typename Event> struct MergedEvent {
        MergedEvent(const Event &event_, int count_) : event(event_), count(count_) {}

        Event event;
        int count;
    };

    hkArray<MergedEvent<hknpTriggerEvent>> triggerEvents;           /* derived name */
    hkArray<MergedEvent<hknpBodyActivationEvent>> activationEvents; /* derived name */
};

/* A reference-counted object of 0x58 bytes (vtable 0x168d5b0, D14: slots 5
 * to 13 its own) that hkBaseSystem's start (0x98d0) builds from its second
 * and third arguments, a report function and the object it is called with
 * by shape: a pointer map at +0x10 and an array of 4-byte elements at
 * +0x20, both given back by the destructors, and a critical section at
 * +0x48. */
/* What an error report is handed to: the message and the object given
 * with the function (derived name). */
typedef void (*ReportFunction0000b330)(const char *message, void *reportObject);

class Object0000b330 : public hkError /* derived name */
{
  public:
    /* 0xb330 */
    Object0000b330(ReportFunction0000b330 reportFunction, void *reportObject);

    /* The members' own destructors: the critical section, the array, the
     * map (0xb1a0, slot 0; the deleting destructor 0xb250, slot 1, holds
     * the same body). Inline, emitted with the vtable in the key
     * function's file, the constructor's: the executable holds the
     * complete destructor before the deleting one (cookbook 187). */
    inline virtual ~Object0000b330() {}

    /* Slot 5 (0xb7e0), the class's key function (func_0000b330.cpp): under
     * the critical section, a message of an id (the innermost section's
     * when -1) at or above the minimum level and enabled shown with the
     * name of its kind, a stack trace for an assert or an error; nonzero
     * for those two whether shown or not. derived name. */
    virtual int message(Message kind, int id, const char *description, const char *file, int line);

    /* Slot 6 (0xb390): an id enabled or disabled, under the critical
     * section: its entry taken out of the map, or a 1 put in. derived
     * name. */
    virtual void FUN_0000b390(int id, bool enabled);

    /* Slot 7 (0xb4a0): whether an id is enabled, under the critical
     * section: the map holds a nonzero value for an id that is not.
     * derived name. */
    virtual hkBool FUN_0000b4a0(int id);

    /* Slots 8 and 9: the minimum level set and read (the int at +0x40;
     * the bodies the linker kept, 0xb660 and 0xb670, are shared with
     * other classes' setter and getter of an int there). derived names. */
    virtual void FUN_0000b660(Message level);
    virtual Message FUN_0000b670();

    /* Slots 11 and 12 (0xb970, 0xba70): an id pushed on the array and the
     * last one dropped, each under the critical section. derived names. */
    virtual void FUN_0000b970(int id);
    virtual void FUN_0000ba70();

    /* The class allocator: a block of the thread's heap (0x99b7; defined
     * beside the router). */
    static void *operator new(unsigned long numBytes);
    /* The reference-counted class delete (freeReferencedObject). */
    static void operator delete(void *object, unsigned long numBytes);

    /* Slot 10 (0xb580): under the lock, the int at +0x40 cleared and the
     * map emptied, its storage kept. derived name. */
    virtual void FUN_0000b580();

    /* Slot 13 (0xb680): a message formatted into a local 8 KB buffer, the
     * text alone when it has neither id nor file, the file, line, what and
     * text when its id is 0 or -1, else with the id in hexadecimal too;
     * the buffer reported, then, when asked, the stack trace after a
     * heading, its two innermost frames left out. derived name. */
    virtual void FUN_0000b680(const char *what, int id, const char *description, const char *file,
                              int line, hkBool stackTrace);

    OwnedPointerMap map;                   /* derived name */
    hkArray<u32> array;                    /* derived name */
    ReportFunction0000b330 reportFunction; /* derived name */
    void *reportObject;                    /* derived name */
    Message minimumLevel;                  /* derived name */
    hkCriticalSection criticalSection;     /* derived name */
};

/* The 0x40-byte object hkVersionPatchManager's creator 0x199f80 builds
 * zeroed at its +0x10 (derived name): a string map, an array of 8-byte
 * elements and a string map whose values are strings it owns. Its
 * destructor is out of line (0x19a0b0). */
struct ClassVersionIndex0019a0b0 /* derived name */
{
    /* The owned strings freed to the thread's heap, then the members. */
    ~ClassVersionIndex0019a0b0();

    /* The class allocator: from the thread's heap (0x19a00b), and back to
     * it at the class's size (0x19a27e). */
    static void *operator new(unsigned long numBytes);
    static void operator delete(void *object, unsigned long numBytes);

    StringMap map0;          /* derived name */
    hkArray<void *> array18; /* derived name */
    StringMap ownedNames;    /* derived name */
};

/* A reference-counted object of 0x48 bytes (vtable 0x16a6820, D14, stored
 * by FUN_00199f80 and the out-of-line destructor 0x19a230), built by
 * hkVersionPatchManager's creator: the 0x40-byte index it owns at +0x10, an
 * array of 8-byte elements at +0x18, a pointer map over the containers'
 * heap at +0x28 and a critical section at +0x38. */
class Object0019a230 : public hkReferencedObject /* derived name */
{
  public:
    /* Out of line (0x19a230, slot 0; the deleting destructor 0x19a1e0, slot
     * 1, before it in the executable, cookbook 187): the index destroyed and
     * given back, then the members. */
    virtual ~Object0019a230();

    /* Inline in the creator FUN_00199f80: the members built, then the
     * index allocated and built (zeroed first, its members' constructors
     * after) and kept. */
    Object0019a230() : lock(0)
    {
        index = new ClassVersionIndex0019a0b0();
    }

    /* From the thread's heap (0x199fa7); the reference-counted class
     * delete (freeReferencedObject). */
    static void *operator new(unsigned long numBytes);
    static void operator delete(void *object, unsigned long numBytes);

    ClassVersionIndex0019a0b0 *index; /* derived name */
    hkArray<void *> array18;          /* derived name */
    OwnedPointerMap map28;            /* derived name */
    hkCriticalSection lock;           /* derived name */
};

/* A reference-counted object of 0x40 bytes (vtable 0x16a68d0, D14), the
 * cache hkPlatformObjectWriter's constructor builds in place (0x19aa7b):
 * two pointer maps and an array of loaded buffers. */
struct Layout00180ef0;

class Object0019a7c0 : public hkReferencedObject /* derived name */
{
  public:
    /* Inline (0x19aa74 to 0x19aac4): both maps and the array empty. */
    Object0019a7c0() {}

    /* Out of line (0x19a7c0, slot 0; the deleting destructor 0x19a770,
     * slot 1): every buffer given back through FUN_0019bb80, then the
     * members' own destructors. */
    virtual ~Object0019a7c0();

    /* From the thread's heap (0x19aa71); the reference-counted class
     * delete (freeReferencedObject). */
    static void *operator new(unsigned long numBytes);
    static void operator delete(void *object, unsigned long numBytes);

    /* A class's copy, made the first time (0x19a880, three calls from
     * the writer's object write 0x19aca0): deep-copied as an hkClass, kept,
     * and its member offsets computed under the layout given. derived
     * name. */
    hkClass *FUN_0019a880(const hkClass *klass, const Layout00180ef0 &layout);

    /* The classes copied, by original; the classes whose layout is done;
     * every copy made, each given back by the destructor. derived names. */
    OwnedPointerMapOf<const hkClass *, hkClass *> copies;
    OwnedPointerMap classesDone;
    hkArray<hkClass *> allCopies;
};

/* An object of 0x160 bytes with its own class allocator (vtable 0x169b450,
 * address point 0x169b460, D14; constructor FUN_000763a0) holding three
 * arrays at +0x10, +0x20 and +0x30, a block stream at +0x40 and an array
 * of 0x500-byte elements at +0x140 (count at +0x148), the pointer at
 * +0x150 set by its creators. A derived class (vtable 0x169b400,
 * constructor FUN_000768c0) adds nothing to destroy, so the linker folded
 * its destructors into these and both vtables share them. */
struct hknpConstraint;

/* An immediate constraint's solver data added (0xc5d40; the elements'
 * slot 6 calls it): the first argument the context's object at +0x10, then
 * the world, the constraint, the elements' array at +0x30, two of the first
 * element's streams and, when the world's flag at +0x4f0 is set, the
 * elements. derived names. */
void FUN_000c5d40(void *argument1, hknpWorld *world, hknpConstraint *constraint, void *argument4,
                  hkBlockStream *streamA, hkBlockStream *streamB, void *argument7);

class Elements000760c0 : public hkBaseObject /* derived name */
{
  public:
    /* FUN_000763a0: the arrays' storage reserved, the 0x500-byte elements
     * built (their streams reset over the two allocators the thread
     * context holds at +0x260 and +0x250) and the counts set. The context
     * comes first and the body does not read it. derived names. */
    Elements000760c0(void *context, void *allocator260, void *allocator250, int numElements,
                     int capacity20, int capacity10);

    /* The members' own destructors, the last first (0x760c0, after the
     * vtable is stored). Inline, emitted with the vtable in the key
     * function's file, slot 3's: the complete destructor 0x76060 is a
     * jump to it and the deleting one 0x76070 calls it (cookbook 441). */
    inline virtual ~Elements000760c0() {}

    /* From the thread's heap and back at the class's size, a null object
     * left alone (0x76081); the prepare-existing-pairs task takes its 0x160
     * bytes in place (0x1799ad). */
    static void *operator new(unsigned long numBytes);
    static void operator delete(void *object, unsigned long numBytes);

    /* An entry of the array at +0x30 (0x30 bytes), by the constructor's
     * reserve and the destructor's free (derived name). */
    struct Entry30 {
        u8 unknown0[0x30];
    };

    /* An element (derived names): five block streams. */
    struct Element {
        /* Out of line (0x76250; the class's destructor and constructor
         * call it): each stream's in-place blocks given back, the last
         * stream first. */
        ~Element();

        hkBlockStream slots[5];
    };

    /* Slot 3 of both vtables (0x76910), the class's key function: every
     * element's streams emptied, the second and third with the first
     * cache, the others with the second, then the stream at +0x40 with the
     * second. Slots 5 and 6 (0x76ed0, 0x77250) are declared below as
     * plain members, as their callers call them directly. derived names. */
    virtual void FUN_00076910(BlockCache *cacheA, BlockCache *cacheB);

    /* Slot 4 (0x769c0, +0x20): a manifold between two bodies, a material
     * for each and the contact's parameters taken, a solver record given
     * back (the character proxy's 0x177353 passes its contact's material
     * for both). derived name. */
    virtual void FUN_000769c0(int bodyIdA, int bodyIdB, const struct hknpManifold *manifold,
                              const struct hknpMaterial *materialA,
                              const struct hknpMaterial *materialB,
                              const struct ContactParams001771e0 *params,
                              struct Pair08Owner **recordOut);

    /* Slot 5 (0x76ed0): a cache written to the end of the first element's
     * second stream, the range it took filed at the grid cell of its two
     * bodies' cells; with more than one element the range is handed on as
     * a command instead. derived name. */
    void FUN_00076ed0(const Pair08Owner *cache);

    /* Slot 6 (0x77250): an immediate constraint between two bodies over a
     * constraint data built on the stack (with its immediate id when it has
     * one), its flags or'ed in, its solver data added (0xc5d40) and the
     * world's constraint signal fired with it. derived name. */
    void FUN_00077250(int bodyIdA, int bodyIdB, hkpConstraintData *constraintData,
                      hknpImmediateConstraintId immediateId, u8 extraFlags);

    u8 unknown8[8];
    /* The caches' ranges by the grid cell of their two bodies (slot 5).
     * derived name. */
    hkArray<CacheRange000331a0> cacheGrid;
    /* The new pairs' output ranges by grid cell, the collide task's second
     * list (0x15ea30). derived name. */
    hkArray<CacheRange000331a0> array20;
    hkArray<Entry30> array30;  /* derived name */
    hkBlockStream stream40;    /* derived name */
    hkArray<Element> elements; /* derived name */
    /* The world's context pool the object works for, set by its creators
     * after the constructor (0x1799ee, the prepare task's pool; the derived
     * class's constructor, 0x768c0): its first context's world, cache and
     * command writer (0x77292, 0x76f80, 0x77089), the pool taken from and
     * given back by the pre-solve stage (0x50c93). derived name. */
    hknpWorldContextPool *simulationContext;
};

/* The derived class (vtable 0x169b400, the same seven slots): built once,
 * by FUN_0006c850 at 0x6cc19, over the simulation context it is given
 * (kept at +0x150), one element and room for one entry in each array; the
 * thread context it is also given is not read. derived names. */

/* The jacobians of a run of gathered constraints built (0xc5340, 0x9f1
 * bytes; the build task's sub-tasks): as 0xc5d40 takes them, the elements'
 * array at +0x30, two streams of the context's element and, when the
 * world's flag at +0x4f0 is set, the element. derived name. */
void FUN_000c5340(hknpWorldContextPool::Context *context, hknpWorld *world,
                  hknpConstraint *constraints, const ConstraintGather000c5e30 *gather, int first,
                  int last, void *argument7, hkBlockStream *streamA, hkBlockStream *streamB,
                  void *argument10); /* derived name */

class Elements000768c0 : public Elements000760c0 /* derived name */
{
  public:
    Elements000768c0(void *simulationContext, void *threadContext, void *allocator260,
                     void *allocator250);
    virtual ~Elements000768c0();
};

/* What the object keeps at +0x98, made on first use by its slot 7 (derived
 * name): 0xf8 bytes from the thread's heap, built by the out-of-line
 * constructor 0x18d640, which gives it the broad phase's tasks (the
 * per-layer update tasks, the collide tasks); 0x18d960 sets it up for a
 * step from its four arguments (the second's +0x1e0 and +0x10 read). */
class BroadPhaseLayers00142a40;

/* What the broad phase's tasks work on (derived names), the head of
 * BroadPhaseTasks0018d640: the world's context pool, the trees by layer at
 * +8 and the body manager at +0x10 (0x18d0c9), the stream the new pairs
 * are appended to at +0x18 (0x18d53b). */
struct BroadPhaseTaskData0018d050 /* derived name */
{
    hknpWorldContextPool *contextPool; /* derived name */
    BroadPhaseLayers00142a40 *layers;  /* derived name */
    hknpBodyManager *bodyManager;      /* derived name */
    hkBlockStream *newPairs;           /* derived name */
};

/* An entry 0x18d960 builds on its stack to sort (derived names): a layer
 * and the key it is sorted by, the number of boxes in its tree. The layer is
 * an int: it is widened with its sign (0x18db59). */
struct SortEntry0018d960 /* derived name */
{
    int layer;
    int key;
};

/* The entries' order, the larger key first. derived name. */
struct KeyGreater0018d960 /* derived name */
{
    bool operator()(const SortEntry0018d960 &a, const SortEntry0018d960 &b) const
    {
        return a.key > b.key;
    }
};

/* A second entry 0x18d960 builds on its stack to sort (derived names), 16
 * bytes: a layer pair's index, its two layers and the key it is sorted by,
 * the number of boxes in both layers' trees (0x18dca0 to 0x18dcd9). */
struct PairSortEntry0018d960 /* derived name */
{
    int index;
    int layerA;
    int layerB;
    int key;
};

/* The entries' order, the larger key first. derived name. */
struct PairKeyGreater0018d960 /* derived name */
{
    bool operator()(const PairSortEntry0018d960 &a, const PairSortEntry0018d960 &b) const
    {
        return a.key > b.key;
    }
};

class BroadPhaseTasks0018d640 : public BroadPhaseTaskData0018d050 /* derived name */
{
  public:
    BroadPhaseTasks0018d640();

    static void *operator new(unsigned long numBytes);
    /* The thread's heap (the owner's destructor, 0x140f13). */
    static void operator delete(void *object, unsigned long numBytes);

    /* Out of line (0x18d880, called by the owner's destructor at 0x140ef1
     * before it frees the 0xf8 bytes): every task deleted, the three
     * single ones first. */
    ~BroadPhaseTasks0018d640();

    /* The head set up for a step and the step's tasks added to the arrays
     * with their dependencies (0x18d960): the dirty bodies' update when
     * bodies are marked, the finish, the layers' updates and the collide
     * tasks, each list with the fullest trees first, and the export of the
     * new pairs. derived names. */
    void FUN_0018d960(hknpWorld *world, hknpWorldContextPool *pool, hkBlockStream *pairsOut,
                      RefArrays1698f80 *arrays);

    /* The constructor's tasks (derived names): the dirty bodies' update, the
     * update of each of eight layers (with the layer, 0 to 7), the export
     * of new pairs, the finish, and sixteen collide tasks (with their
     * index). */
    hknpBroadPhaseUpdateDirtyBodiesTask *updateDirtyBodiesTask;
    hknpBroadPhaseUpdateLayerTask *updateLayerTasks[8];
    hknpBroadPhaseExportNewPairsTask *exportNewPairsTask;
    hknpBroadPhaseUpdateFinishedTask *updateFinishedTask;
    BroadPhaseCollideTask *collideTasks[16];
};

/* The object is the broad phase's trees by layer (BroadPhaseLayers00142a40,
 * below: its slot 4 marks bodies, slot 5 is the update 0x142bb0). */
class BroadPhaseLayers00142a40;

/* Reads the processor's time-stamp counter (rdtscp, edx:eax joined into 64
 * bits); its only caller is FUN_00092200, whose caller (0xdb64) mixes the
 * low half into a random seed with the time and a process value. */
u64 FUN_00184cf0(); /* derived name */

/* The tick counter (0x92200, a jump to FUN_00184cf0). derived name. */
u64 FUN_00092200(); /* derived name */

struct Layout00180ef0 {
    /* Out of line: the host's rules (0x180ee0), the rules given
     * (0x180ef0). */
    Layout00180ef0();
    Layout00180ef0(const LayoutRules00180ef0 &rules_);

    /* A class's member offsets computed under the rules unless the map
     * already holds the class (0x180f00, called at 0x19a91e and 0x19b05b
     * with recurse 1). derived name. */
    void FUN_00180f00(hkClass &klass, PointerMap &classesDone, int recurse) const;

    LayoutRules00180ef0 rules;
};

/* A binary packfile of an object saved to a writer (0x17da40, Havok's
 * hkSerializeUtil::savePackfile). derived name. */
hkResult FUN_0017da40(const void *object, const hkClass &klass, hkStreamWriter *writer,
                      const hkPackfileWriter::Options &optionsIn, void *userListener,
                      int saveOptions); /* derived name */

/* The host's rules (0x14cb8f6), which the loader's check (0x17dec0)
 * compares a packfile's with. derived name. */
extern const LayoutRules00180ef0 D_14cb8f6;

/* The Havok version string the packfiles' contents are written for
 * (0x19afc0). derived name. */
const char *FUN_0019afc0(); /* derived name */

/* An object graph deep-copied under its class (0x19b2b0, Havok's deep
 * copier: the copies already made by original, the vtable and type-info
 * registries and the copy flags, all null or zero from 0x19a8cf). derived
 * names. */
void *FUN_0019b2b0(const void *data, const hkClass &klass, PointerMap *previousCopies,
                   const void *vtableRegistry, const void *typeInfoRegistry,
                   int flags); /* derived name */

/* The member offsets of a class and, when recurse is set, of its members'
 * classes, computed in place under the rules; each class done is added to
 * the map (0x180f50). derived name. */
void FUN_00180f50(hkClass &klass, const LayoutRules00180ef0 &rules, PointerMap &classesDone,
                  int recurse); /* derived name */

/* The object copier (derived name, from hkObjectCopier.cpp, the home of
 * its neighbours 0x1a0890 and 0x1a0b40): a reference-counted object
 * (vtable address point 0x16a75e0) whose constructor 0x1a0840 copies the
 * source layout to +0xc and the target layout to +0x10, stores the flags
 * at +0x14 and sets +0x18 when the two byte orders differ. Slot 6
 * (0x1a0b20) tells whether a member of one layout can be copied to one of
 * the other. */
class hkObjectCopier : public hkReferencedObject /* derived name */
{
  public:
    /* 0x1a0840 (the platform object writer builds one at 0x19a9dc, the
     * packfile writer at 0x19b49e). */
    hkObjectCopier(const Layout00180ef0 &layoutIn, const Layout00180ef0 &layoutOut, int flags);

    /* From the thread's heap (0x19a9b3). */
    static void *operator new(unsigned long numBytes);

    /* Slot 5 (0x1a35c0): an object of a class copied into a stream as an
     * object of the other layout's class, its relocations recorded (the
     * platform object writer's 0x19aca0). derived name. */
    virtual hkResult FUN_001a35c0(const void *dataIn, const hkClass &classIn,
                                  hkStreamWriter *dataOut, const hkClass &classOut,
                                  hkRelocationInfo &reloc);
    virtual int FUN_001a0b20(const hkClassMember &src,
                             const hkClassMember &dst); /* vtable slot 6; derived name */

    /* A member of the target layout written as zeros, the buffer grown and
     * cleared for it (0x1a0890). derived name. */
    void FUN_001a0890(hkOArchive &out, const hkClassMember &member, hkArray<char> &zeros) const;

    Layout00180ef0 layoutIn;  /* derived name */
    Layout00180ef0 layoutOut; /* derived name */
    int flags;                /* derived name */
    hkBool byteSwap;          /* derived name */
};

/* The platform object writer (derived name): a reference-counted object
 * (vtable address point 0x16a6920, constructor 0x19a950) that builds an
 * object copier from the host layout {8, 1, 1, 1} to the target one and
 * keeps it at +0x10. FUN_0019ab00 returns the copier's target layout; the
 * packfile writer at 0x183261 compares its byte order with the host's. */
class hkPlatformObjectWriter : public hkReferencedObject /* derived name */
{
  public:
    /* 0x19a950: a copier from the host's layout to the one given; no
     * cache when the copier's target is the host's own rules, else the
     * cache given with a reference taken, or a new one. */
    hkPlatformObjectWriter(const Layout00180ef0 &layout, Object0019a7c0 *cache_, int flags);

    /* Out of line (0x19abf0, slot 0; the deleting destructor 0x19ab10,
     * slot 1): the copier's reference released, then the cache's when
     * there is one. */
    virtual ~hkPlatformObjectWriter();

    /* The reference-counted class delete (freeReferencedObject). */
    static void operator delete(void *object, unsigned long numBytes);

    const Layout00180ef0 &FUN_0019ab00() const; /* derived name */
    /* Slot 5 (0x19aca0): an object written in the target layout through
     * the copier, its class taken from the cache; an hkClass object's own
     * class written first, the object itself then only counted. A failure
     * when the stream it ends in is not usable. derived name. */
    hkResult FUN_0019aca0(hkStreamWriter *writer, const void *data, const hkClass &klass,
                          hkRelocationInfo &reloc);
    /* Slot 6 (0x19ae90): raw bytes to a stream, failing unless all of them
     * were written. derived name. */
    hkResult FUN_0019ae90(hkStreamWriter *writer, const void *data,
                          int size); /* vtable slot 6; derived name */

    hkObjectCopier *copier; /* derived name */
    /* Null when the layouts are the host's, else the constructor's argument
     * with a reference taken, or a new 0x40-byte object of the vtable
     * 0x16a68d0 (0x19aa7b). derived name. */
    Object0019a7c0 *cache;
};

/* What the binary writer's save (0x183350) builds on its stack and hands
 * its section writers (derived names): arrays of 64-byte and 8-byte
 * entries at +8 and +0x18, the stream at +0x28, an object writer at +0x30,
 * the offset of each class's name in the class names' section at +0x50
 * (0x181dc0's records), the save's records at +0x68, the byte-swap flag at
 * +0x78. Its destructor (0x1819c0, out of line, called at 0x183746)
 * destroys the members. */
struct PackfileSaveContext00181dc0 /* derived name */
{
    struct Entry40 {
        u8 unknown0[0x40];
    };

    ~PackfileSaveContext00181dc0();

    u8 unknown0[8];
    hkArray<Entry40> entries8;        /* derived name */
    hkArray<const void *> pointers18; /* derived name */
    hkStreamWriter *writer;
    hkPlatformObjectWriter objectWriter; /* derived name */
    StringMap classNameOffsets;
    hkArray<hkRelocationInfo>
        records; /* derived name (the relocations, 0x19b0b0 their destructor) */
    hkBool byteSwap;
};

/* A polymorphic pool (vtables 0x168cbb0 and 0x16d3390, the second a
 * game-region class sharing every slot from 2): slot 9 (FUN_00007880)
 * returns the count at +0x328, the number of 64-byte records that slot 6
 * (FUN_000076d0) walks after storing the callback FUN_00007730 and its
 * argument at +0x310. Slot 13 (FUN_000075d0) sets the flag at +0x330, which
 * the worker loop at 0x7337 tests after each callback; the code at 0x70a1
 * clears it with the byte after it. That byte (+0x331) is set by slots 5
 * and 6 (0x7600, 0x7660, 0x76d0) when they hand the workers a callback,
 * tested by the waits at 0x7402 and 0x774d, and read by slot 7
 * (FUN_000077a0) as a test against zero (hkBool). */
/* It is reference-counted: its constructor 0x6d70 stores 0xffff0001 at +8
 * and slots 2 to 4 are hkReferencedObject's (0x270, 0x42d0, 0x69a0). From
 * +0x10, twelve 64-byte worker records (0x7890 starts at most 11
 * threads): the pool at +0, the thread at +8 (constructed by 0x104b0 and
 * started by 0x10580 on FUN_00007180 with the record as its argument), the
 * worker's index plus one at +0x18. Slot 14 (0x71a0) is a worker's loop,
 * taking its index (it reads the record's +0x18 at index * 64). */
/* A monitor stream's extent, as a thread pool hands out its workers'
 * streams (0x77b0: 16-byte elements, the start then the end). derived
 * names. */
struct MonitorStreamRange /* derived name */
{
    const char *begin; /* derived name */
    const char *end;   /* derived name */
};

class hkWorkerThreadContext;

class Pool00007880 : public hkReferencedObject /* derived name */
{
  public:
    struct WorkerRecord /* derived name */
    {
        Pool00007880 *pool; /* derived name */
        hkThread thread;    /* derived name */
        int threadId;       /* derived name */
        int threadId1c;     /* derived name: the same index plus one (0x78fc) */
        /* Set to stop the worker before its start is signalled (0x7951).
         * derived name. */
        bool killThread;
        /* Set by slot 12 when it clears the worker's timers. derived name. */
        bool timersCleared;
        u8 unknown22[6];
        /* What the pool signals to start the worker on a callback (slots 5
         * and 6, through FUN_00007600). derived name. */
        hkSemaphore workerStart;
        /* The worker's monitor stream: the loop (0x721c, 0x7228) copies the
         * thread's start and current pointers here; slot 12 rewinds the
         * second to the first. derived names. */
        char *monitorStreamBegin;
        char *monitorStreamEnd;
    };

    /* What a worker runs on the argument stored beside it. derived name. */
    typedef void (*WorkCallback)(void *argument);

    /* Out of line (0x73e0, slot 0; the deleting one 0x7390, slot 1,
     * before it): a running callback waited out, every worker killed and
     * signalled, then joined, the reference lock's mode back to 0, then the
     * members from the last. */
    virtual ~Pool00007880();

    /* The reference-counted class delete (freeReferencedObject below):
     * 0x348 bytes by default. */
    static void operator delete(void *object, unsigned long numBytes);

    /* Slots 5 (0x7660) and 6 (0x76d0): FUN_00007600 with the callbacks
     * FUN_000076c0 and FUN_00007730. derived names. */
    virtual void FUN_00007660(void *argument);
    virtual void FUN_000076d0(void *argument);
    virtual bool FUN_000077a0() const; /* vtable slot 7; derived name */
    /* Slot 8 (0x7740): while workers run, one count of the semaphore taken
     * for each of them, then the flag and the running byte cleared.
     * derived name. */
    virtual void FUN_00007740();
    virtual int FUN_00007880() const; /* vtable slot 9; derived name */
    /* Slot 10 (0x7890): the workers brought to a number, at most eleven:
     * new ones started on their records, the last ones stopped, signalled
     * and joined. derived name. */
    virtual void FUN_00007890(int numThreads);
    /* Slot 11 (0x77b0): each worker's monitor stream appended, its start
     * and end, the array grown from the allocator given. derived name. */
    virtual void FUN_000077b0(hkArray<MonitorStreamRange> &streamsOut, AllocatorBase &allocator);
    /* Slot 12: every worker's monitor stream rewound to its start. */
    virtual void FUN_00007850(); /* vtable slot 12; derived name */
    virtual void FUN_000075d0(); /* vtable slot 13; derived name */
    /* Slot 14 (0x71a0): a worker's loop: its thread context built for the
     * worker's thread, the thread's monitor stream resized to the pool's
     * buffer size when there is one and its extent recorded, then the
     * callbacks run (0x7280) until the pool stops. derived name. */
    virtual void FUN_000071a0(int workerIndex);

    /* The worker's callbacks run (0x7280, not a slot): each time its start
     * is signalled, until it is killed, the callback run on its argument
     * (the thread's monitor stream reset first when the timers were
     * cleared), the stream's end recorded, the thread's memory collected
     * when the pool asks for it, and the pool told the worker is done.
     * derived name. */
    void FUN_00007280(int workerIndex, hkWorkerThreadContext &context);

    /* Hands the workers a callback (0x7600, not a slot; inline in slots 5
     * and 6): running set, the callback and its argument stored, each
     * worker's start signalled from the last. derived name. */
    void FUN_00007600(WorkCallback newCallback, void *argument);

    u8 unknownC[4];
    /* Twelve records, the destructor runs the members of each (0x73e0),
     * though at most eleven workers are started. derived name. */
    WorkerRecord workers[12];
    WorkCallback callback;  /* derived name */
    void *callbackArgument; /* derived name */
    /* What a worker signals when it is done with a callback (the waits at
     * 0x7410 and 0x7761 take one count per worker). derived name. */
    hkSemaphore workerDone;
    int count; /* derived name */
    /* The size each worker's monitor stream is given (0x71de). derived
     * name. */
    int timerBufferSize;
    bool flag330;   /* derived name */
    hkBool running; /* derived name */
    u8 unknown332[6];
    /* The workers' threads' name and stack size (0x7901, 0x7909). derived
     * names. */
    const char *threadName;
    int stackSize;
    /* To the 0x348 bytes the deleting destructor (0x7390) frees by
     * default. */
    u8 unknown344[4];
};

/* derived name: the start function of a pool's worker thread (0x7890
 * passes it to 0x10580 with the worker's record): runs the pool's worker
 * loop for the record's index. */
void *FUN_00007180(void *argument); /* derived name */

/* The number of blocks in a chain (0x188a0; the memory walk's filter
 * 0x1630 sums the counts of each free list's two chains before it
 * allocates eight bytes per block). derived name. */
struct FreeListBlock;
int FUN_000188a0(const FreeListBlock *block); /* derived name */

/* A list of blocks, or of free elements, sorted by address, each linked
 * through its first word (0x183c0 and 0x92040, the free list's collection
 * sorts both; a bottom-up merge sort). derived names. */
FreeListBlock *FUN_000183c0(FreeListBlock *blocks);
void *FUN_00092040(void *elements);

/* A Mersenne twister (MT19937): 624 words of state in a block of 2496 bytes
 * the seeding (FUN_000106e0, multiplier 1812433253) allocates on first use
 * and FUN_00010690 frees, the index at +0. The constructor (FUN_00010680)
 * only clears the state pointer; 0xdaf0 builds one at +0x10 of a new
 * reference-counted object and seeds it from the time. */
struct MersenneTwister /* derived name */
{
    /* Out of line (0x10680): no state until the first seeding. */
    MersenneTwister();

    /* Out of line (0x10690): the state given back to the thread's heap and
     * forgotten; hkUuidPseudoRandomGenerator's destructors (0xd9e0, 0xda50)
     * run it on their +0x10 after the lock's. */
    ~MersenneTwister();

    /* The state seeded (0x106e0; hkUuidPseudoRandomGenerator's creation
     * seeds it from the time): allocated from the thread's heap the first
     * time, then each word from the one before it. derived name. */
    void FUN_000106e0(u32 seed);

    enum { NUM_STATE_WORDS = 624 }; /* derived name */

    u16 index;  /* derived name */
    u32 *state; /* derived name */
};

/* hkUuidPseudoRandomGenerator, the singleton registered by that name
 * (create function 0xdaf0, vtable 0x168d8a0): a twister at +0x10 and a
 * critical section at +0x20, 0x30 bytes. */
class hkUuidPseudoRandomGenerator : public hkReferencedObject
{
  public:
    /* Inline in the create function (0xdaf0): the twister, a lock of 5000
     * spins, then the twister seeded from the time, the clock and the tick
     * counter. */
    hkUuidPseudoRandomGenerator() : lock(5000)
    {
        twister.FUN_000106e0(u32(time(0)) ^ u32(clock()) ^ u32(FUN_00092200()));
    }

    /* Slot 0 (0xd9e0); slot 1 (0xda50) frees at the recorded size. */
    virtual ~hkUuidPseudoRandomGenerator();

    /* The class allocator: a block of the thread's heap (defined beside the
     * router). */
    static void *operator new(unsigned long numBytes);
    static void operator delete(void *object, unsigned long numBytes);

    MersenneTwister twister; /* derived name */
    hkCriticalSection lock;  /* derived name */
};

/* A free list of fixed-size elements: the head of the free elements at +0
 * (each holds the next), the element size at +8, the bump pointer and the
 * end of the current block at +0x40 and +0x48, the free count at +0x68.
 * FUN_00019230 adds a block, FUN_00018770 frees them all, FUN_00019440
 * fills a statistics record. */
/* A free list's block header (derived names): the next block, the block's
 * memory, its element count at +0x18; 0x20 bytes. */
struct FreeListBlock /* derived name */
{
    FreeListBlock *next;
    void *memory;
    /* The first element (the list's check, 0x18980, finds a free element
     * between it and numElements elements on). derived name. */
    char *elements;
    u64 numElements;
};

struct MemorySnapshot00011280;

struct FreeList /* derived name */
{
    /* Out of line (0x18640; TwoBaseAllocator's constructor builds four at
     * 0x19b8 to 0x19e6): the list empty, the fields at +0x10 and +0x38
     * left as they are. */
    FreeList();

    /* Built set up (0x18580; TwoBaseAllocator's constructor builds its
     * size classes' lists in place at 0x1c48): the element size rounded up
     * to the alignment, the block size, the two allocators (a null block
     * allocator taking the thread's router's temporary allocator) and the
     * number of elements a block holds. */
    FreeList(u64 newElementSize, u64 newAlignment, u64 newBlockSize,
             AllocatorBase *newBlockAllocator, AllocatorBase *newElementAllocator);

    /* Sets the free list up (0x186a0): frees what it held, then keeps the
     * element size rounded up to the alignment, the block size and the two
     * allocators, a null block allocator taking the thread's router's
     * temporary allocator. */
    void FUN_000186a0(u64 elementSize, u64 alignment, u64 blockSize, AllocatorBase *blockAllocator,
                      AllocatorBase *elementAllocator); /* derived name */

    /* Every block given back to its allocator and the list emptied
     * (0x18770): the setup (0x186c1) calls it before it starts over and the
     * owner at 0x1c81 calls it on a list it keeps using, so it is a member
     * of its own, which the destructor runs. */
    void FUN_00018770(); /* derived name */

    /* A chain of blocks given back, their elements uncounted: the block
     * with its elements to the block allocator, or, when the element
     * allocator keeps the headers apart, the memory to the one and the
     * header to the other (twice inline in 0x18770). derived name. */
    void giveBackBlocks(FreeListBlock *block)
    {
        while (block) {
            totalNumElements -= block->numElements;
            numFreeElements -= block->numElements;
            FreeListBlock *next = block->next;
            if (!elementAllocator) {
                blockAllocator->FUN_00008d80(block, int(blockSize));
            } else {
                blockAllocator->FUN_00008d80(block->memory, int(blockSize));
                elementAllocator->blockFree(block, sizeof(FreeListBlock));
            }
            block = next;
        }
    }

    ~FreeList()
    {
        FUN_00018770();
    }

    /* A new block's first element when the current block is used up
     * (0x19230): a block of the list's own or a new one. derived name. */
    void *FUN_00019230();

    /* The list's elements recorded in a memory snapshot under a provider
     * (0x18fc0; TwoBaseAllocator's slot 21 records its size classes' lists
     * as in use and its fixed-size allocator's as not, 0x3683 and 0x36a3):
     * the free blocks' elements as free, then, the blocks in use and the
     * free elements sorted and the current block's rest freed, each element
     * of a block in use as free or as the status given. derived name. */
    hkResult FUN_00018fc0(MemorySnapshot00011280 &snapshot, u8 status, int sourceId);

    /* Every element handed to a memory walk's callback (0x18df0), in the
     * snapshot's order: the free blocks' as free, then each of the blocks
     * in use as free or allocated. derived name. */
    void FUN_00018df0(MemoryWalkCallback callback, int pool, void *param);

    /* The list's counts checked against its blocks (0x188c0, the
     * allocator's slot 22 asks it of each list): true when they agree.
     * derived name. */
    bool FUN_000188c0() const;

    /* An element: a freed one first, else the next of the current block,
     * else the slow path (inline in the allocator's 0x14aa0). derived
     * name. */
    void *alloc()
    {
        if (Element *element = freeHead) {
            numFreeElements--;
            freeHead = element->next;
            return element;
        }
        if (top < blockEnd) {
            numFreeElements--;
            char *element = top;
            top = element + elementSize;
            return element;
        }
        return FUN_00019230();
    }

    /* An element put back at the head of the freed ones (inline in
     * TwoBaseAllocator's free, 0x2ce2). derived name. */
    void free(void *element)
    {
        numFreeElements++;
        static_cast<Element *>(element)->next = freeHead;
        freeHead = static_cast<Element *>(element);
    }

    /* Elements into an array: the freed ones first, then runs of the
     * current block's next ones, else the slow path one at a time; the
     * count of free ones taken down by each run (inline in
     * TwoBaseAllocator's batch allocation, 0x2ab0 to 0x2b9b). derived
     * name. */
    inline void allocBatch(void **elementsOut, int numElements)
    {
        void **out = elementsOut;
        void **const end = elementsOut + numElements;
        Element *element = freeHead;
        while (out < end && element) {
            *out++ = element;
            element = element->next;
        }
        freeHead = element;
        numFreeElements -= out - elementsOut;
        while (out < end) {
            if (top < blockEnd) {
                void **run = out;
                while (top < blockEnd && run < end) {
                    *run++ = top;
                    top += elementSize;
                }
                numFreeElements -= run - out;
                out = run;
            } else {
                *out++ = FUN_00019230();
            }
        }
    }

    /* Elements put back at the head of the freed ones, a null one
     * uncounted (inline in TwoBaseAllocator's batch free, 0x2e15). derived
     * name. */
    void freeBatch(void **elements, int numElements)
    {
        numFreeElements += numElements;
        Element *head = freeHead;
        while (numElements > 0) {
            void *element = *elements++;
            numElements--;
            if (element) {
                static_cast<Element *>(element)->next = head;
                head = static_cast<Element *>(element);
            } else {
                numFreeElements--;
            }
        }
        freeHead = head;
    }

    /* The blocks whose elements are all free given back to the block
     * allocator, their headers to the element allocator when it keeps them
     * apart, and counted (0x19190; slots 13 and 14 of TwoBaseAllocator,
     * 0x31e3 and 0x33e2, call it). derived name. */
    int FUN_00019190();

    /* Whether a block's elements are all free (0x189d0). derived name. */
    hkBool32 FUN_000189d0(FreeListBlock *block);

    /* The blocks in use whose elements are all free moved to the free
     * blocks (0x18c90; the allocator's slot 2, 0x3140, runs it on each
     * list): the blocks and the freed elements sorted by address, the rest
     * of the current block freed first, the walk restarted; the number of
     * blocks moved. derived name. */
    int FUN_00018c90();

    /* Up to numBlocks blocks examined from where the last call stopped,
     * each whose elements are all free moved from the blocks in use to
     * the free blocks; the number examined out, and whether the walk came
     * to the end (0x18ba0; TwoBaseAllocator's slot 14 runs it, 0x33c4).
     * derived name. */
    bool FUN_00018ba0(int numBlocks, int &numBlocksOut);

    /* The list's statistics (0x19440; the fixed-size allocator's slot 9,
     * 0x14c40, reports them): the bytes its blocks take from the
     * allocators, the free and used elements' bytes, an element the
     * largest block; the peak left as it was. derived name. */
    void FUN_00019440(MemoryStatistics &statistics) const;

    /* The bytes a chain of blocks takes: each block from the block
     * allocator, and its header from the element allocator when that one
     * keeps the headers apart (twice inline in 0x19440). derived name. */
    s64 blocksAllocatedSize(const FreeListBlock *block) const
    {
        s64 size = 0;
        if (elementAllocator) {
            for (; block; block = block->next) {
                size += elementAllocator->getAllocatedSize(block, sizeof(FreeListBlock));
                size += blockAllocator->getAllocatedSize(block->memory, int(blockSize));
            }
        } else {
            for (; block; block = block->next) {
                size += blockAllocator->getAllocatedSize(block, int(blockSize));
            }
        }
        return size;
    }

    /* A free element links to the next through its first word (Havok's
     * hkFreeList::Element). */
    struct Element {
        Element *next;
    };

    Element *freeHead; /* derived name */
    u64 elementSize;   /* derived name */
    /* The last block in use the walk above examined and kept, none when it
     * starts from the first. derived name. */
    FreeListBlock *cursor;
    FreeListBlock *activeBlocks;     /* derived name */
    FreeListBlock *freeBlocks;       /* derived name */
    u64 blockSize;                   /* derived name */
    u64 unknown30;                   /* the alignment (0x18580); derived name */
    u64 elementsPerBlock;            /* derived name */
    char *top;                       /* derived name */
    char *blockEnd;                  /* derived name */
    AllocatorBase *blockAllocator;   /* derived name */
    AllocatorBase *elementAllocator; /* derived name */
    u64 totalNumElements;            /* derived name */
    s64 numFreeElements;             /* derived name */
};

/* An allocator's statistics, six signed byte counts (the copy in slot 9 of
 * the allocator at 0x16a3230, FUN_0008f470; its allocation path keeps the
 * third as the maximum of the second). Field names derived. */
struct MemoryStatistics /* derived name */
{
    /* Every figure unknown (-1) until an allocator reports it (0x268c on,
     * TwoBaseAllocator's slot 11). */
    MemoryStatistics()
        : allocated(-1), inUse(-1), peakInUse(-1), available(-1), totalAvailable(-1),
          largestBlock(-1)
    {
    }

    s64 allocated;      /* derived name */
    s64 inUse;          /* derived name */
    s64 peakInUse;      /* derived name */
    s64 available;      /* derived name */
    s64 totalAvailable; /* derived name */
    s64 largestBlock;   /* derived name */
};

/* An allocator's statistics under its name (derived names; the memory
 * system's slot 11, 0xc8c0, appends one per allocator): 0x38 bytes. */
struct MemoryStatisticsEntry /* derived name */
{
    hkStringPtr allocatorName;
    MemoryStatistics allocatorStatistics;
};

/* An allocator of fixed-size blocks over the free list at +8 (vtable address
 * point 0x168e5c0, slots 0 and 1 the one destructor 0x14a50): blockAlloc and
 * bufAlloc are one body (0x14aa0), blockFree and bufFree another (0x14af0);
 * slot 9 (FUN_00014c40) reports the free list's statistics. */
class FixedSizeAllocator : public AllocatorBase /* derived name */
{
  public:
    /* Slots 0 and 1 (0x14a50): the free list's blocks given back, then
     * AllocatorBase's destructor (the empty 0x8d60, out of line). Inline:
     * TwoBaseAllocator's destructor holds it (0x2192); emitted with the
     * vtable in the file of slot 2, the class's key function. */
    virtual ~FixedSizeAllocator() {}

    /* Sets the free list up with an alignment of at least 32 and no element
     * allocator (the caller at 0x1b92 passes 32, 8 and the block size). */
    void FUN_00014a80(u64 elementSize, u64 alignment, u64 blockSize,
                      AllocatorBase *blockAllocator);      /* derived name */
    void FUN_00014c40(MemoryStatistics &statistics) const; /* vtable slot 9; derived name */

    /* Slots 2 and 4 (0x14aa0), the class's key function: an element of
     * the free list, whatever the size. */
    virtual void *blockAlloc(int numBytes);
    /* Slot 3 (0x14af0, the body of bufFree), declared so the class is
     * complete: TwoBaseAllocator holds one. */
    virtual void blockFree(void *pointer, int numBytes);

    /* Slot 7 (0x14b10): the blocks taken from the free list. */
    virtual void blockAllocBatch(void **blocksOut, int numBlocks, int blockSize);

    /* Slot 8 (0x14be0): the non-null blocks pushed on the free list. */
    virtual void blockFreeBatch(void **blocks, int numBlocks, int blockSize);

    FreeList freeList; /* derived name */
};

/* Four doubles as two pairs, Havok's hkVector4d of the SSE build (derived
 * name): the planar geometry's approximate equations and points, 32-byte
 * aligned (the frames that hold one are realigned, 0x95fcd). */
struct alignas(32) hkVector4d /* derived name */
{
    __m128d xy;
    __m128d zw;
};

/* A 256-bit integer (derived name after Havok's hkSimdInt<256>): the exact
 * determinants of three planes (0x9cb00). */
struct hkSimdInt256 /* derived name */
{
    u64 words[4];
};

/* A plane of the planar geometry (derived names after Havok's
 * hkcdPlanarGeometryPrimitives::Plane): its exact equation in integers,
 * then the same equation in doubles at +0x20; 0x40 bytes. */
struct hkcdPlanarPlane /* derived name */
{
    s64 exactEquation[4];
    hkVector4d approxEquation;
};

/* The determinants of three planes' approximate equations (x, y, z and the
 * w they divide by) and the bound of each one's error (derived names; what
 * 0x98800 writes, 0x9a6fe to 0x9a734). */
struct hkcdPlanarDeterminants /* derived name */
{
    hkVector4d values;
    hkVector4d errors;
};

void FUN_00098800(const hkVector4d &planeA, const hkVector4d &planeB, const hkVector4d &planeC,
                  hkcdPlanarDeterminants &out); /* derived name */
/* The exact determinants of the three planes (0x9cb00). derived name. */
void FUN_0009cb00(const hkcdPlanarPlane *planes, hkSimdInt256 &x, hkSimdInt256 &y, hkSimdInt256 &z,
                  hkSimdInt256 &w);
/* An exact quotient as an int (0x97810). derived name. */
int FUN_00097810(const hkSimdInt256 &numerator, const hkSimdInt256 &denominator);

/* An allocator (vtable address points 0x168c640 and, for the second base,
 * 0x168c708), both stored by its constructor FUN_00001960. Its complete
 * destructor is 0x1fb0, its deleting destructor (slot 1) 0x1f90;
 * slot 12 (FUN_00001620) returns the object as its second base. Slot 15
 * (0x34a0, also reached through the second base by the thunk 0x3570) stores
 * a byte limit at +0xb50 under the spinning mutex at +0x10; slot 16
 * (FUN_00003580) reads it. Primary slots 13 to 21 override the interface's
 * slots 2 to 10 in order; the second base's vtable holds their
 * this-adjusting thunks (0x32d0, 0x3490, 0x3570, 0x3590, 0x2280, 0x3130,
 * 0x2300, 0x2400, 0x3700). */
struct FreeList;

/* What FUN_00001ae0 takes (derived names, after Havok's free-list
 * allocator's construction info): a preferred block size, then up to 21
 * free lists, each an element size, an alignment and a block size; 0x1ae0
 * builds the default one on its stack when given none. */
struct TwoBaseAllocatorCinfo /* derived name */
{
    /* No block size and no free lists (0x1b35: the default one is built
     * so before it is filled). */
    TwoBaseAllocatorCinfo() : preferredBlockSize(0), numInfos(0) {}

    struct Info {
        u64 elementSize; /* derived name */
        u64 alignment;   /* derived name */
        u64 blockSize;   /* derived name */
    };

    /* The index of the free list of an element size, -1 when none has it.
     * derived name. */
    int findInfo(u64 elementSize) const
    {
        for (int i = 0; i < numInfos; i++) {
            if (infos[i].elementSize == elementSize) {
                return i;
            }
        }
        return -1;
    }

    /* A free list set, appended unless one of its element size is there.
     * derived name. */
    void addInfo(u64 elementSize, u64 alignment, u64 blockSize)
    {
        int i = findInfo(elementSize);
        if (i < 0) {
            i = numInfos++;
        }
        infos[i].elementSize = elementSize;
        infos[i].alignment = alignment;
        infos[i].blockSize = blockSize;
    }

    u64 preferredBlockSize; /* derived name */
    int numInfos;           /* derived name */
    Info infos[21];         /* derived name */
};

/* The default free lists over a block size (0x1d70; 0x1ae0 passes 0x2000):
 * 512 bytes aligned 128, 256 aligned 32, none aligned 8 and 640 aligned
 * 128, then every size from 512 down to 32 in 32-byte steps, rounded down
 * to 128 bytes from 256 and to 64 above 128, then up to 32, that no list
 * has yet, aligned 32. derived name. */
void FUN_00001d70(u64 blockSize, TwoBaseAllocatorCinfo &cinfo); /* derived name */

class TwoBaseAllocator : public AllocatorBase, public AllocatorInterface
{
  public:
    /* Out of line (0x1960): the allocator below and its interface at +0x30
     * and +0x38; the third argument goes on to FUN_00001ae0. */
    TwoBaseAllocator(AllocatorBase *large, AllocatorInterface *largeInterface,
                     const TwoBaseAllocatorCinfo *cinfo);
    virtual ~TwoBaseAllocator();

    /* The free lists set up from the construction info (0x1ae0; the
     * constructor ends in a jump to it): the counts cleared, no limit, the
     * fixed-size allocator over the preferred block size (1024 when none),
     * then one free list per entry, a list of an element size already made
     * shared, and every size left without one given the next larger list.
     * derived name. */
    void FUN_00001ae0(const TwoBaseAllocatorCinfo *cinfo);

    /* A free list built in the storage's next room (inline at 0x1c13; the
     * room checked first). derived name. */
    FreeList *newFreeList(u64 elementSize, u64 alignment, u64 blockSize)
    {
        if (freeListStorageTop >= freeListStorageEnd) {
            HK_BREAKPOINT(0);
        }
        FreeList *list = freeListStorageTop++;
        new (list) FreeList(elementSize, alignment, blockSize, largeAllocator, &fixedAllocator);
        return list;
    }

    /* A free list's blocks given back and its room too when it was the
     * last handed out (inline at 0x1c81). derived name. */
    void deleteFreeList(FreeList *list)
    {
        list->~FreeList();
        if (list + 1 == freeListStorageTop) {
            freeListStorageTop = list;
        }
    }

    /* Slot 2 (0x29b0): a block through slot 4, the size passed by
     * reference. */
    virtual void *blockAlloc(int numBytes);
    virtual AllocatorInterface *FUN_00001620();

    /* Slot 4 (0x2820): under the lock, a small block from its size's free
     * list, the size handed back the list's element size, or a larger one
     * from the allocator below; then the bytes in use checked against the
     * limit at +0xb50, the peak kept, FUN_00006640(1) past the limit.
     * derived name. */
    virtual void *FUN_00008d70(int &numBytes);

    /* The rest of the overriders, declared so the class is complete (slot
     * 3 0x2c40; primary slots 13 to 15, 17, 18, 20 and 21). */
    virtual void blockFree(void *pointer, int numBytes);
    /* Slot 7 (0x29f0): under the lock, small blocks from their size's free
     * list as one batch, counted as slot 8 counts them; larger ones each
     * from the allocator below; then the bytes in use checked against the
     * limit, the peak kept, as slot 4 does. */
    virtual void blockAllocBatch(void **blocksOut, int numBlocks, int blockSize);
    /* Slot 8 (0x2d70): under the lock, small blocks back on their size's
     * free list as one batch, counted as slot 3 counts one; larger ones
     * each to the allocator below. */
    virtual void blockFreeBatch(void **blocks, int numBlocks, int blockSize);
    virtual void FUN_00003140();
    virtual void FUN_000032e0(int value);
    virtual int FUN_000034a0(u64 limit);
    virtual bool FUN_00002230(int numBytes);
    virtual int FUN_00002f10(MemoryWalkCallback callback, void *param);
    virtual void FUN_00002330(int value);
    virtual int addToSnapshot(void *snapshot, int parentId); /* 0x35a0 */

    virtual u64 FUN_00003580() const; /* vtable slot 16; derived name */
    /* Slot 20 (0x22d0, also the second base's slot 8 through the thunk
     * 0x2300, which has it inlined): the bytes the allocator below has
     * handed out since the count at +0x20, none without one. */
    virtual u64 allocatedBytes() const;
    /* Slot 10 (0x27e0): a small block's size is its free list's element
     * size, none for no bytes; a larger one, or one of a size no free list
     * holds, the allocator below knows. */
    virtual int getAllocatedSize(const void *pointer, int numBytes) const;
    /* Slot 9 (0x2450): under the lock, the allocator below's statistics
     * with the free lists' folded in. */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;
    /* Slot 11 (0x2670): the peak back to what is in use now. */
    virtual void resetPeak();
    /* Slot 22 (0x26f0, at 0x168c6f0, after the interface's overriders):
     * under the lock, every free list checked in turn (FUN_000188c0), the
     * first failing one the answer. derived name. */
    virtual bool FUN_000026f0();

    /* The lock the slots of the interface run under (0x34a0), taken by the
     * const ones too (slot 9, 0x2450). derived name. */
    mutable hkCriticalSection criticalSection;
    u64 baseBytes;                   /* derived name */
    u64 peakBytes;                   /* derived name; the largest count slot 18 (0x2230) has seen */
    AllocatorBase *largeAllocator;   /* derived name; the constructor's first argument */
    AllocatorInterface *allocator38; /* derived name; the constructor's second argument */
    /* The allocator of one fixed size over its free list (built in place
     * at 0x19a9; slot 21 records its free list last, 0x3694). derived
     * name. */
    FixedSizeAllocator fixedAllocator;
    /* The free list of each block size up to 640 bytes by 32-byte steps,
     * indexed by (size + 31) / 32 (0x27ee). derived name. */
    FreeList *sizeToFreeList[21];
    /* The distinct free lists and their count (slot 22, 0x26f0, walks
     * them). derived names. */
    FreeList *freeLists[21];
    int numFreeLists;
    /* The free lists' storage handed out from the top (0x1c2d), up to its
     * end (the limit's address, 0x1ba7); a list deleted from the top gives
     * its room back (0x1c86, 0x202c). derived names. */
    FreeList *freeListStorageTop;
    FreeList *freeListStorageEnd;
    /* The free lists themselves, built in place by the constructor
     * (0x19bd to 0x1abe) and set up by FUN_00001ae0. derived name. */
    FreeList freeListStorage[21];
    /* The byte limit slot 15 stores and slot 16 reads; slot 18 (0x2230)
     * tests a request against it. derived name. */
    u64 limitB50;
    /* The free list slot 14 (0x32e0) collects from next. derived name. */
    int incrementalFreeListIndex;
};

/* An allocator that draws its blocks from another allocator and keeps them
 * on a list (vtable 0x16a3220, address point 0x16a3230; constructor
 * FUN_0008f180, destructor FUN_0008f120 in slots 0 and 1): a critical
 * section at +8 (spin count 1000), the parent allocator at +0x18, its
 * statistics at +0x20 and the list head at +0x50, each block with a 16-byte
 * header (next, rounded size, requested size). Slots 2 and 3 (0x8f220,
 * 0x8f330) allocate and free under the lock, slot 9 (0x8f470) copies the
 * statistics, slot 11 resets the peak. */
class BlockListAllocator : public AllocatorBase /* derived name */
{
  public:
    /* 0x8f180: the lock with a spin count of 1000, the parent kept, the
     * counts of what was drawn zeroed and no block yet. */
    BlockListAllocator(AllocatorBase *parent);

    /* Slots 0 and 1 (0x8f120, one body): the lock destroyed, then
     * AllocatorBase's destructor. Inline: the memory system's destructor
     * 0xc360 holds it for its member at +0x28. */
    virtual ~BlockListAllocator() {}

    /* Slots 2 and 3 (0x8f220, 0x8f330): under the lock. */
    virtual void *blockAlloc(int numBytes);
    virtual void blockFree(void *pointer, int numBytes);
    /* Slot 9 (0x8f470): the statistics copied under the lock. */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;

    void FUN_0008f560(); /* vtable slot 11; derived name */

    /* The header before each block (0x8f2b1 to 0x8f2c2): the next block
     * on the list, the size drawn from the parent and the size asked for.
     * The link stands alone as the list itself, which slot 3 copies to the
     * stack whole (8 bytes, 0x8f3c2) and walks as one more link before the
     * first block (0x8f3e0). derived names. */
    struct Link {
        Link *next;
    };

    struct Block : Link {
        int size;
        int numBytes;
    };

    /* mutable: the const statistics read takes it too. */
    mutable hkCriticalSection lock; /* derived name */
    AllocatorBase *parent;          /* derived name */
    MemoryStatistics statistics;    /* derived name */
    Link blocks;                    /* derived name */
};

/* A thread's allocator (derived name; vtable 0x168e460, address point
 * 0x168e470, constructor FUN_000143a0): the memory system keeps one per
 * thread, 0x1a8 bytes apart from its +0x550, and when its flags have bit 2
 * hands the thread's one to the router as its temporary allocator (+0x58,
 * FUN_0000c590). It adds slot 13 (0x14690) to the allocator's slots. */
class ThreadMemory : public AllocatorBase /* derived name */
{
  public:
    /* Out of line (0x143a0): the free lists and the tables cleared. */
    ThreadMemory();

    /* Slots 0 and 1 (0x13ea0, one body): the cached blocks given back
     * (slot 13) before AllocatorBase's destructor; the memory system's
     * destructor 0xc360 holds it for each thread's record, slot 13 called
     * through the vtable. Declared `inline`: the complete and deleting
     * destructors hold the base one with slot 13 in it, past 225 (cookbook
     * 300: without the hint the complete one is a jump to the base one). */
    inline virtual ~ThreadMemory()
    {
        FUN_00014690();
    }

    virtual void *blockAlloc(int numBytes); /* slot 2 (0x140e0) */

    /* Slot 13 (0x14690), declared `inline`: the destructor (0x13ea0) holds
     * it, past -O2's threshold of 225, which needs the hint's 325 (defined
     * in func_00014690.cpp, the class's file). derived name. */
    inline virtual void FUN_00014690();

    /* Gives the thread's allocator the allocator it draws from and how many
     * blocks each free list may keep (FUN_0000c590 passes 8); a null
     * allocator only clears it. */
    void FUN_00014610(AllocatorBase *memory, int maxNumElemsOnFreeList); /* derived name */

    /* Slot 10 (0x14920): a request of a row's size occupies the row's
     * block size in the allocator it draws from; a larger one is that
     * allocator's to size. */
    virtual int getAllocatedSize(const void *pointer, int numBytes) const;

    /* The largest request a row serves, and the largest the small table
     * indexes in 32-byte steps (larger ones in 1024-byte steps). derived
     * names. */
    enum { MAX_ROW_SIZE = 8192, MAX_SMALL_ROW_SIZE = 640 };

    /* The row a request of a row's size is served from. derived name. */
    int getRow(int numBytes) const
    {
        if (numBytes <= MAX_SMALL_ROW_SIZE) {
            return smallSizeToRow[(numBytes + 31) >> 5];
        }
        return largeSizeToRow[(numBytes - 1) >> 10];
    }

    /* Slot 3 (0x14220): a block of a row's size onto its row's free list,
     * or, when the list is full, through FUN_000147c0, which first gives
     * part of the list back; a larger one back to the allocator it came
     * from. */
    virtual void blockFree(void *pointer, int numBytes);

    /* The free itself, inline in slot 3 and in slot 6's resize (0x1404a to
     * 0x140c6): declared `inline`, the hint its cost (225 to 250) needs in
     * the resize (defined in func_00014220.cpp). derived name. */
    inline void freeBlock(void *pointer, int numBytes);

    /* Slot 6 (0x14000): a buffer resized as a new block of the size asked
     * for, the old contents copied up to the smaller size and the old block
     * freed, through this allocator's own allocation by name. derived
     * name. */
    virtual void *FUN_00008d90(void *pointer, int oldNumBytes, int &numBytesInOut);

    /* A block onto a full row's list (0x147c0), the list emptied down to
     * half its limit into the allocator first. derived name. */
    void FUN_000147c0(int row, void *pointer);

    /* Slots 7 and 8 (0x142a0, 0x14320): a batch of a row's size block by
     * block through slots 2 and 3, a larger one passed to the allocator it
     * draws from. */
    virtual void blockAllocBatch(void **blocksOut, int numBlocks, int blockSize);
    virtual void blockFreeBatch(void **blocks, int numBlocks, int blockSize);

    /* Slot 9 (0x14640): only what the free lists hold is known, the blocks
     * kept on them times their rows' sizes; every other figure is -1. */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;

    /* A row's free list: the blocks kept for reuse, linked through their
     * first word, and how many (slot 13 gives them back four at a time).
     * derived names. */
    struct FreeList {
        /* The first block taken off, or null when there is none (inline in
         * slot 13, 0x14730). derived name. */
        void *pop()
        {
            if (head) {
                void *block = head;
                numElem--;
                head = *static_cast<void **>(block);
                return block;
            }
            return HK_NULL;
        }

        /* A block put at the head (inline in slot 2's refill, 0x141c0).
         * derived name. */
        void push(void *block)
        {
            numElem++;
            *static_cast<void **>(block) = head;
            head = block;
        }

        void *head;
        int numElem;
    };

    AllocatorBase *memory;     /* derived name; slot 13 returns blocks to it */
    int maxNumElemsOnFreeList; /* derived name */
    u8 unknown14[4];
    FreeList freeLists[16]; /* derived name; one per row */
    int rowToSize[16];      /* derived name; a row's block size */
    s8 smallSizeToRow[21];  /* derived name; by (size + 31) >> 5 */
    int largeSizeToRow[8];  /* derived name; by (size - 1) >> 10 */
};

/* A union-find over node indices (derived name; the stage timer of its
 * caller at 0x6dcf3 is "StUnionFind"), 0x18 bytes, built by FUN_0008f640:
 * the parents (an object whose +0 points to the int array; -1 marks a root)
 * at +0, the node count at +8, an int at +0xc set to 1 there and cleared
 * by FUN_00065f10, -1 at +0x10 and 0 at +0x14. FUN_0008f710 joins two
 * nodes. */
struct UnionFindParents /* derived name */
{
    /* Over the parents' storage (the owner's constructor, 0x65d94). */
    UnionFindParents(int *storage) : data(storage) {}

    /* From the thread's heap and back at its size, 0x10 bytes (the
     * owner's constructor and destructor, 0x65d91 and 0x65e2f). */
    static void *operator new(unsigned long numBytes);
    static void operator delete(void *object, unsigned long numBytes);

    int *data; /* derived name */
    u8 unknown8[8];
};

struct UnionFind /* derived name */
{
    /* 0x8f640: every node its own root. */
    UnionFind(UnionFindParents *parents, int numNodes);

    /* From the thread's heap and back at its size, 0x18 bytes (the
     * owner's constructor and destructor, 0x65daa and 0x65e01). */
    static void *operator new(unsigned long numBytes);
    static void operator delete(void *object, unsigned long numBytes);

    /* 0x8f6a0 (called at 0x62ce4): a node's root, every node on the way
     * made a child of the root. A negative parent marks a root. derived
     * name. */
    int findRootOfNode(int node);

    /* 0x8f7d0 (called at 0x14e94e): every node pointed straight at its
     * root and the roots counted, once; the count kept with the state set
     * (a join clears it). Out of line over collapseTree, which the group
     * assignment 0x8f850 holds inline. derived name. */
    int FUN_0008f7d0();

    /* Each node that is not a root pointed at its root, the roots counted;
     * the parents' storage is read again after each store (the library is
     * built without strict aliasing). derived name. */
    int collapseTree()
    {
        if (state) {
            return numRoots;
        }
        int roots = numNodes;
        int *const end = parents->data + numNodes;
        for (int *node = parents->data; node != end; node++) {
            if (*node >= 0) {
                roots--;
                while (parents->data[*node] >= 0) {
                    *node = parents->data[*node];
                }
            }
        }
        state = 1;
        numRoots = roots;
        return roots;
    }

    /* 0x8f850 (called at 0x62d86): the tree collapsed, then each root
     * given its group's index in order and its group's size appended,
     * every other node its root's group; a failure when the sizes cannot
     * be made room for. derived name. */
    hkResult FUN_0008f850(hkArray<int> &groupSizes);

    /* 0x8f980: the nodes ordered by group, each group's nodes after the
     * groups before it (the sizes 0x8f850 gave), each node at its group's
     * next place; a failure when the order or the groups' starts cannot be
     * given room. derived name. */
    hkResult FUN_0008f980(const hkArray<int> &groupSizes, hkArray<int> &order) const;

    /* 0x8f710: two nodes joined, under the root of the first. derived
     * name. */
    void FUN_0008f710(int nodeA, int nodeB);

    UnionFindParents *parents; /* derived name */
    int numNodes;              /* derived name */
    int state;                 /* derived name */
    int numRoots;              /* derived name: -1 until counted */
    int unknown14;             /* derived name */
};

/* A 32-byte record of the union-find's owner: a bit field (the callers at
 * 0x6d79e and 0x16e475 resize it with FUN_00047b30) and eight bytes the
 * constructor leaves alone. */
struct Record00065f00 /* derived name */
{
    hkBitField bits; /* derived name */
    u8 unknown18[8];
};

/* The union-find's owner (constructor 0x65b70, destructor
 * FUN_00065de0): the union-find at +0 (freed with 0x18 bytes) and its
 * parents at +8 (0x10 bytes), twelve 32-byte records from +0x10 (each
 * starting with an empty hkBitField; FUN_00065f00 returns one by index), the
 * node count at +0x190 and a second count at +0x194; the constructor sets
 * the flag at +0x198, FUN_00065f20 clears it (called at 0x6dd1f and
 * 0x14e946, after the records are filled). */
struct Object00065f20 /* derived name */
{
    /* Out of line (0x65b70): the records empty, the counts kept, the
     * parents' storage and the two objects from the thread's heap, the
     * union-find over the parents, then open. */
    Object00065f20(int nodeCount, int recordCount);

    /* Out of line (0x65de0): the union-find and its parents deleted, the
     * parents' storage given back at the node count's size, then the
     * records' bit fields. */
    ~Object00065f20();

    /* The thread's heap: the solve data task deletes its own at 0x1a0
     * bytes (0x16eb4d). */
    static void operator delete(void *object, unsigned long numBytes);

    UnionFind *unionFind;       /* derived name */
    UnionFindParents *parents;  /* derived name */
    Record00065f00 records[12]; /* derived name */
    int numNodes;               /* derived name */
    int numRecords;             /* derived name: the records in use, 0x66080's count */
    bool open;                  /* derived name */
};

void FUN_00065f10(Object00065f20 *self); /* derived name */

/* Every record's bits into one field: the field sized to the first record's
 * bits and cleared, then each record's bits set in it (0x66080; the caller
 * at 0x14eb93). derived name. */
void FUN_00066080(const Object00065f20 *self, hkBitField &bitsOut);

/* An edge of the union-find's stream (derived names): two node indices and
 * the index of the range each is relative to (0x65fd0 adds the ranges'
 * starts; the join 0x65f30 reads neither), 12 bytes. */
struct UnionFindEdge /* derived name */
{
    int nodeA;
    int nodeB;
    u8 rangeA;
    u8 rangeB;
    u8 unknownA[2];
};

/* A range of nodes (derived names): its first node, 8 bytes. */
struct UnionFindRange /* derived name */
{
    int firstNode;
    u8 unknown4[4];
};

/* Every edge of a stream joined (0x65f30, called at 0x6dd17 under the
 * "StUnionFind" timer). derived name. */
void FUN_00065f30(Object00065f20 *self, const hkBlockStream *edges);
/* The same over edges whose nodes are relative to ranges (0x65fd0, called
 * at 0x14e928 for each of a list's streams): each node offset by its range's
 * first. derived name. */
void FUN_00065fd0(Object00065f20 *self, const hkBlockStream *edges,
                  const hkArray<UnionFindRange> &ranges);
void FUN_00065f20(Object00065f20 *self);                       /* derived name */
Record00065f00 *FUN_00065f00(Object00065f20 *self, int index); /* derived name */

/* The allocator over the system heap (derived name, from the shape: the
 * vtable 0x168c9f0, address point 0x168ca00, D14): one static instance at
 * 0x57b7b00, built in place with an alignment of 32 by its initializer
 * FUN_00004b30 and destroyed at exit. Slots 0 and 1 are the one empty
 * destructor 0x4ac0 (the class's delete is a no-op, so the deleting
 * destructor folded with it); slot 2 (blockAlloc, 0x4ad0) adds the size atomically to
 * the bytes in use at +0xc, raises the peak at +0x10 to it and allocates
 * with the alignment at +8; slot 3 (blockFree, 0x4af0) subtracts and frees;
 * slots 4 to 8 are AllocatorBase's defaults; slot 9 (0x4b00) reports both
 * counts widened to 64 bits; slot 10 is the shared 0x4b20 that returns the
 * request; slot 11 (FUN_00004b10) resets the peak to the current use (also
 * called directly from six places in the game region). */
class hkMallocAllocator : public AllocatorBase /* derived name */
{
  public:
    hkMallocAllocator(int alignment) : alignment(alignment), bytesInUse(0), peakInUse(0) {}

    virtual ~hkMallocAllocator();

    virtual void *blockAlloc(int numBytes);                /* slot 2, 0x4ad0 */
    virtual void blockFree(void *pointer, int numBytes);   /* slot 3, 0x4af0 */
    void FUN_00004b00(MemoryStatistics &statistics) const; /* vtable slot 9; derived name */
    void FUN_00004b10();                                   /* vtable slot 11; derived name */

    int alignment;  /* derived name */
    u32 bytesInUse; /* derived name: updated atomically by every thread */
    u32 peakInUse;  /* derived name */
};

/* A stack tracer (derived name), built on the stack by the error report at
 * 0xb680 and as the static instance at 0x57b7b80 (constructor 0xd8f0 stores
 * the vtable address point 0x168d850, destructor the empty 0xd940). On this
 * platform it has no
 * trace: collecting one (the shared FUN_000042d0) finds no frames and
 * printing one (FUN_0000d890) reports the fact through the caller's print
 * function. */
class StackTracer /* derived name */
{
  public:
    typedef void (*PrintFunction)(const char *text, void *context); /* derived name */

    StackTracer();
    virtual ~StackTracer();

    /* The class allocator's delete, inline: the object goes back to the
     * calling thread's heap at its size (the deleting destructor 0xd900,
     * slot 1, which fifteen other classes' vtables of an empty destructor
     * cite by address). */
    static void operator delete(void *object, unsigned long numBytes);

    /* The trace collected into a buffer of a size, frames skipped first:
     * none on this platform (the shared FUN_000042d0 returns 0; the error
     * report 0xb768 calls it). derived name. */
    int FUN_000042d0(hkUlong *trace, int maxTrace, int skip);

    void FUN_0000d890(const hkUlong *trace, int numTrace, PrintFunction print,
                      void *context) const; /* derived name */
};

/* An image loaded from a file (derived name): FUN_00188560 opens the file a
 * name gives, checks its extension against "tga" and returns what the
 * loader at 0x1887a0 builds, or null. */
struct LoadedImage; /* derived name */

/* The pixels the loader reads into (derived names): built on its stack
 * (0x18882d) by FUN_001a0470, the width and height at +0 and +4 (from the
 * TGA header's 16-bit fields at 0x188832) and the bytes from +8; the
 * reference-counted image 0x1a04d0 builds copies the three. */
struct RawImagePart /* derived name */
{
    /* The loader's one part: 3, a value of its own, a 16-bit value, type 0
     * and 3 (0x1889df to 0x1889f0); 0x1a0780 reads the two ints and the
     * type. derived names. */
    int value0;
    int value4;
    u16 value8;
    u8 type; /* derived name: 0 to 3, a part of 1, 2, 4 or 4 bytes (0x1a0780) */
    u8 valueB;
};

struct RawImage /* derived name */
{
    RawImage();

    /* Member by member, the parts through the array's copy (inline in the
     * loaded image's constructor 0x1a04d0: the two ints copied apart). */
    RawImage(const RawImage &other) : width(other.width), height(other.height), pixels(other.pixels)
    {
    }

    u32 width;  /* derived name */
    u32 height; /* derived name */
    /* 12-byte records (the loader fills one at 0x1889df: an int 3, an
     * int, two 16-bit values), which the image copies as such (0x1a0570).
     * derived name. */
    hkArray<RawImagePart> pixels;
};

/* The image (derived name): 0x38 bytes from the thread's heap, built by
 * FUN_001a0720 over the loader's raw image; its constructor 0x1a04d0 (out
 * of line) stores the vtable 0x16a7580 and copies the raw image's width,
 * height and array into the raw image it holds at +0x20 (slot 5 hands that
 * image out whole: its implicit assignment copies the two ints as one
 * 8-byte run, clang's field memcpy, 0x1a0635). */
struct LoadedImage : public hkReferencedObject /* derived name */
{
    LoadedImage(const RawImage &raw);

    /* Out of line (0x1a0310, slot 0): the arrays freed, the parts first;
     * the deleting destructor (0x1a03a0, slot 1) runs it and frees through
     * the class's delete. */
    virtual ~LoadedImage();

    /* Slot 5 (0x1a0620): the image copied out to a raw image. derived
     * name. */
    virtual void FUN_001a0620(RawImage &rawOut) const;
    /* Slot 6, the folded 0x7f80: the storage of the array at +0x10.
     * derived name. */
    virtual const u8 *FUN_00007f80() const;

    /* The class allocator: a block of the thread's heap (0x1a073d;
     * defined beside the router). */
    static void *operator new(unsigned long numBytes);

    /* The reference-counted class delete (freeReferencedObject). */
    static void operator delete(void *object, unsigned long numBytes);

    hkArray<u8> unknown10; /* empty from the constructor; elements not read */
    RawImage image;        /* derived name */
};

/* The loader's image made (0x1a0720, called at 0x1889fe). derived name. */
LoadedImage *FUN_001a0720(const RawImage &raw); /* derived name */

/* A TGA image read from a stream (0x1887a0, the file loader's at
 * 0x1885d7). derived name. */
class Object00185000;
LoadedImage *FUN_001887a0(Object00185000 &stream); /* derived name */

/* The bits of one pixel of a raw image, from its parts (0x1a0780). derived
 * name. */
int FUN_001a0780(const RawImage *image); /* derived name */

/* An image's rows turned upside down in place, through a row of temporary
 * storage (0x188650; the TGA loader at 0x188e13 when the descriptor's bit
 * 5 says the image starts at the top). The last row taken is the one two
 * from the bottom. derived name. */
void FUN_00188650(u8 **pixels, const RawImage &image); /* derived name */

LoadedImage *FUN_00188560(const char *fileName); /* derived name */

/* A reference-counted source of an image (derived name; vtable address
 * point 0x16a6620, constructor FUN_00188e90, slots 5 and 6 pure), and the
 * one that names a file (derived name; vtable address point 0x16a3ab0,
 * 0x18 bytes as the copier at 0xad7c0 allocates it, destructors 0xad590 and
 * 0xad5b0): its file name (hkStringPtr) at +0x10; slot 5 is the empty
 * 0xa9140, slot 6 (FUN_000ad7b0) loads the file. */
class ImageSource : public hkReferencedObject /* derived name */
{
  public:
    ImageSource();
};

class FileImageSource : public ImageSource /* derived name */
{
  public:
    /* Over a copy of a file name (the texture's image source, 0xad7c0):
     * the string copied out of line by hkStringPtr's copy constructor
     * (0xe550). */
    FileImageSource(const hkStringPtr &name) : fileName(name) {}

    virtual ~FileImageSource();

    /* The class allocator inline, the thread heap's slot 2 called in
     * place (0xad7e9). */
    static void *operator new(unsigned long numBytes);

    /* The reference-counted class delete: its deleting destructor 0xad5b0
     * frees at the recorded size, 0x18 by default. */
    static void operator delete(void *object, unsigned long numBytes);

    LoadedImage *FUN_000ad7b0(); /* vtable slot 6; derived name */

    hkStringPtr fileName; /* derived name */
};

/* A stream reader (derived name), the object a buffered reader reads from:
 * slot 5 tells whether it can be read (the buffered reader's 0x94580: data
 * still buffered, or its stream's answer); its slot 9 returns the stream
 * itself when it can seek and tell, else null, slot 10 seeks and slot 11
 * tells. */
class StreamReader : public hkReferencedObject /* derived name */
{
  public:
    virtual hkBool isOk() const; /* vtable slot 5; derived name */
    /* Slot 6: up to numBytes bytes read into the buffer, the count read.
     * derived name. */
    virtual int read(void *buffer, int numBytes);
    /* Slot 7 (0x8f080, the readers' shared one): numBytes skipped by
     * reading them, the count skipped. derived name. */
    virtual int skip(int numBytes);
    /* Slot 8: up to numBytes bytes copied into the buffer without being
     * consumed, the count copied (the XML reader looks ahead 32 bytes at a
     * time, 0x19db48). derived name. */
    virtual int peek(void *buffer, int numBytes);
    virtual StreamReader *unknownVirtual9();
    virtual hkResult seek(int offset, int whence); /* vtable slot 10; derived name */
    virtual int tell() const;                      /* vtable slot 11; derived name */
};

/* An input stream over a reader (derived name after its constructor, the
 * vtable's row; vtable 0x16a65d0, address point 0x16a65e0, with only the
 * reference-counted object's slots; the constructor 0x185060 opens the
 * reader of a file name through the file system at 0x57b9b70): the reader
 * at +0x10, whose reference it keeps. The image loader builds one on the
 * stack (0x18858c) and tests it with FUN_00185230 before reading; the XML
 * reader builds one over a reader (0x19dac2, 0x19e734). */
class Object00185000 : public hkReferencedObject /* derived name */
{
  public:
    /* The constructor (0x185000): a new stream over the reader, whose
     * reference it takes. */
    Object00185000(StreamReader *reader);

    /* The constructor of a file name (0x185060): the stream over the
     * reader the file system opens, buffered. */
    Object00185000(const char *name);

    /* Out of line (0x1851c0, slot 0): the reader's reference released;
     * the deleting destructor (0x185120, slot 1) frees at the recorded
     * size, 0x18 by default. */
    virtual ~Object00185000();

    /* The reference-counted class delete (below). */
    static void operator delete(void *object, unsigned long numBytes);

    hkBool FUN_00185230() const; /* derived name */

    StreamReader *reader; /* derived name */
};

/* The native file reader (derived name; vtable 0x16a3550, address point
 * 0x16a3560, no type info names it), built by FUN_00093180 over the Fios
 * handle it opens: the handle at +0xc, whether the last operation worked at
 * +0x10. Slot 10 (0x933a0) seeks the handle; slot 11 is the stream
 * writer's tell, 0x92030, the same body. */
class FiosStreamReader : public StreamReader /* derived name */
{
  public:
    /* Slot 0 (0x932c0): an open handle closed and the reader marked
     * failed. */
    virtual ~FiosStreamReader();

    /* A new reader over an opened handle, ok while the handle is valid
     * (0x931ee, inline in FUN_00093180). */
    FiosStreamReader(SceFiosFH fileHandle) : handle(fileHandle), ok(fileHandle >= 0) {}

    /* The class allocator: a block of the thread's heap (0x931eb; defined
     * beside the router). */
    static void *operator new(unsigned long numBytes);

    /* The reference-counted class delete: its deleting destructor 0x93250
     * frees at the recorded size, 0x18 by default. */
    static void operator delete(void *object, unsigned long numBytes);

    /* Slot 6 (0x93300): up to the count of bytes read into the buffer from
     * an open handle; a read that brings nothing marks the reader failed.
     * derived name. */
    int FUN_00093300(void *buffer, int numBytes);
    /* Slot 8 (0x93340): the bytes read as slot 6 reads them and the handle
     * moved back over them, a peek; a read that brings nothing or a seek
     * that fails marks the reader failed. derived name. */
    int FUN_00093340(void *buffer, int numBytes);
    hkResult FUN_000933a0(int offset, int whence); /* vtable slot 10; derived name */

    SceFiosFH handle; /* derived name */
    hkBool ok;        /* derived name */
};

/* A reader of a file opened through Fios for reading, or null when the
 * open fails (0x93180; the file system's slot at 0x1bb60 hands it on).
 * derived name. */
StreamReader *FUN_00093180(const char *path);

struct FileSystemEntry;

/* The file system interface, the singleton the string "hkFileSystem" names
 * (its instance in the slot at 0x57b9b70): the library installs the Fios
 * file system (vtable 0x168ea90, address point 0x168eaa0), built by
 * FUN_000098d0. */
class hkFileSystem : public hkReferencedObject
{
  public:
    /* Slot 5: a reader of the named file, through the flags (bit 0
     * buffered; the Fios file system's 0x1bb50). derived name. */
    virtual StreamReader *FUN_0001bb50(const char *name, int flags) = 0;
    /* Slots 6 to 10, the Fios file system's 0x1bb80, 0x1bbc0, 0x1bbe0,
     * 0x1bc00 and 0x1bc80: a writer of the named file, a file removed, a
     * directory created, the entry of a path and a listing of a directory.
     * derived names. */
    virtual hkStreamWriter *FUN_0001bb80(const char *name, int flags) = 0;
    virtual hkResult FUN_0001bbc0(const char *path) = 0;
    virtual hkResult FUN_0001bbe0(const char *path) = 0;
    virtual hkResult FUN_0001bc00(const char *path, FileSystemEntry &entry) = 0;
    virtual hkReferencedObject *FUN_0001bc80(const char *path, const char *pattern) = 0;
};

extern hkFileSystem *D_57b9b70; /* hkFileSystem's instance */

/* The native file reader of a file name (0x93180): the file opened, a
 * reference-counted reader over it (vtable 0x16a3550, the descriptor at
 * +0xc, whether it opened at +0x10), or null when the open fails. derived
 * name. */
StreamReader *FUN_00093180(const char *name);
/* The native file writer of a file name (0x91d50): opened through Fios
 * with the open flags in the third argument (the second is not read), a
 * reference-counted writer over the handle, or null. derived name. */
hkStreamWriter *FUN_00091d50(const char *name, int flags, u16 openFlags);

/* A directory listing's entry (derived names): the file system at +0, the
 * path (hkStringPtr) at +8, two 64-bit values from the entry's status at
 * +0x10 and +0x18, the kind at +0x20 (the listing at 0x1bc42 passes 1 or
 * 2 from bit 0 of the status). FUN_0001a700 sets them all. */
struct FileSystemEntry /* derived name */
{
    void FUN_0001a700(hkReferencedObject *fileSystem, const char *path, int flags, s64 value10,
                      s64 value18); /* derived name */

    hkReferencedObject *fileSystem;
    hkStringPtr path;
    s64 value10;
    s64 value18;
    int flags;
};

/* The Fios file system (vtable 0x168ea90, D14): slots 0 and 1 its implicit
 * destructors, slots 5 to 10 the interface over the sceFios imports. */
class FiosFileSystem : public hkFileSystem /* derived name */
{
  public:
    /* The class allocator: a block of the thread's heap (0x991d; defined
     * beside the router). */
    static void *operator new(unsigned long numBytes);

    /* Slot 5: a reader of the named file, through the flags. derived name. */
    StreamReader *FUN_0001bb50(const char *name, int flags);
    /* The reader handed back as the flags ask (0x1a7b0): with bit 0 the
     * reader is wrapped in a 0x38-byte buffered reader of 0x4000 bytes
     * (0x94170) and given up; a null reader stays null. derived name. */
    StreamReader *FUN_0001a7b0(StreamReader *reader, int flags);
    /* Slot 6 (0x1bb80): a writer of the named file, truncated when bit 1 of
     * the flags asks, handed back as the flags ask (0x1a850). derived
     * names. */
    hkStreamWriter *FUN_0001bb80(const char *name, int flags);
    hkStreamWriter *FUN_0001a850(hkStreamWriter *writer, int flags);
    hkResult FUN_0001bbc0(const char *path); /* vtable slot 7; derived name */
    hkResult FUN_0001bbe0(const char *path); /* vtable slot 8; derived name */
    /* Slot 9 (0x1bc00): the entry of a path from its status, its kind 1 or
     * 2 from bit 0 of the status flags; a failure when there is no status.
     * derived name. */
    hkResult FUN_0001bc00(const char *path, FileSystemEntry &entry);
    /* Slot 10 (0x1bc80): a listing of the directory (the current one for an
     * empty path) whose names pass the pattern, or null when it does not
     * open; the iterator's class is local to the file. derived name. */
    hkReferencedObject *FUN_0001bc80(const char *path, const char *pattern);
};

/* A reader interface whose slot 9 seeks and slot 10 tells (derived names):
 * the object of the vtable at 0x16a6400 (address point 0x16a6410; no type
 * info names it), built on the stack by FUN_00183350, implements it over
 * another at +0x10, offset by the int at +0x18: slots 5 to 8 forward to the
 * same slots of the inner reader (the folded forwarders 0xabf0, 0x89f0,
 * 0x89e0 and 0xaa530), slot 9 (FUN_00181ad0) seeks it, moving an absolute
 * position by the offset, slot 10 (FUN_00181af0) tells its position less
 * the offset, slot 11 is the shared false 0x1bad0. Slots 5 to 8 are not
 * recovered. */
class SeekableReader : public hkReferencedObject /* derived name */
{
  public:
    virtual void unknownVirtual5();
    virtual void unknownVirtual6();
    virtual void unknownVirtual7();
    virtual void unknownVirtual8();
    virtual int seek(int offset, int whence) = 0; /* vtable slot 9; derived name */
    virtual int tell() const = 0;                 /* vtable slot 10; derived name */
};

class OffsetSeekableReader : public SeekableReader /* derived name */
{
  public:
    int FUN_00181ad0(int offset, int whence); /* vtable slot 9; derived name */
    int FUN_00181af0() const;                 /* vtable slot 10; derived name */

    SeekableReader *reader; /* derived name */
    int start;              /* derived name */
};

/* A buffered stream reader (derived names; vtable address point 0x16a35d0,
 * constructor 0x94170, the reference-counted object's slots 2 to 4): the
 * stream at +0x10 (its reference count raised), what the stream's slot 9
 * returned at +0x18, the buffer at +0x20, the read position and the bytes in
 * the buffer at +0x28 and +0x2c, the buffer size at +0x30. Slot 9
 * (FUN_000946f0) returns the reader when the stream can seek; slot 10
 * (0x94700) empties the buffer and seeks the stream, slot 11 (0x94720) tells
 * the stream's position less what is still buffered; slot 5 (0x94580) is
 * readable while bytes are buffered, else asks the stream. */
class BufferedStreamReader : public StreamReader /* derived name */
{
  public:
    /* Out of line (0x94170): a reader over the stream, its reference
     * taken, with a buffer of bufferSize bytes from the thread's heap. */
    BufferedStreamReader(StreamReader *stream, int bufferSize);

    /* The class allocator, inline: the thread's heap (the file system's
     * 0x1a7e6). */
    static void *operator new(unsigned long numBytes);

    /* The reference-counted class delete: its deleting destructor 0x94230
     * frees at the recorded size, 0x38 by default. */
    static void operator delete(void *object, unsigned long numBytes);

    /* Out of line (0x942e0, slot 0): the stream's reference released and
     * the buffer given back to the thread's heap. */
    virtual ~BufferedStreamReader();

    hkBool isOk() const; /* vtable slot 5; derived name */
    /* Slot 6 (0x94360): what is buffered copied out first; while more is
     * asked, the buffer emptied and filled again from the stream, the
     * count read so far returned once the stream gives nothing; then the
     * rest from the buffer. */
    int read(void *buffer, int numBytes);
    /* Slot 7 (0x94490): what is buffered skipped first; past it the
     * buffer emptied, a 512th of the rest skipped in the stream and the
     * buffer filled again, then as much as it holds of what is left; the
     * count skipped. derived name. */
    int FUN_00094490(int numBytes);
    /* Slot 8 (0x945a0): none when more is asked than the buffer holds past
     * its first 512 bytes; when the bytes are not all buffered, the rest
     * moved to end on a 512-byte boundary and the buffer filled behind it;
     * then as many as are buffered copied out, the position kept. */
    int peek(void *buffer, int numBytes);
    BufferedStreamReader *FUN_000946f0();          /* vtable slot 9; derived name */
    hkResult FUN_00094700(int offset, int whence); /* vtable slot 10; derived name */
    int FUN_00094720() const;                      /* vtable slot 11; derived name */

    StreamReader *stream;         /* derived name */
    StreamReader *seekableStream; /* derived name */
    char *buffer;                 /* derived name */
    int position;                 /* derived name */
    int numBuffered;              /* derived name */
    int bufferSize;               /* derived name */
};

/* A job queue (derived names): its constructor 0x56c0 sets the pop and
 * finish functions at +0x18 and +0x20 to the dispatchers FUN_00005680 and
 * FUN_000056a0, and gives each job type in use (the count at +0x28) an
 * entry of 32 bytes from +0x130 whose pop and finish functions default to
 * 0x42d0 (returns 0) and 0x58a0 (returns 1). The queue calls the pop
 * function with a job and an output job (0x5155, the result compared with
 * 1) and the finish function with the data at +0x10, a job and an output
 * (0x62a0). A job's type is its byte at +1. */
struct hkJobQueueJob /* derived name */
{
    /* On 16 bytes: a job on the stack stands so (0x61a0 and 0x5020, at
     * rbp - 0x130), and the member's own read is known aligned (0x62d7
     * reads it and the type as one word). */
    u8 jobSubType __attribute__((aligned(16))); /* derived name */
    u8 jobType;                                 /* derived name */
};

struct hkJobQueue /* derived name */
{
    typedef int (*JobPopFunc)(hkJobQueue &queue, void *data, hkJobQueueJob &jobIn,
                              hkJobQueueJob &jobOut); /* derived name */
    typedef int (*FinishJobFunc)(hkJobQueue &queue, void *data, const hkJobQueueJob &jobIn,
                                 void *newJobOut); /* derived name */

    /* A queued job (derived name): 256 bytes, the queues' element (0x50f1
     * scales the head by 256 and copies 0xf8 bytes out), a job with its
     * data behind it. */
    struct JobQueueEntry : public hkJobQueueJob /* derived name */
    {
        u8 jobData[0xe8]; /* derived name */
    };

    /* What runs a job of a type and subtype: its status back, 0 when there
     * is a next job (0x5fc0). derived name. */
    typedef int (*ProcessJobFunc)(hkJobQueue &queue, JobQueueEntry &job);

    struct CustomJobType /* derived name */
    {
        ProcessJobFunc *processJobFuncs; /* derived name: by subtype */
        u32 unknown8;
        JobPopFunc popJobFunc;       /* derived name */
        FinishJobFunc finishJobFunc; /* derived name */
    };

    /* A job type and subtype with a queue of its own (derived names): the
     * first two from a record at +0x318, the queue's number (0x5a96,
     * 0x5aa6, 0x5ab1). */
    struct CustomJobSetup /* derived name */
    {
        int jobType;   /* derived name */
        u8 jobSubType; /* derived name */
        u8 queueId;    /* derived name */
    };

    /* What a finish function gives back when it makes a new job (0x62a0):
     * whether it goes in front, and the job. derived names. */
    struct NewJob /* derived name */
    {
        int priority; /* derived name: 0 goes in front (0x633e) */
        JobQueueEntry job;
    };

    /* Told of each job (slots 2 and 3; 0x5fc0). derived names. */
    class JobProfiler
    {
      public:
        virtual ~JobProfiler();
        virtual void onStartJob(int jobType, int jobSubType) = 0;
        virtual void onEndJob(int jobType) = 0;
    };

    /* The shared state (derived name), 0x220 bytes from the heap
     * (0x577a): a 16-bit count per job type from +0 (each cleared by the
     * constructor, 0x57fa), a mask of the job types in use at +0x20 (one
     * bit set per type, 0x5812), from +0x2a the number of threads waiting
     * on each semaphore, from +0x38 the job queues, each a ring of
     * entries. */
    struct DynamicData /* derived name */
    {
        s16 numActiveJobs[16]; /* derived name: raised as one is handed out (0x521a) */
        u32 jobTypesMask;      /* derived name */
        int unknown24;
        hkBool unknown28;
        /* From the thread's heap at its size (the destructor 0x5c80 gives
         * it back after the queues). */
        static void operator delete(void *object, unsigned long numBytes);

        u16 numThreadsWaiting[7];             /* derived name (0x54f0 widens it without a sign) */
        hkQueue<JobQueueEntry> jobQueues[20]; /* derived name */
        u8 unknown218[8];
    };

    /* A job type and subtype for one thread alone: a 12-byte record of the
     * array at +0x318 (0x5a93, 0x5aa2, 0x5abd). derived names. */
    struct Entry318 {
        int jobType;
        u8 jobSubType;
        int threadNumber;
    };

    /* derived name: when a job is queued and a thread waits for one,
     * wake one waiting thread: the first of the CPU queues from +0x50 to
     * +0x54 that holds a job and has a waiting thread; else, if any queue
     * holds a job, the first waiting thread from the first CPU queue on. */
    void FUN_00006480(DynamicData *data); /* derived name */

    /* The queue of a job (derived name): its setup's own, else its type's
     * (inline in 0x61a0, 0x62b8 to 0x6300). */
    int getQueueId(const hkJobQueueJob &job) const
    {
        for (int i = 0; i < numCustomJobSetups; i++) {
            if (static_cast<u8>(customJobSetups[i].jobType) == job.jobType &&
                job.jobSubType == customJobSetups[i].jobSubType) {
                return customJobSetups[i].queueId;
            }
        }
        return jobTypeQueuesBegin + job.jobType;
    }

    /* A thread that waits for a queue's jobs woken, else any that waits
     * (inline twice in 0x5020, 0x51d1 and 0x5237). derived name. */
    void releaseWaitingThread(int queueId, DynamicData *data)
    {
        if (numWaitingThreadSemaphores > queueId && data->numThreadsWaiting[queueId] != 0) {
            data->numThreadsWaiting[queueId]--;
            waitingThreadSemaphores[queueId]->FUN_0001a4a0(1);
        } else {
            FUN_00006480(data);
        }
    }

    /* Every waiting thread woken (inline twice in 0x5020, 0x54d7 and
     * 0x5580). derived name. */
    void releaseAllWaitingThreads(DynamicData *data)
    {
        for (int i = 0; i < numWaitingThreadSemaphores; i++) {
            int numThreads = data->numThreadsWaiting[i];
            data->numThreadsWaiting[i] = 0;
            for (; numThreads > 0; numThreads--) {
                waitingThreadSemaphores[i]->FUN_0001a4a0(1);
            }
        }
    }

    /* A job taken with the lock held, which it leaves (0x5020): a thread
     * woken for the queue a finished job's went to (-1 for none), then the
     * first job the thread's queues give; else, by the wait status, back
     * at once or after a wait, -1 to be asked again. derived name. */
    int FUN_00005020(int queueId, DynamicData *data, int waitStatus, JobQueueEntry &jobOut);

    /* The next job taken after an old one is finished (0x61a0; no old job,
     * the wait status 0 to wait for one). derived name. */
    int FUN_000061a0(const hkJobQueueJob *oldJob, JobQueueEntry &jobOut, int waitStatus);

    /* Every job run until the queue has none, each timed under its type's
     * name when asked (0x5fc0; a pool's worker runs it through
     * FUN_000076c0). derived name. */
    int FUN_00005fc0(bool addTimers);

    /* Out of line (0x56c0): the lock without spinning, the job types the
     * info asks for and the setup's defaults, the thread's number cleared,
     * the shared state from the thread's heap zeroed, the info's setup
     * assigned, each job type in use given the default functions and its
     * bit in the mask, the queue's dispatchers, no waiting threads' semaphores;
     * then FUN_000058b0 sets the rest up. derived name. */
    hkJobQueue(const JobQueueCinfo &cinfo);

    /* Run last by the constructor (0x58b0, a tail call). derived name. */
    void FUN_000058b0();

    /* Out of line (0x5c80): the shared state and its queues given back,
     * the waiting threads' semaphores deleted when the queue made them,
     * then the members. */
    ~hkJobQueue();

    hkCriticalSection criticalSection; /* derived name */
    DynamicData *data;                 /* derived name */
    JobPopFunc popJobFunc;             /* derived name */
    FinishJobFunc finishJobFunc;       /* derived name */
    int numCustomJobTypes;             /* derived name: the info's count */
    int threadQueuesBegin;  /* derived name: a queue for each group of threads (0x5930) */
    int customQueuesBegin;  /* derived name: a queue for each setup below (0x5aab) */
    int jobTypeQueuesBegin; /* derived name: a queue for each job type from here */
    int numJobQueues;       /* derived name */
    CustomJobSetup customJobSetups[2]; /* derived name */
    int numCustomJobSetups;            /* derived name */
    int cpuQueuesBegin;                /* derived name */
    int cpuQueuesEnd;                  /* derived name */
    int firstThreadSemaphoreIndex;     /* derived name: thread 0's row of queueOrder (0x5081) */
    u8 unknown5c[4];
    hkJobQueueHwSetup hwSetup; /* derived name */
    hkBool unknown80;
    hkSemaphore *waitingThreadSemaphores[5]; /* derived name */
    int numWaitingThreadSemaphores;          /* derived name */
    s8 queueOrder[5][22];                    /* derived name: the queues asked, -1 last (0x50a0) */
    s8 threadSemaphoreIndex[14];             /* derived name: by thread number (0x5076) */
    CustomJobType customJobs[15];            /* derived name */
    u64 unknown310;
    hkArray<Entry318> unknown318;
    JobProfiler *profiler; /* derived name */
};

int FUN_00005680(hkJobQueue &queue, void *data, hkJobQueueJob &jobIn,
                 hkJobQueueJob &jobOut); /* derived name */
int FUN_000056a0(hkJobQueue &queue, void *data, const hkJobQueueJob &jobIn,
                 void *newJobOut); /* derived name */

/* An allocator (derived name; vtable 0x168da00, address point 0x168da10,
 * no type info) built by its constructor 0xed40 at +0 of the router, whose
 * constructor 0xbb60 then clears +0x50 to +0x78: slots 0 and
 * 1 the shared 0x4ac0, 2 to 6 its own (0xef00, 0xef70, 0xef40, 0xef70,
 * 0xefd0), 7 to 12 the defaults. The pointer at +8 starts null. */
class Allocator0000ed40 : public AllocatorBase /* derived name */
{
  public:
    Allocator0000ed40();

    /* Slot 2 (0xef00): a block cut from the current slab, the size rounded
     * up to 16, while the slab has room; otherwise FUN_0000f090 finds one
     * (the same fast path is inlined at 0x41390). */
    virtual void *blockAlloc(int numBytes);

    /* Slot 4 (0xef40): the requested size rounded up to 16 in place, then
     * the same fast path. */
    /* Slot 3 (0xef70; slot 5 holds the same body): a block at the top of
     * the current slab, and not its first, popped in place; any other
     * through the slow path at its rounded size. */
    virtual void blockFree(void *pointer, int numBytes);

    virtual void *FUN_00008d70(int &numBytes);

    /* Slot 6 (0xefd0): both sizes rounded up to 16; the top block of the
     * slab grown or shrunk in place when the new size still fits, any
     * other moved to a new block and the old one freed. */
    virtual void *FUN_00008d90(void *pointer, int oldNumBytes, int &numBytesInOut);

    /* The slow path (0xf090): a request larger than a slab goes to the
     * allocator at +0x40, the rest to a new slab. derived name. */
    void *FUN_0000f090(int numBytes);

    /* The free's slow path (0xf460, called directly by 130 sites; slot 3
     * inlines it): a block larger than a slab goes back to the allocator at
     * +0x40, one count fewer kept outside; a block that ends at the current
     * top becomes the top, and FUN_0000f1e0 takes the freed blocks below it
     * off too; any other is recorded by FUN_0000f2f0. derived names. */
    void FUN_0000f460(void *pointer, int numBytes);
    /* After the top moved down (0xf1e0, tail-called by 0xef70 and 0xf460):
     * the blocks freed out of order that end at the top popped, the top
     * moving down to each one's start; the slabs above the top given up
     * but the last, the latest kept at +0x30 and the one kept before it
     * freed; then the end and the first freed block's end set again.
     * derived name. */
    void FUN_0000f1e0();
    void FUN_0000f2f0(void *pointer, int numBytes);

    /* Taken down (0xee00; a thread router's taking down passes null): the
     * current and the spare slab given back, what it keeps beside them
     * emptied and freed, all through the internal allocator; the three
     * allocators handed out when asked for. derived name. */
    void FUN_0000ee00(AllocatorBase **allocatorsOut);

    /* Set up over its three allocators (0xed60; the thread's router setup
     * 0xc590 calls it): what it keeps beside its slabs from the internal
     * allocator, no slab yet. derived name. */
    void FUN_0000ed60(AllocatorBase *newSlabAllocator, AllocatorBase *newLargeAllocator,
                      AllocatorBase *newInternalAllocator, int newSlabSize);

    /* What the allocator keeps beside its slabs (derived names): the blocks
     * freed out of order at +0 (24 bytes each, 0xf1e0 walks them), a second
     * array at +0x10, the count of blocks the allocator at +0x40 holds at
     * +0x20; built empty in a block of the internal allocator (0xed88). */
    struct Impl {
        /* A block freed out of order: its start and its end (0xf1e0 pops
         * the ones that end at the top). derived names. */
        struct FreeBlock {
            char *start;
            char *end;
            /* The slab it sits in, by index into the slabs at +0x10 (0xf16f
             * stores the count less one). derived name. */
            int slabIndex;
            u8 unknown14[4];
        };

        Impl() : numExternalAllocations(0) {}

        static void *operator new(unsigned long, void *where)
        {
            return where;
        }

        hkArray<FreeBlock> freeBlocks;
        hkArray<void *> array10;
        int numExternalAllocations;
    };

    Impl *pointer8; /* derived name */
    int slabSize;   /* derived name */
    char *cur;      /* derived name */
    char *end;      /* derived name */
    /* The current slab's start (0xf175 sets it with a new slab); the free's
     * fast path never pops the block there. derived name. */
    char *slabStart;
    char *pointer30;                  /* derived name */
    AllocatorBase *slabAllocator;     /* derived name */
    AllocatorBase *largeAllocator;    /* derived name */
    AllocatorBase *internalAllocator; /* derived name */
};

/* The thread's memory router (derived name): FUN_0000bb40 makes the router
 * the thread's (the %fs-relative slot at 0x16d80b8 the allocators read);
 * FUN_014aff00, in the game region, then gives the thread a 0x28-byte block
 * from the router's heap at +0x60, kept in the slot at 0x16d80d0. */
struct hkMemoryRouter /* derived name */
{
    /* The constructor (0xbb60; the memory system's 0xc2d0, the worker
     * context's 0x8f591 and the game at 0xe993ca build one): the stack
     * allocator built, the four allocators and the fields after them
     * cleared. */
    hkMemoryRouter();

    /* Built first by the router's constructor (0xbb69); its destructor,
     * AllocatorBase's, is the router's (the tail jump at 0x8f62d). */
    Allocator0000ed40 stack; /* derived name */
    /* The allocator the adaptor of vtable 0x168d430 forwards to (0xac60).
     * derived name. */
    AllocatorBase *allocator50;
    /* The temporary allocator (FUN_0000c590 sets it), also the heap
     * FUN_0000bcf0 frees through and the adaptor of vtable 0x168d530
     * forwards to (0xaf80). */
    AllocatorBase *temp58; /* derived name */
    /* The allocator the adaptor of vtable 0x168d4b0 forwards to (0xadf0).
     * derived name. */
    AllocatorBase *allocator60;
    void *pointer68; /* derived name */
    /* The router's place in the memory system's thread records, kept as a
     * pointer-sized word (0xc590 stores the index as 64 bits, 0xc827 reads
     * its low 32). derived name. */
    void *userData;
    int int78; /* derived name */
};

/* The memory system's interface, Havok's abstract hkMemorySystem: the
 * instance the global at 0x57b7ba0 holds is reached through it. No vtable
 * of its own is stored (the derived constructor's store overwrites it), so
 * it has no row. The slots are the derived vtable's 2 to 17. */
class hkMemorySystem
{
  public:
    /* Out of line and empty (0x6c80, hkMemorySystem.cpp). */
    virtual ~hkMemorySystem();

    /* Its delete frees nothing: the system lives in storage its setup gives
     * it (FUN_00001140), so the free-list system's deleting destructor
     * 0xc350 is a jump to the complete one. */
    static void operator delete(void *, unsigned long) {}

    /* Slot 2 (0xc490): set up with the sizes, under the flags (the setup
     * passes 3); the main thread's router back. derived name. */
    virtual hkMemoryRouter *FUN_0000c490(const SizePair00006c30 &sizes, int flags) = 0;
    /* Slot 3 (0xc510): the buffer given back to the base allocator, then
     * the main router taken down and the allocator interface collected;
     * the base allocator forgotten (the quit at 0x17ab0 passes 3). */
    virtual hkResult mainQuit(int flags) = 0;
    virtual void threadInit(hkMemoryRouter &router, const char *name,
                            int flags) = 0; /* derived name */
    /* Slot 5 (0xc810): the thread's router taken down by the flags: its
     * stack allocator and temporary allocator (2), then its record and
     * the router itself (1). */
    virtual void threadQuit(hkMemoryRouter &router, int flags) = 0; /* derived name */
    virtual void unknownVirtual6() = 0;
    virtual void unknownVirtual7() = 0;
    virtual void unknownVirtual8() = 0;
    virtual void unknownVirtual9() = 0;
    virtual void unknownVirtual10() = 0;
    virtual void
    getMemoryStatistics(hkArray<struct MemoryStatisticsEntry> &entries) = 0; /* slot 11 */
    virtual void unknownVirtual12() = 0;
    /* Slots 13 and 14 (0xd080 and 0xd0a0): the collection of a thread's
     * router and of what the threads share; slot 15 (0x6cb0), the
     * interface's own, runs the calling thread's, then the shared one.
     * derived names. */
    virtual void garbageCollectThread(hkMemoryRouter &router) = 0;
    virtual void garbageCollectShared() = 0;
    virtual void garbageCollect();
    virtual void unknownVirtual16() = 0;
    /* Slot 17: the debug interface, null here (the shared 0x42d0); the
     * monitor stream's reset asks for it (0xecb6). derived name. */
    virtual void *getDebugInterface() = 0;
    /* Slot 18 (0xd0b0): the memory in use recorded in a snapshot. derived
     * name. */
    virtual hkResult getMemorySnapshot(MemorySnapshot00011280 &snapshot) const = 0;
};

/* The free-list memory system (D14's row for vtable 0x168d680, stored by
 * the constructor 0xc270 and the complete destructor 0xc360): its slot 4
 * (0xc590) loads the path of hkFreeListMemorySystem.cpp
 * (config/homes.base.txt). The base allocator at +8 (the constructor's
 * first argument), the sizes slot 2 was set up with at +0x10, the
 * allocator and its interface at +0x18 and +0x20, a block-list allocator
 * over the base allocator at +0x28, the main thread's router at +0x80, the
 * buffer allocator at +0x100, one record per thread from +0x550, a
 * critical section at +0x6f50 and the flags at +0x6f60. */
class hkFreeListMemorySystem : public hkMemorySystem
{
  public:
    /* Out of line (0xc270): the members built in order, the sizes (0,
     * 32768), each thread's record, the critical section with no spin. */
    hkFreeListMemorySystem(AllocatorBase *base, AllocatorBase *allocator,
                           AllocatorInterface *allocatorInterface, int flags);
    virtual ~hkFreeListMemorySystem();
    virtual hkMemoryRouter *FUN_0000c490(const SizePair00006c30 &sizes, int flags);
    virtual hkResult mainQuit(int flags);
    virtual void threadInit(hkMemoryRouter &router, const char *name, int flags); /* derived name */
    virtual void threadQuit(hkMemoryRouter &router, int flags);                   /* derived name */
    virtual void unknownVirtual6();
    virtual void unknownVirtual7();
    virtual void unknownVirtual8();
    virtual void unknownVirtual9();
    virtual void unknownVirtual10();
    /* Slot 11 (0xc8c0): the statistics of the system's allocators,
     * one named entry each. */
    virtual void getMemoryStatistics(hkArray<MemoryStatisticsEntry> &entries);
    virtual void unknownVirtual12();
    virtual void garbageCollectThread(hkMemoryRouter &router);
    virtual void garbageCollectShared();
    virtual void unknownVirtual16();
    virtual void *getDebugInterface();
    /* Slot 18 (0xd0b0): the system's provider, the buffer as the solver's,
     * the heap's own record under it, and the blocks drawn for the debug
     * allocator with their headers and slack; failure without an allocator
     * interface or when it records nothing. derived name. */
    virtual hkResult getMemorySnapshot(MemorySnapshot00011280 &snapshot) const;

    /* The flags' bits (derived names): the main thread's router (1), the
     * buffer allocator's buffer (2). */
    enum { FLAG_ROUTER = 1, FLAG_TEMPORARY = 2 };

    AllocatorBase *baseAllocator; /* derived name */
    SizePair00006c30 frameInfo;   /* derived name */
    /* Slot 12 (0xd2b0) returns it. derived name. */
    AllocatorBase *allocator18;
    /* Slots 6 to 9, 14 and 20 (0xd230 to 0xd2c0) forward to it, when
     * there is one. derived name. */
    AllocatorInterface *extended20;
    BlockListAllocator blockListAllocator; /* derived name */
    hkMemoryRouter mainRouter;             /* derived name */
    /* The buffer allocator at +0x100 (slot 8, FUN_0000d270, asks it). */
    BufferAllocator bufferAllocator; /* derived name */

    /* One record per thread router (derived names): the thread's allocator,
     * a pointer, the thread's name (0xc721) and the record's in-use flag,
     * which taking the router down clears (0xc870, 0xc87c); the constructor
     * clears the name and the flag (0xc308, 0xc313). */
    struct ThreadData {
        ThreadData() : name(0), inUse(false) {}

        ThreadMemory memory;
        void *pointer190;
        const char *name;
        bool inUse;
    };

    ThreadData threads[64]; /* derived name */
    hkCriticalSection lock; /* derived name */
    /* Set by the constructor from its fifth argument; bit 2 gives each
     * thread its own allocator (FUN_0000c590). */
    s32 flags; /* derived name */
};

/* The thread's router, a thread-local pointer: the TLS segment's template
 * is at 0x16dc060 (0x70 bytes, 4 of them initialised, alignment 8), and the
 * GOT slot 0x16d80b8 holds this object's offset from the thread pointer,
 * -0x60, which places it at +0x10 of the template. Every reader adds that
 * slot to %fs:0. */
extern __thread hkMemoryRouter *D_16dc070;

/* A string the thread's heap holds freed, inline: the string handed in
 * first, the heap read inside (the patch manager's index frees its names
 * so, the value's call at 0x19a0d6 before the router's read). derived
 * name. */
inline void freeHeapString(char *string) /* derived name */
{
    FUN_0000bc80(*D_16dc070->temp58, string);
}

/* The runtime given back to the thread's heap at its recorded size when
 * there is one (a pointer of 0 or 1 holds none: `cmp 2; jb`, 0x700e1), then
 * the data's reference released (the member's destructor). */
inline hknpConstraint::~hknpConstraint()
{
    if (reinterpret_cast<hkUlong>(runtime) > 1) {
        D_16dc070->temp58->blockFree(runtime, runtimeSize);
    }
}

/* The thread's 0x28-byte block (derived name): FUN_014aff00 allocates it
 * from the router's heap at +0x60 and clears it; the GOT slot 0x16d80d0
 * holds its thread-local pointer's offset, -0x58, +0x18 of the TLS
 * template. FUN_0000ead0 gives back the buffer it records (+0 to +0x10,
 * owned when the byte at +0x20 is set), reading the pointer itself; its
 * argument is the block. */
struct ThreadBuffer /* derived name */
{
    /* A value command (derived names): the "Mf" marker and its text, and
     * the value, 16 bytes in the stream. */
    struct AddValueCommand {
        const char *commandAndMonitor;
        float value;
    };

    /* The timer commands (derived names): the marker and its name, the low
     * half of the time-stamp counter, 16 bytes in the stream; a list's
     * begin adds the name of its first split, 24 bytes. */
    struct TimerCommand {
        const char *commandAndMonitor;
        u32 time0;
    };

    struct TimerBeginListCommand : public TimerCommand {
        const char *nameOfFirstSplit;
    };

    /* A timer list begun (an "Lt" name and its first "St" split) and ended
     * (the "lt" marker) when the stream has room, the time read last (the
     * world's tasks, 0x48670 and 0x487c0, time their step this way, the
     * stream read once for both). derived names. */
    /* The time-stamp counter's low word, read through inline assembly as
     * the library's monitor does (docs/DECISIONS.md D34: the base keeps
     * each path's rdtsc where a tail merge would have joined the machine
     * instruction, 3.3 BranchFolding.cpp:340-346; the asm emits the read,
     * nothing else). derived name. */
    static u32 readTimeStampCounter()
    {
        unsigned int low;
        unsigned int high;
        __asm__ __volatile__("rdtsc" : "=a"(low), "=d"(high));
        return low;
    }

    void timerBeginList(const char *name, const char *firstSplit)
    {
        if (end < capacityMinus16) {
            TimerBeginListCommand *command = reinterpret_cast<TimerBeginListCommand *>(end);
            command->commandAndMonitor = name;
            command->nameOfFirstSplit = firstSplit;
            command->time0 = readTimeStampCounter();
            end = reinterpret_cast<char *>(command + 1);
        }
    }

    /* One timer begun ("Tt" and its name) and ended (the "Et" marker), as
     * the world's ray cast times itself (0x35d40). derived names. */
    void timerBegin(const char *name)
    {
        if (end < capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(end);
            command->commandAndMonitor = name;
            command->time0 = readTimeStampCounter();
            end = reinterpret_cast<char *>(command + 1);
        }
    }

    /* The next split of a timer list ("St" and its name), as the collide
     * task's batches time themselves (0x15ecf4). derived name. */
    void timerSplitList(const char *name)
    {
        if (end < capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(end);
            command->commandAndMonitor = name;
            command->time0 = readTimeStampCounter();
            end = reinterpret_cast<char *>(command + 1);
        }
    }

    void timerEnd(const char *name)
    {
        if (end < capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(end);
            command->commandAndMonitor = name;
            command->time0 = readTimeStampCounter();
            end = reinterpret_cast<char *>(command + 1);
        }
    }

    void timerEndList(const char *name)
    {
        if (end < capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(end);
            command->commandAndMonitor = name;
            command->time0 = readTimeStampCounter();
            end = reinterpret_cast<char *>(command + 1);
        }
    }

    /* Allocated from the router's heap (FUN_014aff00: slot 2 of +0x60 with
     * the stream's size). */
    static void *operator new(unsigned long numBytes)
    {
        return D_16dc070->allocator60->blockAlloc(static_cast<int>(numBytes));
    }

    /* The stream given a buffer of a size (0xeb90; a pool's worker sizes
     * its thread's stream with it, 0x7201). derived name. */
    void FUN_0000eb90(int size);

    /* The stream emptied; under a debug memory system the warning value
     * written into the calling thread's stream (0xeca0, called by 0x72fc).
     * derived name. */
    void FUN_0000eca0();

    char *start;                     /* derived name */
    char *end;                       /* derived name */
    char *capacity;                  /* derived name */
    char *capacityMinus16;           /* derived name: the last position a command fits */
    bool isBufferAllocatedOnTheHeap; /* derived name */
};

extern __thread ThreadBuffer *D_16dc078;

/* A timer kept by its owner between steps and written to the stream whole
 * under a new name (0x17aeb0 copies 20 bytes, the record's data size: the
 * value at +0x10 after the two counters). derived names. */
/* A marker: the name alone, 8 bytes in the stream. derived name. */
struct TimerMarker /* derived name */
{
    const char *commandAndMonitor;
};

struct TimerRecordBase /* derived name */
{
    const char *commandAndMonitor;
    u32 time0;
    u32 time1;
};

struct TimerRecord : public TimerRecordBase /* derived name */
{
    u32 value;
};

/* The collision timers' writers (0x17a3c0, 0x17a680, 0x17a970, 0x17abe0)
 * write their markers, counts and timers through these. */
/* A marker written to the stream when it has room (derived name). */
inline void addMarker(ThreadBuffer &stream, const char *name)
{
    if (stream.end < stream.capacityMinus16) {
        TimerMarker *command = reinterpret_cast<TimerMarker *>(stream.end);
        command->commandAndMonitor = name;
        stream.end = reinterpret_cast<char *>(command + 1);
    }
}

/* A count written as a value when it is not zero and the stream has room
 * (derived name): the count read again for the value, after the name is
 * written. */
inline void addCount(ThreadBuffer &stream, const char *name, const u32 &count)
{
    if (count) {
        if (stream.end < stream.capacityMinus16) {
            ThreadBuffer::AddValueCommand *command =
                reinterpret_cast<ThreadBuffer::AddValueCommand *>(stream.end);
            command->commandAndMonitor = name;
            command->value = float(count);
            stream.end = reinterpret_cast<char *>(command + 1);
        }
    }
}

/* A timer's record copied into the stream as a "Wt" command when it has
 * room (derived name). */
inline void addTimer(ThreadBuffer &stream, const TimerRecord &timer)
{
    if (stream.end < stream.capacityMinus16) {
        TimerRecord *command = reinterpret_cast<TimerRecord *>(stream.end);
        *command = timer;
        command->commandAndMonitor = "Wt";
        stream.end = reinterpret_cast<char *>(command + 1);
    }
}

/* The parts of a collision's timers, each a record that writes itself; each
 * stands in two groups or three. The stream is HK_RESTRICT
 * (docs/DECISIONS.md D9): a part does not read the stream's limit again
 * behind the stores through its end (0x17a9c9, 0x17ab10, 0x17a4a0,
 * 0x17a52e). */
/* The box query (derived names): the whole of it, its sort, the hits
 * (0x17a9ab, 0x17ac36). */
struct QueryAabbTimers /* derived name */
{
    TimerRecord queryAabb;
    TimerRecord sort;
    u32 numHits;

    void addToStream(ThreadBuffer &HK_RESTRICT stream) const /* derived name */
    {
        addMarker(stream, "YtQueryAabb");
        addCount(stream, "MinumHits", numHits);
        if (sort.value) {
            addMarker(stream, "Ytsort");
            addTimer(stream, sort);
        }
        addTimer(stream, queryAabb);
    }
};

/* The contact cache's reuse (derived names): its time, the caches reused
 * (0x17a47f, 0x17aa75, 0x17ad31). */
struct ReuseContactCacheTimers /* derived name */
{
    TimerRecord reuseContactCache;
    u32 numCachesReused;

    void addToStream(ThreadBuffer &HK_RESTRICT stream) const /* derived name */
    {
        addMarker(stream, "YtreuseContactCache");
        addCount(stream, "MicompositeNumCachesReused", numCachesReused);
        addTimer(stream, reuseContactCache);
    }
};

/* The contact cache's check (derived names): its time, the two limits
 * exceeded (0x17a3df, 0x17aaeb, 0x17adb0). */
struct CheckContactCacheTimers /* derived name */
{
    TimerRecord checkContactCache;
    u32 numMaxRotationExceeded;
    u32 numMaxPositionExceeded;

    void addToStream(ThreadBuffer &HK_RESTRICT stream) const /* derived name */
    {
        addMarker(stream, "YtcheckContactCache");
        addCount(stream, "MimaxRotationExceeded", numMaxRotationExceeded);
        addCount(stream, "MimaxPositionExceeded", numMaxPositionExceeded);
        addTimer(stream, checkContactCache);
    }
};

/* A convex pair (derived names): the whole of it, its GSK query with the
 * two counts (0x17a4f3, 0x17a761). */
struct CvxCvxTimers /* derived name */
{
    TimerRecord cvxCvx;
    TimerRecord gsk;
    u32 numRerunGskBecauseOfNormal;
    u32 numSkippedSinceNoPredictedHit;

    /* `inline` by docs/DECISIONS.md D174 (I): its measured cost is 225, the
     * inliner's limit itself, and only a cost under the limit goes in line
     * without the hint; the base holds it in line at 0x17a4f3 and
     * 0x17a761. */
    inline void addToStream(ThreadBuffer &HK_RESTRICT stream) const /* derived name */
    {
        addMarker(stream, "YtCvxCvx");
        addMarker(stream, "YtGsk");
        addCount(stream, "MirerunGskBecauseOfNormal", numRerunGskBecauseOfNormal);
        addCount(stream, "MiskippedSinceNoPredictedHit", numSkippedSinceNoPredictedHit);
        addTimer(stream, gsk);
        addTimer(stream, cvxCvx);
    }
};

/* The convex against convex collision's timers (derived names, after the
 * markers 0x17a3c0 writes): the whole of it, the contact cache's check and
 * reuse, the pair, the Jacobians' build. */
struct ConvexTimers0017a3c0 /* derived name */
{
    TimerRecord total;
    CheckContactCacheTimers check;
    ReuseContactCacheTimers reuse;
    CvxCvxTimers pair;
    TimerRecord buildJac;
};

/* The timers of a composite's children (derived names, after the markers
 * 0x17a680 writes): the shapes' data and leaves fetched, a cache created,
 * the convex pair, a convex against a plane, the welding modifier, the
 * modifiers run. */
struct ChildTimers0017a680 /* derived name */
{
    u8 unknown0[0x20];
    TimerRecord getData;
    TimerRecord getLeafShapes;
    TimerRecord createNewCache;
    CvxCvxTimers pair;
    TimerRecord cvxVsPlane;
    u8 unknownb8[0x18];
    TimerRecord weldingModifier;
    TimerRecord processModifiers;
};

/* The convex against composite collision's timers (derived names, after
 * the markers 0x17a970 writes): the whole of it, the box query, the contact
 * cache's reuse and check, then the children's. */
struct CompositeTimers0017a970 /* derived name */
{
    TimerRecord total;
    QueryAabbTimers query;
    ReuseContactCacheTimers reuse;
    CheckContactCacheTimers check;
    ChildTimers0017a680 children;
};

/* The composite against composite collision's timers (derived names, after
 * the markers 0x17abe0 writes): the whole of it, the bounds' check and
 * query, the query alone, the contact cache's check, the children's, the
 * cache's reuse. */
struct CompositeTimers0017abe0 /* derived name */
{
    TimerRecord total;
    TimerRecord checkAndQueryAabb;
    QueryAabbTimers query;
    CheckContactCacheTimers check;
    ChildTimers0017a680 children;
    ReuseContactCacheTimers reuse;
};

/* The writers of the convex pair's timers and of the children's: neither
 * hands the stream on, and the limit is held over their first stores
 * (0x17a3df; 0x17a69f, 0x17a6cb), so it is HK_RESTRICT here too (D9). */
void FUN_0017a3c0(const ConvexTimers0017a3c0 &timers, /* derived name */
                  ThreadBuffer &HK_RESTRICT stream);
void FUN_0017a680(const ChildTimers0017a680 &timers, /* derived name */
                  ThreadBuffer &HK_RESTRICT stream);
void FUN_0017a970(const CompositeTimers0017a970 &timers, ThreadBuffer &stream); /* derived name */
void FUN_0017abe0(const CompositeTimers0017abe0 &timers, ThreadBuffer &stream); /* derived name */

/* An owner of step timers (derived name): two records at +0xa8 and +0xc0,
 * the Sdf section's whole and its Jacobians' build, the second written only
 * when its value is set, two groups at +0xd8 and +0x268 that write their own
 * (FUN_0017a970, FUN_0017abe0), and the flag at
 * +0x410 that turns the writing on; FUN_0017a3c0 writes the convex timers
 * at +0 first. Its writer is called by 0x15c5f0 (0x15d77d). */
struct StepTimers /* derived name */
{
    /* 0x17aeb0. derived name. */
    void FUN_0017aeb0(ThreadBuffer &stream);

    ConvexTimers0017a3c0 convex;      /* derived name */
    TimerRecord sdfTimer;             /* derived name */
    TimerRecord buildJacTimer;        /* derived name */
    CompositeTimers0017a970 groupD8;  /* derived name */
    CompositeTimers0017abe0 group268; /* derived name */
    bool enabled;                     /* derived name */
};

void FUN_0000ead0(ThreadBuffer *buffer); /* derived name */

inline void *hknpRefMassDistribution::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkMultipleVertexBuffer::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkMemoryResourceHandle::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkReferencedObjectLock::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *FileImageSource::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkObjectCopier::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *Object0019a7c0::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkHardwareInfo::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkpLinearParametricCurve::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hknpGlobals::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkTypeInfoRegistry::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkVtableClassRegistry::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkBuiltinTypeRegistry::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *FiosFileSystem::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *Object0000b330::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hknpVehicleDriverInputAnalogStatus::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *BufferedStreamReader::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkBufferedStreamWriter::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *LoadedImage::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *FiosStreamReader::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkCriticalSection::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkDebugDisplay::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkProcessFactory::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hkUuidPseudoRandomGenerator::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hknpShapeKeyMask::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *BroadPhaseTasks0018d640::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

/* The broad phase's tasks come from and go back to the calling thread's
 * heap at their size (the deleting destructors 0x13e50, 0x6c810 and
 * 0x18ced0 test the object first). */
inline void *hknpBroadPhaseUpdateDirtyBodiesTask::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpBroadPhaseUpdateDirtyBodiesTask::operator delete(void *object,
                                                                 unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void *hknpBroadPhaseUpdateLayerTask::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpBroadPhaseUpdateLayerTask::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void *hknpBroadPhaseExportNewPairsTask::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpBroadPhaseExportNewPairsTask::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void *hknpBroadPhaseUpdateFinishedTask::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpBroadPhaseUpdateFinishedTask::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void *BroadPhaseCollideTask::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void BroadPhaseCollideTask::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void hkJobQueue::DynamicData::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void *hkSemaphore::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hkSemaphore::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

template <typename T> inline void *hkQueue<T>::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

template <typename T> inline void hkQueue<T>::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

template <typename T> inline hkQueue<T>::~hkQueue()
{
    if (capacity) {
        D_16dc070->temp58->blockFree(data, capacity * int(sizeof(T)));
    }
}

/* Room for n elements: twice the capacity, or n when that is more, from the
 * thread's heap; the elements copied over from the head in order (in one
 * piece, or the run to the end and then the run from the start), the head
 * at 0 and the tail after the last; the old block given back. */
template <typename T> void hkQueue<T>::setCapacity(int n)
{
    if (capacity < n) {
        int newCapacity = capacity * 2;
        if (newCapacity < n) {
            newCapacity = n;
        }
        T *newData = static_cast<T *>(D_16dc070->temp58->blockAlloc(newCapacity * int(sizeof(T))));
        if (newData && data) {
            if (elementsInUse) {
                if (tail <= head) {
                    const int numToEnd = capacity - head;
                    const int numFromStart = tail;
                    FUN_00017e70(newData, data + head, numToEnd * sizeof(T));
                    FUN_00017e70(newData + numToEnd, data, numFromStart * sizeof(T));
                } else {
                    FUN_00017e70(newData, data + head, elementsInUse * sizeof(T));
                }
            }
            head = 0;
            tail = elementsInUse;
        }
        if (capacity) {
            D_16dc070->temp58->blockFree(data, capacity * int(sizeof(T)));
        }
        data = newData;
        capacity = newCapacity;
    }
}

inline void hknpShapeKeyMask::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void hknpWorldObject4f8::Entry18::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
    }
}

inline void *BlockCache::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void BlockCache::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void Object00065f20::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void SolveData0016e0e0::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void BroadPhaseTasks0018d640::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void RefArrays::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
    }
}

inline void *Elements000760c0::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void Elements000760c0::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
    }
}

template <typename T, int N, typename Allocator>
inline void hkInplaceArray<T, N, Allocator>::optimizeCapacity()
{
    if (this->data != storage &&
        (this->capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
        const int newCapacity = hkNextPowerOf2(this->size);
        if (newCapacity < N) {
            FUN_00000bf0(hkContainerHeapAllocator::get(), this, sizeof(T), storage, N);
        } else if (newCapacity < this->getCapacity()) {
            FUN_00000bf0(hkContainerHeapAllocator::get(), this, sizeof(T), HK_NULL, newCapacity);
        }
    }
}

inline void *Object00015700::Block::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void Object00015700::Block::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
    }
}

inline void *UnionFindParents::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *UnionFind::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void UnionFindParents::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void UnionFind::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void hknpCompoundShapeInternalsKeyMask::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void hkcdStaticTree::DefaultTreeStorage6::operator delete(void *object,
                                                                 unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, int(numBytes));
}

inline void hkcdDynamicTree::DefaultTree48Storage::operator delete(void *object,
                                                                   unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, int(numBytes));
}

inline void *hkSlot::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(int(numBytes));
}

inline void *ShapeWatcher::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(int(numBytes));
}

inline void ShapeWatcher::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, int(numBytes));
}

inline void hkSlot::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void StackTracer::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void hknpCollisionQueryCollector::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void hknpWorldObject1d0Small::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

inline void QueryProcessor0010b090::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

/* The class allocator's delete of the reference-counted classes (derived
 * name): the object goes back to the thread's heap at the size its
 * allocation recorded in the top 16 bits of memSizeAndRefCount, or at the
 * class's own size when none was recorded (0xffff). It has no null test:
 * the deleting destructors that inline it free unconditionally (one body per
 * class size, folded by the linker: 0x4060 for 16 bytes, 0xd990 for 32,
 * cited by every vtable of an empty destructor of that size). Written as
 * Havok's class allocator macro expands, the size read inside the call's
 * argument: the heap's object expression (the thread's router) is read
 * first, which the game's deleting destructors keep (0x13cbfc0, cookbook
 * 36950); the library's 540 rows over the 213 units that use it compile to
 * the same bytes either way (round 1575D). */
inline void freeReferencedObject(void *object, unsigned long numBytes) /* derived name */
{
    const hkReferencedObject *referenced = static_cast<hkReferencedObject *>(object);
    D_16dc070->temp58->blockFree(object, (referenced->memSizeAndRefCount >> 16) == 0xffff
                                             ? int(numBytes)
                                             : int(referenced->memSizeAndRefCount >> 16));
}

inline void hkCriticalSection::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, int(numBytes));
}

inline void hkDebugDisplay::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkProcessFactory::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkIndexedTransformSet::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkMemoryResourceHandle::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hkpWrappedConstraintData::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hkpWrappedConstraintData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkUuidObject::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void Object00185000::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkReferencedObjectLock::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxBlob::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void RefArrays0005a230::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkPlatformObjectWriter::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void Object0019a7c0::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hknpExternMeshShapeData::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpExternMeshShapeData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxVertexBuffer::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxVertexAnimation::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void Object0000b330::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpShape::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpCompoundShape::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void LoadedImage::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkXmlParser::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkMonitorStreamColorTable::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxEnum::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxMaterialEffect::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxMesh::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkMultipleVertexBuffer::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkStorageSkinnedMeshShape::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxMaterialShaderSet::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxNodeSelectionSet::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *Object0019a230::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *ClassVersionIndex0019a0b0::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void Object0019a230::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkBufferedStreamWriter::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void ClassVersionIndex0019a0b0::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, int(numBytes));
}

inline void hknpPairCollisionFilter::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpVehicleData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpMaterialPalette::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

/* The map's own destructor, out of line and empty: defined in the pair
 * filter's file, where the filter's destructor holds it (0x1671f0), and
 * called by the constraint filter's (0x159c7b), where the linker folded it
 * onto the shared empty body 0x158a30 (as 0xe5c0 for the pointer maps). */
void FUN_00158a30(hknpPairCollisionFilterMapPairFilterKeyOverrideType *self); /* derived name */

inline hknpPairCollisionFilterMapPairFilterKeyOverrideType::
    ~hknpPairCollisionFilterMapPairFilterKeyOverrideType()
{
    FUN_00167170(hkContainerHeapAllocator::get());
    FUN_00158a30(this);
}

inline void hkMemoryMeshTexture::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkMemoryMeshMaterial::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxEnvironment::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkMemoryMeshVertexBuffer::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxAnimatedVector::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxTriangleSelectionChannel::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxVertexVectorDataChannel::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxVertexFloatDataChannel::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxVertexIntDataChannel::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxAnimatedQuaternion::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxEdgeSelectionChannel::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxAnimatedMatrix::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxAnimatedFloat::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxVertexSelectionChannel::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdPlanarGeometryPolygonCollection::operator delete(void *object,
                                                                 unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdStaticAabbTree::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdDynamicAabbTree::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxSpline::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpTyremarksWheel::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdPlanarCsgOperand::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpCompressedMeshShapeData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpDynamicCompoundShapeData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxBlobMeshShape::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hknpMotionPropertiesLibrary::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpMotionPropertiesLibrary::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxMesh::UserChannelInfo::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxTextureFile::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxMaterialShader::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdPlanarGeometryVertexStorage::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkVtableClassRegistry::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkBuiltinTypeRegistry::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkpLimitedHingeConstraintData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkp6DofConstraintData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkpPointToPathConstraintData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkpPrismaticConstraintData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkpLinearClearanceConstraintData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkTypeInfoRegistry::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hkDynamicClassNameRegistry::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void FiosStreamReader::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void BufferedStreamReader::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkDynamicClassNameRegistry::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkAlignSceneToNodeOptions::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hkXmlParser::Node::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void XmlStartElement::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void XmlEndElement::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void XmlCharacters::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void FileImageSource::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hknpBodyQualityLibrary::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpBodyQualityLibrary::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpRefMaterial::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpGlobals::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxTextureInplace::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkRefCountedProperties::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void *hkRefCountedProperties::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void *hknpShapeMassProperties::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline hkReferencedObject *hknpShape::getProperty(u16 key) const
{
    return properties ? properties->FUN_0001c550(key) : HK_NULL;
}

inline void hknpShape::setProperty(u16 key, hkReferencedObject *object)
{
    if (!properties) {
        properties = new hkRefCountedProperties();
    }
    properties->FUN_0001c2c0(key, object, 0);
}

inline void BufferOstream::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkOstream::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkOArchive::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdPlanarEntity::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkMemoryMeshShape::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void Pool00007880::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpDefaultExternMeshShapeGeometry::operator delete(void *object,
                                                                unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkUuidPseudoRandomGenerator::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkLocalFrameGroup::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkStringObject::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpRefWorldCinfo::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpPrepareNewPairsTask::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpCollidePairsTask::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
    }
}

inline void hknpSolverFactoryTask::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkMemoryResourceContainer::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hkMemoryResourceContainer::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hkxAttributeHolder::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxMaterial::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hknpSolveDataTask::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpSolveDataTask::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpVehicleSuspension::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpVehicleDefaultBrake::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpStaticCompoundShapeData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpVehicleDefaultSteering::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hkBlockStreamCommandWriter::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hkBlockStreamCommandWriter::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void Crc32StreamWriter::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkArrayStreamWriter::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpPhysicsSceneData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpPhysicsSystemData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpWorldSnapshot::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpVehicleInstance::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdPlanarGeometryPlanesCollection::operator delete(void *object,
                                                                unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdPlanarGeometryPlanesCollection::Cache::operator delete(void *object,
                                                                       unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void *hkArrayStreamWriter::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline hkArrayStreamWriter::hkArrayStreamWriter(hkArray<char> *array_, ArrayOwnership ownership_)
    : array(array_), allocator(&hkContainerHeapAllocator::get()), offset(array_->getSize()),
      ownership(ownership_)
{
    array->reserve(*allocator, array->getSize() + 1);
    array->data[array->getSize()] = 0;
}

inline void hknpCharacterRigidBodyCinfo::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpGroupCollisionFilter::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkpVehicleFrictionDescription::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkpConstraintData::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hkpConstraintMotor::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hkpConstraintMotor::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxCamera::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpVehicleDefaultEngine::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpTyremarksInfo::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline hknpTyremarksInfo::~hknpTyremarksInfo()
{
    for (int i = 0; i < tyremarksWheel.getSize(); i++) {
        tyremarksWheel[i]->releaseReference();
    }
}

inline void hknpCharacterProxyCinfo::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *Object000ea540::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void Object000ea540::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, int(numBytes));
    }
}

/* Three allocators that hold nothing of their own and hand every request to
 * one of the calling thread's router allocators (vtables 0x168d430,
 * 0x168d4b0 and 0x168d530, address points 0x10 further; slots 0 and 1 the
 * shared 0x4ac0 and 0xac10, 2 to 6 and 9 and 10 each class's own, 7 and 8
 * the defaults 0x8e00 and 0x8e50). Slot 2 is the allocation. derived
 * names. */
class RouterAllocator50 : public AllocatorBase /* derived name */
{
  public:
    /* Empty; the deleting destructor 0xac10, beside this class's slots, is
     * the body all three vtables cite (D15). */
    virtual ~RouterAllocator50();

    /* The class allocator's delete: back to the thread's heap at the
     * class's size, nothing for null (inline in 0xac10). */
    static void operator delete(void *object, unsigned long numBytes);

    virtual void *blockAlloc(int numBytes);                 /* 0xac60 */
    virtual void blockFree(void *pointer, int numBytes);    /* slot 3, 0xac90 */
    virtual void *FUN_00008d70(int &numBytes);              /* slot 4, 0xacd0 */
    virtual void FUN_00008d80(void *pointer, int numBytes); /* slot 5, 0xad00 */
    virtual void *FUN_00008d90(void *pointer, int oldNumBytes,
                               int &numBytesInOut);                        /* slot 6, 0xad40 */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;  /* slot 9, 0xad80 */
    virtual int getAllocatedSize(const void *pointer, int numBytes) const; /* slot 10, 0xadb0 */
};

class RouterAllocator60 : public AllocatorBase /* derived name */
{
  public:
    virtual void *blockAlloc(int numBytes);                 /* 0xadf0 */
    virtual void blockFree(void *pointer, int numBytes);    /* slot 3, 0xae20 */
    virtual void *FUN_00008d70(int &numBytes);              /* slot 4, 0xae60 */
    virtual void FUN_00008d80(void *pointer, int numBytes); /* slot 5, 0xae90 */
    virtual void *FUN_00008d90(void *pointer, int oldNumBytes,
                               int &numBytesInOut);                        /* slot 6, 0xaed0 */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;  /* slot 9, 0xaf10 */
    virtual int getAllocatedSize(const void *pointer, int numBytes) const; /* slot 10, 0xaf40 */
};

class RouterAllocator58 : public AllocatorBase /* derived name */
{
  public:
    virtual void *blockAlloc(int numBytes);                 /* 0xaf80 */
    virtual void blockFree(void *pointer, int numBytes);    /* slot 3, 0xafb0 */
    virtual void *FUN_00008d70(int &numBytes);              /* slot 4, 0xaff0 */
    virtual void FUN_00008d80(void *pointer, int numBytes); /* slot 5, 0xb020 */
    virtual void *FUN_00008d90(void *pointer, int oldNumBytes,
                               int &numBytesInOut);                        /* slot 6, 0xb060 */
    virtual void getMemoryStatistics(MemoryStatistics &statistics) const;  /* slot 9, 0xb0a0 */
    virtual int getAllocatedSize(const void *pointer, int numBytes) const; /* slot 10, 0xb0d0 */
};

/* The three, static objects built by one initializer (0xb120) and
 * destroyed at exit; the third is the allocator the containers use, an
 * object, not a pointer, reached by address from 1,621 sites. derived
 * names. */
extern RouterAllocator50 D_57b8470;
extern RouterAllocator60 D_57b8478;
extern RouterAllocator58 D_57b8480;

inline AllocatorBase &hkContainerHeapAllocator::get()
{
    return D_57b8480;
}

inline AllocatorBase &hkContainerTempAllocator::get()
{
    return D_57b8470;
}

/* An array over the temporary allocator with its first N elements in place
 * (derived name; Havok's hkInplaceArray over hkContainerTempAllocator): the
 * storage it grew to given back to that allocator when it goes. */
template <typename T, int N> struct TempInplaceArray : public hkArray<T> /* derived name */ {
    TempInplaceArray() : hkArray<T>(storage, 0, N) {}

    ~TempInplaceArray()
    {
        this->size = 0;
        if ((this->capacityAndFlags & hkArray<T>::DONT_DEALLOCATE_FLAG) == 0) {
            hkContainerTempAllocator::get().template freeElements<T>(this->data,
                                                                     this->getCapacity());
        }
        this->data = 0;
        this->capacityAndFlags = hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    T storage[N];
};

/* A block of the thread's stack allocator, rounded up to 128 bytes once the
 * allocator is at hand (0x1653b0 reads the router before it scales the
 * wheel count) (derived names; Havok's hkLocalBuffer and hkLocalArray): the
 * fast paths of Allocator0000ed40's slots 2 and 3 inline, a block that does
 * not fit in the slab or is not the top one through FUN_0000f090 and
 * FUN_0000f460. The top is read before the slab test: MachineSink moves the
 * load to the head of the second test's block, ahead of the size's
 * extension (0x1653b0: `mov r12, [rdi+0x18]; movsxd rax, esi`). */
inline void *stackBlockAlloc(int numBytesIn) /* derived name */
{
    Allocator0000ed40 &stack = D_16dc070->stack;
    const int numBytes = (numBytesIn + 127) & ~127;
    char *block = stack.cur;
    if (numBytes <= stack.slabSize) {
        char *blockEnd = block + numBytes;
        if (blockEnd <= stack.end) {
            stack.cur = blockEnd;
            return block;
        }
    }
    return stack.FUN_0000f090(numBytes);
}

/* Room for n elements from the thread's stack allocator, the size rounded
 * up to 128 bytes once the allocator is at hand (0x13e2b0 reads the thread's
 * router before it scales the count). The block's end is computed before
 * the slab test: MachineSink sinks the top's load into the second test's
 * block, and the size's extension stays in the entry, where the free's test
 * reuses it (0x1a1d60: `movsxd r13, r15d` before `cmp r13d, [slab]`).
 * derived name. */
template <typename T> inline T *stackAllocate(int n) /* derived name */
{
    Allocator0000ed40 &stack = D_16dc070->stack;
    const int numBytes = (n * int(sizeof(T)) + 127) & ~127;
    char *block = stack.cur;
    char *blockEnd = block + numBytes;
    if (numBytes <= stack.slabSize && blockEnd <= stack.end) {
        stack.cur = blockEnd;
        return reinterpret_cast<T *>(block);
    }
    return static_cast<T *>(stack.FUN_0000f090(numBytes));
}

inline void stackBlockFree(void *pointer, int numBytes) /* derived name */
{
    Allocator0000ed40 &stack = D_16dc070->stack;
    if (stack.slabSize >= numBytes && static_cast<char *>(pointer) + numBytes == stack.cur &&
        stack.slabStart != pointer) {
        stack.cur = static_cast<char *>(pointer);
    } else {
        stack.FUN_0000f460(pointer, numBytes);
    }
}

template <typename T> struct LocalBuffer /* derived name */ {
    LocalBuffer(int n) : data(stackAllocate<T>(n)), size(n) {}

    ~LocalBuffer()
    {
        stackBlockFree(data, roundedSize(size));
    }

    static int roundedSize(int n)
    {
        return (n * int(sizeof(T)) + 127) & ~127;
    }

    T *data;
    int size;
};

/* Havok's hkLocalArray: the storage, the capacity, then the local copy,
 * the order of every function that stores them (0x13b940 at 0x13baa7 to
 * 0x13bab4, 0x1430b0, 0x140ff0, 0x1a1e80, 0x72100, D41). The destructor
 * clears the size while the storage is still the local block, gives the
 * block back, then hkArray's destructor clears and frees an outgrown
 * storage. Its reset of the data and the capacity is dead where the array
 * dies: at a function's end, or at the lifetime's end the inliner marks
 * around a helper's array (0x1430b0's loop holds none, the helper inlined
 * into it); a 32-byte object of the function's own gets no marker (clang
 * 3.3 CGDecl.cpp:792-805). */
template <typename T> struct LocalArray : public hkArray<T> /* derived name */ {
    explicit LocalArray(int n) : initialCapacity(n)
    {
        this->data = n ? stackAllocate<T>(n) : 0;
        this->capacityAndFlags = n | hkArray<T>::DONT_DEALLOCATE_FLAG;
        localMemory = this->data;
    }

    ~LocalArray()
    {
        if (localMemory == this->data) {
            this->size = 0;
        }
        stackBlockFree(localMemory, LocalBuffer<T>::roundedSize(initialCapacity));
    }

    T *localMemory;      /* derived name */
    int initialCapacity; /* derived name */
};

/* A bit field over a local array of words (derived names; Havok's
 * hkLocalBitField, the storage a hkLocalArray of words): the words, then
 * the number of bits, every bit set to the fill value (the motion
 * properties library's unused entries, 0x372a0). */
struct LocalBitField /* derived name */
{
    inline LocalBitField(int numBits_, int fillValue)
        : words((numBits_ + 31) >> 5), numBits(numBits_)
    {
        const int numWords = (numBits_ + 31) >> 5;
        words.setSize(numWords);
        hkString::memSet4(words.data, fillValue, numWords);
    }

    void set(int index)
    {
        words.data[index >> 5] |= 1 << (index & 31);
    }

    bool get(int index) const
    {
        return (words.data[index >> 5] >> (index & 31)) & 1;
    }

    LocalArray<u32> words;
    int numBits;
};

/* A key and the index of what it was taken from, ordered by the key as an
 * unsigned word: 0x13d530 and 0x13db00 build them (the latter from a
 * 144-byte record's word at +0x6c, its top three bits cleared, skipping
 * -1) and sort them with the instantiation of func_0013b870.cpp (0x13d797, 0x13dbe3).
 * The same code as 0x13b6c0's sort, a second instantiation. derived
 * names. */
struct KeyIndex0013b870 /* derived name */
{
    u32 key;
    u32 index; /* read unsigned: 0x13dcc0 `mov edx, [rax]` */

    bool operator<(const KeyIndex0013b870 &other) const
    {
        return key < other.key;
    }
};

/* One of the broad phase's trees (derived names; the layer updates time
 * themselves "TtUpdateVolatileTree" and "TtUpdateNonVolatileTree"): its
 * nodes from a pool, its leaves buckets of up to 31 boxes, each box keyed
 * by the body it belongs to. */
struct BroadPhaseTree00142a40 /* derived name */
{
    typedef ElementPool00198a20::Element Node;

    /* A leaf's bucket, 0x200 bytes: the number of boxes, the updates since
     * its boxes were last sorted, the boxes from +0x10. */
    struct Bucket {
        int numEntries;
        int age;
        u8 unknown8[8];
        hkAabb16 entries[31];
    };

    /* A box on the rebuild's lists, 16 bytes: its body's key, then twice
     * its centre (the sum of the bounds) on each axis: a member of its own,
     * 12 bytes, which the layer update copies behind the key (0x13ee09 to
     * 0x13ee12, 0x13ee23 to 0x13ee2d). */
    struct Entry {
        struct Centre /* derived name */ {
            u32 sum[3]; /* derived name */
        };

        u32 key;
        Centre centre;
    };

    /* A tree of no nodes over the leaf size given (0x195ee0; the broad
     * phase's setup builds each in 0x58 bytes of the thread's heap,
     * 0x140c91): 128 buckets, each free, handed out from the lowest index.
     * derived name. */
    BroadPhaseTree00142a40(int maxLeafEntries);

    /* From the thread's heap (the broad phase layers' constructor,
     * 0x140c80). */
    static void *operator new(unsigned long numBytes)
    {
        return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
    }

    /* The tree reset and its arrays given back (0x195fe0, which runs the
     * body 0x195ff0; the layers' destructor calls it at 0x140ead before it
     * frees the 0x58 bytes). The body is reset() and the members'
     * destructors: defined `inline` with that body, 0x195ff0 compiles equal
     * where a use emits it (NOTES round 92A). */
    ~BroadPhaseTree00142a40();

    /* The thread's heap. */
    static void operator delete(void *object, unsigned long numBytes);

    /* Emptied (inline at the head of the build 0x196190 and of the base
     * destructor 0x195ff0): the nodes dropped when there is a root, no
     * root, leaf or box, 128 buckets, each free, handed out from the lowest
     * index. Inline by keyword: the build holds it whole, past the plain
     * threshold. derived name. */
    inline void reset()
    {
        if (root != Node::NO_CHILD) {
            nodes.elements.clear();
            nodes.freeIndices.clear();
        }
        root = Node::NO_CHILD;
        numLeaves = 0;
        numEntries = 0;
        freeBuckets.setSize(128);
        buckets.setSize(128);
        for (int i = 0; i < 128; i++) {
            freeBuckets[i] = 128 - 1 - i;
        }
    }

    /* A body's box added (0x13cf50; the layer's additions at 0x13d59e and
     * 0x141116): its entry keyed by the body's index, its centre doubled;
     * an empty tree first given a root leaf over a new bucket, else the leaf
     * the entry goes to found from the root (0x1981e0); the entry put in
     * that leaf (0x13bc20) and the tree refitted (0x197610). derived
     * name. */
    void FUN_0013cf50(u32 bodyIndex, struct hknpBody *bodies);

    /* Several bodies' boxes added (0x13d530; the layers' additions at
     * 0x1411d9), the layer they go to first: written in each body's broad
     * phase id (0x13d58c, 0x13d71a). derived name. */
    void FUN_0013d530(u8 layer, const u32 *bodyIndices, int numBodies, struct hknpBody *bodies);

    /* The tree rebuilt over bodies' boxes (0x13b940): the boxes gathered
     * in the thread's stack, the tree built over them and the bodies' ids
     * (0x196190), then each body's broad phase id set to the node of the
     * leaf it went to. derived name. */
    void FUN_0013b940(hknpBody *bodies, const u32 *bodyIndices, int numBodies);

    /* The tree built over boxes keyed by the bodies' ids (0x196190, the
     * supervisor's this round). derived name. */
    void FUN_00196190(const hkAabb16 *aabbs, const u32 *bodyIndices, int numAabbs);

    /* The subtree under a node built over the boxes the indices name
     * (0x196720; the build 0x196190 calls it for the root with the box
     * around every box's centre; the number of leaves made back, which
     * the build ignores). derived name. */
    int FUN_00196720(int nodeIndex, const hkAabb16 &centres, const hkAabb16 *aabbs,
                     const u32 *bodyIndices, int *indices, int numIndices);

    /* Bodies' boxes removed from the tree, each from the leaf its broad
     * phase id names (0x13db00; the layers' removal at 0x14146e). derived
     * name. */
    void FUN_0013db00(const u32 *bodyIndices, int numBodies, const struct hknpBody *bodies);

    /* A bucket taken, the last free one when there is one, else a new one
     * at the end, its count and its age cleared; its index back. derived
     * name. */
    int allocateBucket()
    {
        if (freeBuckets.getSize()) {
            const int index = freeBuckets[freeBuckets.getSize() - 1];
            freeBuckets.popBack();
            Bucket &bucket = buckets[index];
            bucket.numEntries = 0;
            bucket.age = 0;
            return index;
        }
        const int index = buckets.getSize();
        buckets.expandOne();
        Bucket &bucket = buckets[index];
        bucket.numEntries = 0;
        bucket.age = 0;
        return index;
    }

    /* The root node, none when the tree is empty. derived name. */
    const Node *getRoot() const
    {
        return root != Node::NO_CHILD ? &nodes.elements[root] : HK_NULL;
    }

    ElementPool00198a20 nodes;
    int root; /* NO_CHILD when the tree is empty */
    int numLeaves;
    int numEntries; /* the boxes in all the buckets */
    hkArray<Bucket> buckets;
    hkArray<int> freeBuckets;
    /* A subtree with no more boxes than this becomes one leaf (0x13f52e). */
    int maxLeafEntries;
};

/* The leaf a new entry goes to, the one whose centre is nearest the
 * entry's within a squared distance (0x1981e0; the additions pass the root
 * and no limit, -1): its index back, NO_CHILD for no node. derived name. */
int FUN_001981e0(BroadPhaseTree00142a40::Node *node, BroadPhaseTree00142a40 *tree,
                 const u32 (&centre2)[3], u32 maxDistance);

/* The leaves under a node of a tree, their node indices appended in the
 * order a walk on a stack of 128 in place finds them (0x198830; the tree
 * updates at 0x13bac3 and 0x14319c start from the root). derived name. */
void FUN_00198830(int nodeIndex, const BroadPhaseTree00142a40 *tree, hkArray<int> &leavesOut);

/* Bodies put in a leaf's bucket by their indices (0x13bc20, four bytes apart at 0x13bcf0),
 * their broad phase ids pointed at the node (0x13bd42). derived name. */
void FUN_0013bc20(const u32 *bodyIndices, int numBodies, hknpBody *bodies,
                  BroadPhaseTree00142a40 *tree, int nodeIndex);

/* A record 0x14a990 fills and sorts (derived names), 0x50 bytes: three
 * vectors; a key at +0x30, a float's bits made to sort as unsigned (the
 * sign bit set, every bit flipped when it was set), zero when the byte at
 * +0x34 is 3; its manifold at +0x38; the record's index with its top bit set
 * at +0x40. Ordered by the key as unsigned (0x14a3b5's `jb`); a copy is
 * the vectors one by one, then the rest as one block (0x14a3f9). */
struct SortRecord0014a340 /* derived name */
{
    /* What the records sort and filter by, read in place (0x14ab5b,
     * 0x14aba7). derived name. */
    struct Key {
        u32 value;
        u8 type;
        u8 flag;
    };

    bool operator<(const SortRecord0014a340 &other) const
    {
        return key.value < other.key.value;
    }

    hkVector4 vectors[3];
    Key key;
    hknpManifold *manifold; /* 0x14a9e0, 0x14ab56; derived name */
    u16 index;
};

/* The walk of a tree into a flat list (0x13b790, recursive): an item per
 * node, a leaf's node pointers in order of the walk. derived names. */
struct TreeWalk0013b790 /* derived name */
{
    /* A node's place in the walk: its first leaf, the leaves under each
     * child, the items of the children. */
    struct Item {
        int firstLeaf;
        int numLeft;
        int numRight;
        int leftItem;
        int rightItem;
    };

    /* The walk of a tree from its root over its leaves (0x13e0f2 in the
     * tree update): the lists sized, then the recursion from the first
     * item, its count a local of the walk's. */
    inline TreeWalk0013b790(BroadPhaseTree00142a40 *walkedTree, int numLeaves,
                            BroadPhaseTree00142a40::Node *root)
    {
        items.setSize(hkContainerTempAllocator::get(), 2 * numLeaves - 1);
        leaves.setSize(hkContainerTempAllocator::get(), numLeaves);
        tree = walkedTree;
        int numItems = 0;
        FUN_0013b790(root, numItems, 0);
    }

    /* The node and its subtree from the next item on, its leaves from
     * firstLeaf on; the leaf after its last back. derived name. */
    int FUN_0013b790(BroadPhaseTree00142a40::Node *node, int &numItems, int firstLeaf);

    TempInplaceArray<Item, 32> items;
    TempInplaceArray<BroadPhaseTree00142a40::Node *, 128> leaves;
    BroadPhaseTree00142a40 *tree;
};

/* An entry the pair processing 0x717d0 sorts in an array of its own
 * (derived names), 24 bytes: an int, two bodies' ids, a 64-bit value. The
 * sort 0x72980 orders by the two ids read as one 64-bit key, the low word
 * the first id (hkAlgorithm::quickSortRecursive, tlg_hk_algorithm.h); the
 * pivot is assigned member by member, the ids by their own assignment. */
struct BodyPairEntry000717d0 /* derived name */
{
    BodyPairEntry000717d0() {}

    BodyPairEntry000717d0(const BodyPairEntry000717d0 &other)
        : value0(other.value0), bodyA(other.bodyA), bodyB(other.bodyB), cache(other.cache)
    {
    }

    /* The two ids as one 64-bit key. derived name. */
    u64 getKey() const
    {
        return *reinterpret_cast<const u64 *>(&bodyA);
    }

    bool operator<(const BodyPairEntry000717d0 &other) const
    {
        return getKey() < other.getKey();
    }

    int value0; /* compared signed (0x72b43) */
    hknpBodyId bodyA;
    hknpBodyId bodyB;
    /* The collision cache the pair came from (0x72833). derived name. */
    const struct hknpCollisionCache *cache;
};

/* A cache of a pair either dropped (its bodies' pair recorded and its type's
 * detector told, reason 5) or moved into the writer, its solver record let
 * go and its child caches moved with it (0x636c0; 0x72400 calls it).
 * derived names. */
void FUN_000636c0(hknpWorldContextPool::Context *context, const ModifierSharedData *shared,
                  bool drop, const hknpCollisionCache *cache, hkBlockStream *childCacheStream,
                  hkBlockStreamWriter *writer, hkBlockStreamWriter *childCacheWriter,
                  hkArray<hknpBodyIdPair> *droppedPairs);

/* An island of the world's object at +0x4f8 (derived names after Havok's
 * hknpDeactivatedIsland; the object's islands at +0x58, their count at
 * +0x60, 0x6d33c): the ranges of its caches and of their child caches in
 * the inactive streams, the pairs its dropped caches leave, its id, and
 * whether its caches start blocks of their own. */
struct hknpDeactivatedIsland /* derived name */
{
    /* The island's two ranges started where the writers are, each writer
     * first moved to a new block when the island keeps its blocks apart
     * (0x72400; the flag read once). derived name. */
    void startRanges(hkBlockStreamWriter *cacheWriter, hkBlockStreamWriter *childCacheWriter)
    {
        const bool ownBlocks = usesOwnBlocks;
        if (ownBlocks) {
            cacheWriter->startNewBlockIfUsed();
        }
        cacheRange.setStartPoint(cacheWriter);
        if (ownBlocks) {
            childCacheWriter->startNewBlockIfUsed();
        }
        childCacheRange.setStartPoint(childCacheWriter);
    }

    /* The two ranges ended the same way (0x72400). derived name. */
    void endRanges(hkBlockStreamWriter *cacheWriter, hkBlockStreamWriter *childCacheWriter)
    {
        const bool ownBlocks = usesOwnBlocks;
        if (ownBlocks) {
            cacheWriter->startNewBlockIfUsed();
        }
        cacheRange.FUN_00092220(cacheWriter);
        if (ownBlocks) {
            childCacheWriter->startNewBlockIfUsed();
        }
        childCacheRange.FUN_00092220(childCacheWriter);
    }

    hkBlockStreamRange cacheRange;      /* derived name */
    hkBlockStreamRange childCacheRange; /* derived name */
    u8 unknown20[0x20];
    hkArray<hknpBodyIdPair> droppedPairs; /* derived name */
    u32 islandId;                         /* derived name */
    u8 unknown54[0xc];
    bool usesOwnBlocks; /* derived name */
};

/* The order 0x72400 sorts the islands in (0x72c10, its quick sort's
 * instantiation, called at 0x72450): an empty slot before any island,
 * islands by their ids, compared unsigned (0x72c83). derived name. */
struct KeyLess00072c10 /* derived name */
{
    bool operator()(hknpDeactivatedIsland *const &a, hknpDeactivatedIsland *const &b) const
    {
        if (!a) {
            return b != HK_NULL;
        }
        return b && a->islandId < b->islandId;
    }
};

/* The pairs' caches moved into the islands' ranges (0x72400, 0x33c bytes;
 * 0x72100 and 0x72740 call it): the islands sorted by id and the entries
 * by island, both inactive streams appended to, and for each island its
 * entries' caches dropped or moved (0x636c0) between the start and the end
 * of its two ranges. derived names. */
void FUN_00072400(hknpWorldContextPool::Context *context, const ModifierSharedData *shared,
                  hkArray<BodyPairEntry000717d0> *entries, hknpDeactivatedIsland **islands,
                  int numIslands, hkBlockStream *childCacheStream, hkBlockStream *cacheStreamOut,
                  hkBlockStream *childCacheStreamOut);

/* The same over the ranges of several arrays of a stream's ranges
 * (0x72100), the entries counted from the ranges first. derived name. */
void FUN_00072100(hknpWorldContextPool::Context *context, const ModifierSharedData *shared,
                  const hkArray<hkBlockStreamRange> *const *rangeArrays, int numRangeArrays,
                  hknpDeactivatedIsland **islands, int numIslands, hkBlockStream *childCacheStream,
                  hkBlockStream *cacheStreamOut, hkBlockStream *childCacheStreamOut);

/* An entry for every collision cache of a stream (0x72740; the step at
 * 0x6d378): the two bodies' ids and the cache, under the island of the
 * first body unless it is static or active, else the second's; the entries
 * in a local array handed to 0x72400. derived name. */
void FUN_00072740(hknpWorldContextPool::Context *context, const ModifierSharedData *shared,
                  const hkBlockStream *caches, hkBlockStream *childCacheStream,
                  hknpDeactivatedIsland **islands, int numIslands, hkBlockStream *cacheStreamOut,
                  hkBlockStream *childCacheStreamOut);

/* The other order the pair processing sorts its entries by (0x72ab0, its
 * quickSortRecursive; 0x717d0 at 0x71aa5 and 0x72400 at 0x7246b): the
 * first int, then the two ids' key. derived name. */
struct Value0ThenKeyLess000717d0 /* derived name */
{
    bool operator()(const BodyPairEntry000717d0 &a, const BodyPairEntry000717d0 &b) const
    {
        if (a.value0 == b.value0) {
            return a.getKey() < b.getKey();
        }
        return a.value0 < b.value0;
    }
};

/* A leaf's age and its place in the walk, sorted by age (0x13b6c0,
 * hkAlgorithm::quickSortRecursive over [first, last] with the default
 * order, tlg_hk_algorithm.h: the ages compare as unsigned words). derived
 * names. */
struct LeafAge0013b6c0 /* derived name */
{
    u32 age;
    int leaf;

    bool operator<(const LeafAge0013b6c0 &other) const
    {
        return age < other.age;
    }
};

/* The nodes of a subtree into the two lists, the inner ones and the leaves,
 * each list optional (0x1985d0). derived name. */
void FUN_001985d0(int nodeIndex, const BroadPhaseTree00142a40 *tree, hkArray<int> *innerNodesOut,
                  hkArray<int> *leavesOut); /* derived name */

/* A node rebuilt over the bodies of the keys given: 0x13c340 splits them
 * under the box of their centres, 0x13de80 puts them in one leaf. derived
 * names. */
void FUN_0013c340(BroadPhaseTree00142a40 *tree, int nodeIndex, const hkAabb16 *centres,
                  const hknpBody *bodies, int *keys, int numKeys); /* derived name */
void FUN_0013de80(BroadPhaseTree00142a40 *tree, int nodeIndex, const hknpBody *bodies,
                  const int *keys, int numKeys); /* derived name */
/* The leaf's own types (0x13de80): the bodies written (each body's
 * broad phase id takes the leaf's node), the keys unsigned (a key's
 * 32-bit load is its widening). The tree update's draft (0x13e090, parked)
 * still passes the spelling above. derived names. */
void FUN_0013de80(BroadPhaseTree00142a40 *tree, int nodeIndex, hknpBody *bodies, const u32 *keys,
                  int numKeys); /* derived name */

/* What the broad phase's pair search gets as its first argument (derived
 * name): the world at +8. */
struct SimulationContext00142fa0 /* derived name */
{
    u8 unknown0[8];
    hknpWorld *world;
};

/* The new pairs between two layers' trees found and written (0x197c60,
 * 0x3cc bytes; the broad phase's slot 10 calls it). derived name. */
void FUN_00197c60(const SimulationContext00142fa0 *context, hknpCollisionFilter *filter,
                  BroadPhaseTree00142a40 *treeA, BroadPhaseTree00142a40 *treeB, void *argument5,
                  void *argument6);

/* The broad phase's trees by layer (derived names; vtable 0x16a3f50, no
 * type info, constructor 0x140a60, 0xa0 bytes): the world's broad phase
 * configuration held at +8, a tree per layer from +0x10, two flags per
 * layer after them, the number of layers at +0x60; the bodies marked for
 * the update in a bit field at +0x78, the lowest and highest marked ids at
 * +0x90 and +0x94 (slot 4 of the vtable at address point 0x16a3f60,
 * 0x143390, marks them; slot 5 is the update 0x142bb0). */
/* What the broad phase's ray cast hands its trees' walk (derived names):
 * the query's ray in world space, a fraction the walk sets (0x144170), the
 * collector's early-out hint, the query context (its codec asked at 0x144831),
 * a copy of the query, the ray in the broad phase's space, the world's bodies
 * (0x144646 indexes them by an entry's key) and the collector. */
struct RayCastContext00144a60 /* derived name */
{
    RayCastContext00144a60(const hknpCollisionQueryContext *queryContext_,
                           const hknpRayCastQuery &query_, const hkcdRay *ray_,
                           const hknpBody *bodies_, hknpCollisionQueryCollector *collector_)
        : queryContext(queryContext_), query(query_), ray(ray_), bodies(bodies_),
          collector(collector_)
    {
        setUp(query_, collector_);
    }

  protected:
    /* For a context that sets its query context in its own constructor
     * (0x143e90's, over a triangle it holds): no query context yet, the
     * rest set by setUp once it has one. derived name. */
    RayCastContext00144a60(const hknpRayCastQuery &query_, const hkcdRay *ray_,
                           const hknpBody *bodies_, hknpCollisionQueryCollector *collector_)
        : queryContext(HK_NULL), query(query_), ray(ray_), bodies(bodies_), collector(collector_)
    {
    }

    /* The collector's early-out hint and the query's ray. derived name. */
    void setUp(const hknpRayCastQuery &query_, const hknpCollisionQueryCollector *collector_)
    {
        earlyOutHint = collector_->hints & 1;
        origin = query_.ray.origin;
        direction = query_.ray.direction;
    }

  public:
    Vec4 origin;
    Vec4 direction;
    Vec4 fraction;
    int earlyOutHint;
    const hknpCollisionQueryContext *queryContext;
    hknpRayCastQuery query;
    const hkcdRay *ray;
    const hknpBody *bodies;
    hknpCollisionQueryCollector *collector;
};

/* A tree's ray cast (0x144170, 0x8ed bytes). derived name. */
void FUN_00144170(const BroadPhaseTree00142a40 *tree, int root, const hknpRayCastQuery *query,
                  const hkcdRay *ray, RayCastContext00144a60 *context,
                  hknpCollisionQueryCollector *collector);

class BroadPhaseLayers00142a40 : public hknpWorldObject1e0 /* derived name */
{
  public:
    /* The world's broad phase (0x140a60; the world at 0x499a0 and
     * 0x499f3): the marked bodies' bits for the body capacity, the
     * config held, a tree of 0x1d leaf entries for each of its layers
     * with the layer's volatile flag, and every pair of layers either of
     * which collides with the other. derived name. */
    BroadPhaseLayers00142a40(int bodyCapacity, hknpBroadPhaseConfig *config_);

    /* Out of line (0x140e70, slot 0; the deleting destructor 0x140e20
     * before it): each layer's tree deleted, then the tasks, then the
     * members. */
    virtual ~BroadPhaseLayers00142a40();

    /* The thread's heap, nothing for null (the deleting destructor's test
     * after the destructor, 0x140e2e). */
    static void operator delete(void *object, unsigned long numBytes);

    /* Slot 4 (0x143390): each of the ids, striding bytes apart, marked,
     * the field grown to a multiple of 32 bits that holds it, and the
     * lowest and highest marked ids kept. derived name. */
    void FUN_00143390(const u32 *ids, int numIds, int striding);

    /* Bodies added to the layers' trees (0x140ff0): each body's layer
     * from the configuration, one body straight into its tree, several
     * gathered layer by layer in a stack buffer and added to each layer's
     * tree; each such layer flagged for the update. derived name. */
    void FUN_00140ff0(const hknpBodyId *bodyIds, int numBodies, hknpBody *bodies);

    /* Bodies taken out of the layers' trees (0x1412e0): one body straight
     * from its leaf, several gathered layer by layer in a stack buffer and
     * removed from each layer's tree; each removed body's mark cleared and
     * its layer flagged for the update. derived name. */
    void FUN_001412e0(const hknpBodyId *bodyIds, int numBodies, const hknpBody *bodies);

    /* Each layer's tree without its flag at +0x50 rebuilt over the bodies
     * its leaves hold (0x1430b0): the leaves gathered, every box's body id
     * collected from their buckets, the tree rebuilt over them (0x13b940).
     * derived name. */
    void FUN_001430b0(hknpBody *bodies);

    /* Slot 7 (0x142e00): the tasks made on first use, then set up from the
     * arguments as they came. derived name. */
    void FUN_00142e00(hknpWorld *world, hknpWorldContextPool *pool, hkBlockStream *pairsOut,
                      RefArrays1698f80 *arrays); /* derived names */

    /* Slot 9 (0x142ea0): under the timer "FindAllPairs", each pair of
     * layers' trees walked against each other through the world's
     * collision filter, the pairs written to the output. derived name. */
    void FUN_00142ea0(const struct BroadPhaseContext00142ea0 *context, void *pairsOut);
    /* Slot 8 (0x143440): the box around every layer's tree, from each
     * root's box. derived name. */
    void FUN_00143440(hkAabb16 &aabbOut) const;

    /* Slot 10 (0x142fa0), timed as "TtFindNewPairs": each pair of layers
     * the list names whose trees both hold boxes searched for new pairs
     * (0x197c60) under the world's collision filter, the last two
     * arguments handed on the other way round; the third is not read.
     * derived name. */
    void FUN_00142fa0(const SimulationContext00142fa0 *context, void *argument2, void *argument3,
                      void *argument4);

    /* Slot 11 (0x143550): the ids of the bodies whose boxes meet the query's,
     * from the tree of every layer its filter lets through. derived name. */
    void FUN_00143550(const BroadPhaseAabbQuery &query, hkArray<int> &bodyIdsOut) const;

    /* Slot 12 (0x143940): slot 11's ids, and a box around the query's in which
     * they stay the same: the outer box, cut back from every body in it that
     * the query's box misses. No direct caller was found; the arguments' types
     * are the ones its own reads and stores show. derived names. */
    void FUN_00143940(const BroadPhaseAabbQuery &query, const hkAabb16 &outerAabb,
                      hkAabb &validAabbOut, hkArray<int> &bodyIdsOut) const;

    /* Slot 13 (0x143e90): the same ray cast run in a query context of
     * its own over a triangle on the stack, the world's codec at +0x6b8
     * given to it. derived name. */
    void FUN_00143e90(const hknpRayCastQuery &query, const hknpBody *bodies, const hknpWorld *world,
                      const hkIntSpaceUtil &intSpace, hknpCollisionQueryCollector *collector) const;

    /* Slot 14 (0x144a60): a ray cast against each layer's tree the query's
     * filter lets through (0x144170), the ray brought into the broad
     * phase's 16-bit space; the fourth argument is not read. derived
     * name. */
    void FUN_00144a60(const hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query,
                      const hknpBody *bodies, const void *argument4, const hkIntSpaceUtil &intSpace,
                      hknpCollisionQueryCollector *collector) const;

    /* A point's nearest bodies (0x145ad0, timed as "TtQueryPoint"): each
     * layer's tree the query's filter lets through walked with a query
     * context of its own over two triangles on the stack, the world's
     * dispatcher and codec given to it. derived name. */
    void FUN_00145ad0(const PointQuery0014a090 &query, const hknpBody *bodies,
                      const hknpWorld *world, const hkIntSpaceUtil &intSpace,
                      hknpCollisionQueryCollector *collector) const;

    /* A shape's nearest bodies (0x1462a0, timed as "TtGetClosestPoints"): as the point's above, the
     * nodes' and the bodies' boxes grown by half the shape's own. derived name. */
    void FUN_001462a0(const hknpClosestPointsQuery &query, const hkTransform &transform,
                      const hknpBody *bodies, const hknpWorld *world,
                      const hkIntSpaceUtil &intSpace, hknpCollisionQueryCollector *collector) const;

    /* A shape's cast (0x144c30): each layer's tree the filter lets through walked along the cast's ray in the
     * broad phase's space, the nearer child first. The second argument's type is INFERRED: three columns are
     * read from it (0x144c77 to 0x144c9e) and the query's start stands in the fourth's place (0x144cab); its
     * callers were not read. derived name. */
    void FUN_00144c30(const hknpShapeCastQuery &query, const hkTransform &transform,
                      const hknpBody *bodies, const hknpWorld *world,
                      const hkIntSpaceUtil &intSpace, hknpCollisionQueryCollector *collector,
                      hknpCollisionQueryCollector *startPointCollector) const;

    hkRefPtr<hknpBroadPhaseConfig> config; /* derived name: the world's (0x4999d) */
    BroadPhaseTree00142a40 *trees[8];
    bool flag50[8];
    bool updatePending[8]; /* cleared by both trees' updates */
    int numLayers;
    u8 unknown64[4];
    /* The layers whose trees are searched against each other, two indices
     * a pair (0x142fa0). derived name. */
    hkArray<int> layerPairs;
    hkBitField markedBodies;
    /* While the first does not exceed the second, the broad phase's update
     * runs FUN_00141500 first (0x142bff). derived names. */
    u32 lowestMarkedId;
    u32 highestMarkedId;
    BroadPhaseTasks0018d640 *tasks; /* derived name */
};

inline void BroadPhaseTree00142a40::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
}

inline void BroadPhaseLayers00142a40::operator delete(void *object, unsigned long numBytes)
{
    if (object) {
        D_16dc070->temp58->blockFree(object, static_cast<int>(numBytes));
    }
}

/* What the broad phase's pair search runs in (derived names): the world at
 * +8 (slot 9 reads its modifier manager's collision filter, 0x142ef8). */
struct BroadPhaseContext00142ea0 /* derived name */
{
    u8 unknown0[8];
    hknpWorld *world; /* derived name */
};

/* Two trees' boxes walked against each other, each overlapping pair the
 * filter lets through written out (0x197c60, 0x3cc bytes). derived names. */
void FUN_00197c60(const BroadPhaseContext00142ea0 *context, hknpCollisionFilter *filter,
                  const BroadPhaseTree00142a40 *treeA, const BroadPhaseTree00142a40 *treeB,
                  void *pairsOut, int argument6); /* derived name */

/* Two leaves whose boxes overlap, one of each tree (derived names; 16
 * bytes on 0x197c60's list, the leaves' node pointers). */
struct LeafPair00197710 /* derived name */
{
    /* Both nodes set (the walk 0x197710 writes its pairs so, each
     * through one address). derived name. */
    void set(const BroadPhaseTree00142a40::Node *nodeA, const BroadPhaseTree00142a40::Node *nodeB)
    {
        leafA = nodeA;
        leafB = nodeB;
    }

    const BroadPhaseTree00142a40::Node *leafA;
    const BroadPhaseTree00142a40::Node *leafB;
};

/* Every pair of a leaf of one tree and a leaf of the other whose boxes
 * overlap appended to the list (0x197710; 0x197cd2). derived name. */
void FUN_00197710(const BroadPhaseTree00142a40 *treeA, const BroadPhaseTree00142a40 *treeB,
                  hkArray<LeafPair00197710> &pairsOut); /* derived name */

/* The overlapping pairs of two leaves' buckets (0x198030; 0x197d79): the
 * sweep of one bucket's own boxes when the two leaves are one, else each
 * bucket's boxes inside the leaves' common box gathered and the two lists
 * swept. derived name. */
int FUN_00198030(const BroadPhaseTree00142a40::Bucket *bucketA,
                 const BroadPhaseTree00142a40::Bucket *bucketB,
                 const BroadPhaseTree00142a40::Node *leafA,
                 const BroadPhaseTree00142a40::Node *leafB, hkKeyPair *pairsOut,
                 int maxNumPairs); /* derived name */

/* The same, as the collide task calls it (0x18d397): over a thread's
 * context, the pairs into a writer, the body manager's previous boxes last.
 * derived names. */
void FUN_00197c60(const hknpWorldContextPool::Context *context, hknpCollisionFilter *filter,
                  const BroadPhaseTree00142a40 *treeA, const BroadPhaseTree00142a40 *treeB,
                  hkBlockStreamWriter *pairsOut, const hkAabb16 *previousAabbs); /* derived name */

/* The work the broad phase's update runs first (0x141500): the marked
 * bodies moved to the trees of their layers, then the marks cleared. The
 * bodies' broad phase ids are written (0x13d530, called at 0x141b10).
 * derived name. */
void FUN_00141500(BroadPhaseLayers00142a40 *layers, hknpBody *bodies);

/* Boxes removed from one leaf of a tree (0x13d110, defined with the
 * layers' removal 0x1412e0, whose single body it takes, and called by the
 * tree's removal 0x13db00): each key's entry taken out of the leaf's
 * bucket, the entries after it moved down, the freed slot reset, and the
 * leaf's box rebuilt from the rest when the removed box reached its edge; a
 * bucket left with nothing makes the leaf's box empty. The bodies are not
 * read. derived name. */
void FUN_0013d110(const u32 *keys, int numKeys, const hknpBody *bodies,
                  BroadPhaseTree00142a40 *tree, int nodeIndex);

/* A tree's update (0x13e090): its boxes refreshed from the bodies unless
 * kept, the oldest buckets' ages reset beyond the number given, then the
 * tree rebuilt top-down over its leaves, a leaf whose boxes stray far from
 * its parent's split dissolved into its parent's lists. The first and the
 * fourth arguments are not read. derived names. */
void FUN_0013e090(BroadPhaseLayers00142a40 *layers, BroadPhaseTree00142a40 *tree,
                  const hknpBody *bodies, int layer, bool keepAabbs, int maxAgedLeaves);

/* A layer's volatile tree updated (0x142a40, from the layer task's slot 2
 * at 0x18d1c2) under its timer. derived name. */
void FUN_00142a40(BroadPhaseLayers00142a40 *layers, const hknpBody *bodies, int layer);
void FUN_00142af0(BroadPhaseLayers00142a40 *layers, const hknpBody *bodies, int layer,
                  bool refreshAabbs); /* derived name */
/* The broad phase's update (0x142bb0): every layer's tree that holds
 * boxes updated, the volatile one when flagged, else the non-volatile one
 * when pending or in mode 1, which refreshes its boxes. derived name. */
void FUN_00142bb0(BroadPhaseLayers00142a40 *layers, hknpBody *bodies, int mode);

void FUN_0000bb40(hkMemoryRouter *router); /* derived name */

/* A record of the memory in use (derived names; Havok's memory snapshot,
 * no string names it): the allocator its arrays grow from at +0, the
 * allocations (24 bytes each) at +8, the providers (48 bytes: a name of up
 * to 31 characters, then their parents' indices) at +0x18. 0x11170 adds a
 * provider under a parent, 0x11280 an allocation of a provider. */
struct MemorySnapshot00011280 /* derived name */
{
    /* What an allocation's bytes are (derived names): bookkeeping, in use,
     * free (the large block allocator's slot 19 records its chunks so). */
    enum Status { STATUS_OVERHEAD = 0, STATUS_USED = 1, STATUS_UNUSED = 2 };

    struct Allocation {
        const void *start;
        int size;
        int sourceId;
        int traceId; /* -1: none */
        u8 status;
    };

    /* An allocation of a provider recorded with no trace; its index
     * returned (0x11280; the memory system's report at 0xd125 records its
     * blocks with it). derived name. */
    int FUN_00011280(int sourceId, u8 status, const void *address, int size);

    /* A provider (derived names): its name, cut to 31 characters, and its
     * parents' indices. */
    struct Provider {
        char name[32];
        hkArray<int> parentIndices;
    };

    /* A provider added under a parent (-1: none), its name copied; its
     * index returned (0x11170; the memory system's report at 0xd0e4 and
     * the allocators' 0x365a and 0x13084). derived name. */
    int FUN_00011170(const char *name, int parentId);

    /* The providers the router's allocators are (0x11320; the memory
     * system's snapshot, 0xd215, gives its heap's for the first three).
     * derived name. */
    void FUN_00011320(int stackId, int tempId, int heapId, int debugId, int solverId);

    AllocatorBase *allocator;
    hkArray<Allocation> allocations;
    hkArray<Provider> providers;
    /* derived names: the routers' allocators' providers. */
    int stackId;
    int tempId;
    int heapId;
    int debugId;
    int solverId;
};

/* What the penetration query FUN_000a6e30 asks a support point of (derived
 * names): slot 2 of the object at +0x50 gives, for a direction, the two
 * shapes' supporting vertices (the second's w an index). */
class SupportShape000a8ef0 /* derived name */
{
  public:
    virtual void unknownVirtual0();
    virtual void unknownVirtual1();
    virtual void unknownVirtual2(const void *shapeA, const Vec4 &direction, const void *shapeB,
                                 const void *query, Vec4 *vertexBOut, Vec4 *vertexAInfoOut,
                                 Vec4 *vertexAOut) const; /* derived names */

    /* The support point of the difference for a direction: slot 2's two
     * vertices, then their difference and the first's position with its
     * index (inline in 0xa8ef0, its locals bracketed as an inlined
     * helper's, cookbook 120). derived name. */
    inline void getSupportPoint(const void *shapeA, const Vec4 &direction, const void *shapeB,
                                const void *query, struct SupportPoint000a8ef0 &pointOut) const;
};

/* A support point of the Minkowski difference (derived names): the
 * difference at +0, the second shape's vertex at +0x10 and the first's at
 * +0x20 with the index of the vertex in its w. */
struct SupportPoint000a8ef0 /* derived name */
{
    /* Copied member by member (0xa8e92: the difference stored from the
     * register the choice's distance read it into). */
    SupportPoint000a8ef0 &operator=(const SupportPoint000a8ef0 &other)
    {
        difference = other.difference;
        vertexB = other.vertexB;
        vertexA = other.vertexA;
        unknown30 = other.unknown30;
        return *this;
    }

    Vec4 difference; /* derived name */
    Vec4 vertexB;    /* derived name */
    Vec4 vertexA;    /* derived name */
    /* Eight bytes the pair's choice copies with the rest (0xa8eb3) and the
     * support never writes. */
    u64 unknown30;
};

inline void SupportShape000a8ef0::getSupportPoint(const void *shapeA, const Vec4 &direction,
                                                  const void *shapeB, const void *query,
                                                  SupportPoint000a8ef0 &pointOut) const
{
    Vec4 vertexAInfo;
    Vec4 vertexA;
    unknownVirtual2(shapeA, direction, shapeB, query, &pointOut.vertexB, &vertexAInfo, &vertexA);
    pointOut.difference = _mm_sub_ps(pointOut.vertexB, vertexA);
    pointOut.vertexA = _mm_blend_ps(vertexA, vertexAInfo, 8);
}

/* A face of the penetration query's polytope (derived names): its plane's
 * normal at +0, three edges of 0x20 bytes from +0x10, each starting at a
 * support point, and the plane's distance from the origin at +0x70. */
struct Face000a9cf0 /* derived name */
{
    struct Edge {
        const SupportPoint000a8ef0 *vertex; /* derived name */
        u8 unknown8[0x18];
    };

    /* The plane through the three vertices (0xa9cf0; the query at
     * 0xa7d3d): the normal of the edges' cross product, normalized, and
     * the distance along it of the first vertex. derived name. */
    void FUN_000a9cf0();

    Vec4 normal;    /* derived name */
    Edge edges[3];  /* derived name */
    float distance; /* derived name */
};

struct SupportQuery000a8ef0 /* derived name */
{
    /* The support point for a direction (0xa8ef0; the query's caller at
     * 0xa7153 and twice after). derived name. */
    void FUN_000a8ef0(const Vec4 &direction, SupportPoint000a8ef0 &pointOut) const;

    /* The support points for a direction and for its opposite, the one
     * whose difference lies farther along its direction from a point kept;
     * that distance returned in every lane (0xa8d80; the query at 0xa7409,
     * 0xa742e and 0xa756e). derived name. */
    Vec4 FUN_000a8d80(const Vec4 &direction, const Vec4 &point,
                      SupportPoint000a8ef0 &pointOut) const;

    u8 unknown0[0x50];
    const SupportShape000a8ef0 *support; /* derived name */
    u8 unknown58[0x18];
    const void *shapeA; /* derived name */
    const void *shapeB; /* derived name */
};

/* A field of a bit field map holds its own size (BitFieldMap00199770::
 * Block): FUN_00199600 takes one from the thread's temporary allocator, a
 * 0x28-byte header (its byte size at +0, an element size at +4, a bit
 * field's words at +8 in the block, the element storage pointer at +0x20)
 * before the bits and the elements; FUN_00199770 gives it back at that
 * size. */
void FUN_00199770(BitFieldMap00199770::Block *block); /* derived name */

/* The thread's teardown (derived name; 0x9a80): the thread's block and the
 * thread's router given up, always a success. */
hkResult FUN_00009a80(); /* derived name */

/* The thread's setup with its router (0x9a60). derived name. */
hkResult FUN_00009a60(hkMemoryRouter *router); /* derived name */

/* The singletons' list created, each record's instance made by its create
 * function in dependency order (0x9550; hkBaseSystem's start calls it).
 * derived name. */
void FUN_00009550(); /* derived name */

/* An empty function of the game region the base system's start calls last
 * (0xe98be0, a lone `ret`). derived name. */
void FUN_00e98be0(); /* derived name */

/* The calling thread's number (derived name), stored by the worker's
 * context (0x8f5e1). */
extern __thread int D_16dc068;

/* What a worker thread holds while it runs (FUN_000071a0 keeps one on its
 * stack, 0x80 bytes): the constructor FUN_0008f570 builds the router,
 * turns on flush-to-zero, hands the router to the memory system under the
 * name "hkWorkerThreadContext" (the string at 0x14c3ef0, which names the
 * class) and makes it the thread's (FUN_00009a60); the destructor undoes
 * it in reverse. */
class hkWorkerThreadContext
{
  public:
    /* 0x8f570: the thread's number kept in its thread-local word last. */
    hkWorkerThreadContext(int threadNumber);
    ~hkWorkerThreadContext();

    hkMemoryRouter memoryRouter; /* derived name */
};

void FUN_014aff00(); /* derived name */

/* The library's formatted print into a buffer of `size` bytes (derived name):
 * FUN_00017e80 starts the argument list and hands it to the imported
 * vsnprintf with the size widened (`movslq %esi`). */
int FUN_00017e80(char *buffer, int size, const char *format, ...); /* derived name */

/* Writes the Havok SDK version string, "hk_2014.2.0-r1", into a buffer of
 * `size` bytes (derived name); FUN_00183350 fills a 16-byte name with it
 * when the object at +0x10 has none. */
void FUN_0019d370(char *buffer, int size); /* derived name */

/* A reference-counted object (derived name; no type info names it) whose
 * vtable 0x16997f0 (address point 0x1699800) only its constructor
 * FUN_00061f00 stores; the game builds one at 0xea9d11. Slot 6 (0x61f40),
 * when the object it is given reads mode 1 (FUN_0000b670), moves a point
 * along a direction by the float at +0xc (1.5 on construction). */
class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;

class Object00061f00 : public hkReferencedObject /* derived name */
{
  public:
    Object00061f00();
    virtual ~Object00061f00();

    /* Slot 6 (0x61f40): on the first update in its state the character's
     * velocity along up raised to the speed that reaches the height under
     * the gravity, sqrt(2 g h), when it is below it; on a later one the
     * context changes to state 2. derived name. */
    void FUN_00061f40(hknpCharacterContext &context, const hknpCharacterInput &input,
                      hknpCharacterOutput &output);

    float valueC; /* derived name: the height of the jump, 1.5 on construction */
};

/* The character controller's state machine (derived names throughout: no
 * string names these classes; the shapes follow Havok's character states).
 * The context holds the state manager at +0x10 and the current state at
 * +0x18; FUN_0003e9c0 changes the state: the old state's handler (from the
 * manager, FUN_00035c40) is told through its slot 9, the new state stored,
 * then the new handler told. */
struct hknpCharacterInput /* derived name */
{
    /* The stick's two axes (the climbing state's 0x3e4b0 scales them).
     * derived names. */
    float inputLR;
    float inputUD;
    hkBool wantJump; /* derived name */
    u8 unknown9[7];
    Vec4 up;         /* derived name */
    Vec4 forward;    /* derived name */
    hkBool atLadder; /* derived name */
    u8 unknown31[0xf];
    /* The surface the character stands on, from +0x40: whether it moves,
     * then how well it supports the character (2: supported). */
    hkBool isSurfaceDynamic; /* derived name */
    u8 supportedState;       /* derived name */
    u8 unknown42[2];
    /* How far the character stands above the surface (the on-ground state
     * pulls it down along the normal when positive, 0x6fe7d). derived
     * name. */
    float surfaceDistanceExcess;
    u8 unknown48[8];
    Vec4 surfaceNormal;   /* derived name: the climbing state jumps off along it */
    Vec4 surfaceVelocity; /* derived name */
    u8 unknown70[8];
    /* The step's time (the in-air state scales its acceleration and the
     * gravity by it, 0x36693 and 0x366e6). derived name. */
    float deltaTime;
    u8 unknown7c[0x14];
    Vec4 velocity; /* derived name: the character's, at +0x90 */
    Vec4 gravity;  /* derived name: its length is the climbing state's jump speed */
};

struct hknpCharacterOutput /* derived name */
{
    Vec4 velocity; /* derived name */
    /* The velocity the states start from (the on-ground state's input to
     * its movement, 0x6fdef). derived name. */
    Vec4 inputVelocity;
};

/* A character state's id (derived names): the index of its handler in the
 * state manager, which travels zero-extended (0x35c40's `mov eax, esi`), as
 * an enumeration with no negative value does; eleven ids, the manager's
 * destructor's loop bound. */
enum hknpCharacterStateType /* derived name */
{
    HKNP_CHARACTER_STATE_COUNT = 11 /* derived name */
};

class hknpCharacterContext;

/* A character state's handler (derived names): what the manager holds by
 * id. The context's state change (0x3e9c0) tells the state it leaves
 * through slot 9 and the state it enters through slot 8, each with the
 * other state, the input and the output; slot 7 is the update (the in-air
 * state's 0x365e0). */
class hknpCharacterState : public hkReferencedObject /* derived name */
{
  public:
    virtual void unknownVirtual5();
    virtual void unknownVirtual6();
    virtual void update(hknpCharacterContext &context, const hknpCharacterInput &input,
                        hknpCharacterOutput &output); /* slot 7; derived name */
    virtual void enterState(hknpCharacterContext &context, int previousState,
                            const hknpCharacterInput &input,
                            hknpCharacterOutput &output); /* slot 8; derived name */
    virtual void leaveState(hknpCharacterContext &context, int nextState,
                            const hknpCharacterInput &input,
                            hknpCharacterOutput &output); /* slot 9; derived name */
};

/* The state manager (derived name; vtable 0x1692eb0): a reference-counted
 * object of 0x68 bytes the context holds a reference to, eleven state
 * pointers by id from +0x10 (the game registers its states into them from
 * 0xea9c20, FUN_00035ba0 replacing one: a reference taken to the new
 * handler, the old one's released); FUN_00035c40 returns its handler for a
 * state. The owner at
 * 0x3e9c0 calls slot 9 of the old state's handler and slot 8 of the new
 * one, fetching each through that getter. */
class hknpCharacterStateManager : public hkReferencedObject /* derived name */
{
  public:
    /* 0x359d0: no state registered. */
    hknpCharacterStateManager();

    /* 0x35b10: each registered state's reference released; the deleting
     * destructor 0x35a40 runs it and frees through the class's delete. */
    virtual ~hknpCharacterStateManager();

    static void operator delete(void *object, unsigned long numBytes)
    {
        freeReferencedObject(object, numBytes);
    }

    /* 0x35c40: the handler registered for a state. derived name. */
    hknpCharacterState *FUN_00035c40(hknpCharacterStateType state) const;

    /* 0x35ba0: a handler registered for a state, referenced before the one
     * it replaces is released (the game registers its states at 0xea9c25
     * on). derived name. */
    void FUN_00035ba0(hknpCharacterState *handler, hknpCharacterStateType state);

    hknpCharacterState *registeredState[HKNP_CHARACTER_STATE_COUNT]; /* derived name */
};

/* The character context (vtable 0x16969d0, address point 0x16969e0, D14's
 * row hknpCharacterContext; no string names it, the shape is Havok's character
 * context): 0x50 bytes, built only by the game (0xeaa611, from the thread's
 * heap, initial state 2). Slot 0 is the complete destructor 0x3e960, slot 1
 * the deleting one 0x3e8c0, slots 2 to 4 hkReferencedObject's. */
class hknpCharacterContext : public hkReferencedObject /* derived name */
{
  public:
    /* 0x3e840: the manager referenced, the initial state current and
     * previous, filtering on, a zero surface velocity. */
    hknpCharacterContext(const hknpCharacterStateManager *stateManager, int initialState);

    /* 0x3e960: the manager's reference released. */
    virtual ~hknpCharacterContext();

    /* The class allocator's delete (the deleting destructor 0x3e8c0 frees
     * at the recorded size, 0x50 by default). */
    static void operator delete(void *object, unsigned long numBytes)
    {
        freeReferencedObject(object, numBytes);
    }

    void FUN_0003e9c0(int state, const hknpCharacterInput &input,
                      hknpCharacterOutput &output); /* derived name */

    /* The character type set (0x3ea60; the game sets 1 at 0xeaa625).
     * derived name. */
    void FUN_0003ea60(int type);

    /* The previous surface velocity (0x3ea80, out of line: the on-ground
     * state calls it, 0x6fdd7). derived name. */
    const Vec4 &FUN_0003ea80() const;

    /* The updates since the state changed (the getter folded onto the
     * int-at-+0x40 body 0xb670; 0x61f40 asks it). derived name. */
    int FUN_0000b670() const;

    int characterType;                             /* derived name: 0x3ea60 sets it */
    const hknpCharacterStateManager *stateManager; /* derived name */
    int currentState;                              /* derived name: 0x3e9b0 returns it */
    int previousState;                             /* derived name */
    hkBool filterEnable;                           /* derived name: 0x3ea50 sets it */
    float maxLinearAcceleration;                   /* derived name */
    float maxLinearSpeed;                          /* derived name */
    float gain;                                    /* derived name */
    Vec4 previousSurfaceVelocity;                  /* derived name: 0x3ea80 returns its address */
    int numUpdatesInCurrentState;                  /* derived name: 0x3ea70 returns it */
};

/* The in-air state (derived name; vtable 0x1693610, address point
 * 0x1693620, constructor 0x365a0: gain 0.05, air speed 10 and maximum
 * acceleration 50 from +0xc). Slot 7 (FUN_000365e0) leaves the state for
 * the ground (state 0) once supported, for climbing (state 3) at a
 * ladder. */
class hknpCharacterStateInAir : public hkReferencedObject /* derived name */
{
  public:
    hknpCharacterStateInAir();
    /* Empty (the shared 0x1c1e0); the deleting destructor is 0x1ba30, the
     * body every vtable of a 0x18-byte reference-counted class with an empty
     * destructor cites (D15; none of the eleven classes has other members
     * beside it, so it is named for the first vtable among them,
     * docs/NOTES.md Round 35). */
    virtual ~hknpCharacterStateInAir();

    static void operator delete(void *object, unsigned long numBytes);

    /* Slot 6 (0x36610): the movement at the air speed toward the stick,
     * along the up axis, accelerating at most the maximum over the step;
     * the vertical part of the velocity then put back as it came in, and
     * the gravity added over the step. derived name. */
    void FUN_00036610(hknpCharacterContext &context, const hknpCharacterInput &input,
                      hknpCharacterOutput &output);

    void FUN_000365e0(hknpCharacterContext &context, const hknpCharacterInput &input,
                      hknpCharacterOutput &output); /* vtable slot 7; derived name */

    float gain;                  /* derived name */
    float airSpeed;              /* derived name */
    float maxLinearAcceleration; /* derived name */
};

inline void hknpCharacterStateInAir::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpFirstPersonGun::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

/* The climbing state (derived name; its vtable 0x16968c0 has no type info
 * and no row; slot 7 is 0x3e430). */
/* What the character's movement is computed from (derived names; 0x3bc10
 * takes it with the output velocity). */
struct CharacterMovementInput /* derived name */
{
    CharacterMovementInput() : flag68(false) {}

    Vec4 forward;
    Vec4 up;
    Vec4 surfaceNormal;
    Vec4 currentVelocity;
    Vec4 desiredVelocity;
    Vec4 surfaceVelocity;
    float gain;
    float maxVelocityDelta;
    bool flag68;
};

/* The movement toward the desired velocity along the surface, into the
 * output velocity (0x3bc10). derived name. */
void FUN_0003bc10(const CharacterMovementInput &input, Vec4 &velocityOut);

class hknpCharacterStateClimbing : public hkReferencedObject /* derived name */
{
  public:
    /* Slot 6 (0x3e4b0): on the ladder, moved along the surface by the
     * stick, ten metres a second, pressed one tenth into the surface.
     * derived name. */
    void FUN_0003e4b0(hknpCharacterContext &context, const hknpCharacterInput &input,
                      hknpCharacterOutput &output);

    /* Slot 7 (0x3e430): off the ladder, the character is in the air
     * (state 2); a jump pushes it off along the surface's normal at the
     * speed of gravity's length first. derived name. */
    void FUN_0003e430(hknpCharacterContext &context, const hknpCharacterInput &input,
                      hknpCharacterOutput &output);
};

/* The world's set of default modifiers (derived name; vtable 0x16991e0,
 * address point 0x16991f0, no type info; built inline by 0x48b20 at
 * 0x49d8b, 0xe8 bytes): twenty modifier objects from +0x10 to +0xd8, each
 * with the thirteen-slot interface (docs/NOTES.md, the round of
 * FUN_0016d1f0). */
class DefaultModifierSet : public hkReferencedObject /* derived name */
{
  public:
    /* Empty (the shared 0x3b640; the members' destructors are empty too);
     * the deleting destructor 0x48ad0 frees the set through the class
     * allocator, the body only this vtable cites. */
    virtual ~DefaultModifierSet();

    static void operator delete(void *object, unsigned long numBytes);

    u8 unknownC[0xdc];
};

inline void DefaultModifierSet::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkGeometry::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *hknpMaterialLibrary::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void hknpMaterialLibrary::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpVehicleDefaultTransmission::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkpLinearParametricCurve::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkPackfileWriter::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

/* One wheel's state for the step (inline in slots 5 and 7, 0x1789a0 and
 * 0x178fd0): its transform's rotation from the
 * chassis's orientation, the wheel's steering and the chassis frame with its
 * first two axes swapped, the transform at the hard point, and the cast's end
 * the suspension's length along its direction. */
inline void hknpVehicleLinearCastWheelCollide::updateWheelState(const hknpVehicleInstance *vehicle,
                                                                u8 wheelIndex)
{
    const hknpVehicleInstance::WheelInfo &wheelInfo = vehicle->wheelsInfo[wheelIndex];
    WheelState &wheelState = wheelStates[wheelIndex];

    hknpWorld *world = vehicle->world;
    const hknpBody &chassis = world->bodyManager.bodies[vehicle->bodyId.value];
    const hkQuaternion &chassisOrientation =
        world->motionManager.motions[chassis.motionId].orientation;
    hkQuaternion wheelOrientation;
    wheelOrientation.setMul(chassisOrientation, wheelInfo.steeringOrientationChassisSpace);

    const hkMatrix3 &frame = vehicle->data->chassisOrientation;
    hkMatrix3 rotation;
    rotation.col0 = frame.col1;
    rotation.col1 = frame.col0;
    rotation.col2 = frame.col2;
    hkQuaternion shapeOrientation; /* derived name */
    shapeOrientation.FUN_0001a1c0(rotation);
    wheelOrientation.setMul(wheelOrientation, shapeOrientation);
    wheelState.transform.rotation.FUN_0000bd30(wheelOrientation);

    wheelState.transform.translation = wheelInfo.hardPointWs;
    wheelState.to =
        _mm_add_ps(_mm_mul_ps(_mm_set1_ps(vehicle->suspension->wheelParams[wheelIndex].length),
                              wheelInfo.suspensionDirectionWs),
                   wheelInfo.hardPointWs);
}

inline void hknpVehicleLinearCastWheelCollide::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxIndexBuffer::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void *PageAllocator::operator new(unsigned long numBytes)
{
    return D_16dc070->temp58->blockAlloc(static_cast<int>(numBytes));
}

inline void PageAllocator::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void StringMap::operator delete(void *object, unsigned long numBytes)
{
    D_16dc070->temp58->blockFree(object, int(numBytes));
}

inline void hkSimpleLocalFrame::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkSkinBinding::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxSkinBinding::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkcdPlanarSolid::NodeStorage::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxSparselyAnimatedBool::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxMeshSection::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxSparselyAnimatedString::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hkxSparselyAnimatedInt::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpCharacterProxy::operator delete(void *object, unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

inline void hknpConvexPolytopeShape::Connectivity::operator delete(void *object,
                                                                   unsigned long numBytes)
{
    freeReferencedObject(object, numBytes);
}

/* The on-ground state (derived name; vtable 0x169ae30, address point
 * 0x169ae40, no row yet; constructor 0x6fcf0: gain 0.95, walk speed 10
 * and maximum acceleration 200 from +0xc, then three flags from +0x18, the
 * first set). The game builds the 0x20-byte object at 0xea9c17 and
 * registers it as state 0 through 0x35ba0. Slots 6 and 7 are 0x6fdb0 and
 * 0x6fd40. */
class hknpCharacterStateOnGround : public hkReferencedObject /* derived name */
{
  public:
    hknpCharacterStateOnGround();
    virtual ~hknpCharacterStateOnGround();

    /* Slot 7 (0x6fd40): a jump starts jumping (state 1), a ladder climbing
     * (state 3); a character no longer supported is in the air (state 2),
     * its velocity first stripped of the part along up when the state kills
     * it on launch. derived name. */
    void FUN_0006fd40(hknpCharacterContext &context, const hknpCharacterInput &input,
                      hknpCharacterOutput &output);

    /* Slot 6 (0x6fdb0): the velocity relative to the surface moved toward
     * the stick's at the walk speed, pulled down along the surface normal
     * when above it, its fall along up limited to the gravity's step when
     * asked, then put back on the horizontal at the same speed unless
     * disabled. derived name. */
    void FUN_0006fdb0(hknpCharacterContext &context, const hknpCharacterInput &input,
                      hknpCharacterOutput &output);

    float gain;                         /* derived name */
    float walkSpeed;                    /* derived name */
    float maxLinearAcceleration;        /* derived name */
    hkBool killVelocityOnLaunch;        /* derived name */
    hkBool limitVerticalVelocity;       /* derived name */
    hkBool disableHorizontalProjection; /* derived name */
};

/* The world's two tables of shape functions (derived names), filled by its
 * constructor: from +0x58 (0x4a5b0 onward) and from +0x420 (0x4a850
 * onward). Some entries are adaptors in the world's file that pass the
 * table's arguments on to a function of another signature, keeping every
 * register argument and re-widening the bool on the stack (cookbook 17):
 * the +0x420 table's adaptors (0x52380 to 0x52d80) take ten arguments and
 * drop the seventh, the +0x58 table's (0x56360 to 0x57050) take nine and
 * pass all of them. The argument types are not recovered, except for the
 * closest points functions (0x56360 to 0x56be0, each adaptor followed by
 * the flipped entry for its function, func_00056390.cpp's template). */
void FUN_000da720(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_000ee260(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_000f1ca0(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_00117280(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_0012e7f0(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_000dcae0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_000f2d80(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_0011c290(void *argument1, void *argument2, void *argument3, void *argument4,
                  void *argument5, void *argument6, void *argument7, bool argument8,
                  void *argument9); /* derived name */
void FUN_001219f0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_00123760(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_0012eda0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_00136000(void *argument1, void *argument2, void *argument3, void *argument4,
                  void *argument5, void *argument6, void *argument7, bool argument8,
                  void *argument9); /* derived name */
void FUN_0014cd80(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_00052380(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_00052600(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_00052880(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_00052b00(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_00052d80(hknpCollisionQueryContext *context, const hknpShapeCastQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped, hknpCollisionQueryCollector *hitCollector,
                  hknpCollisionQueryCollector *startPointCollector); /* derived name */
void FUN_00056360(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_00056580(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_000567a0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_000569c0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_00056be0(hknpCollisionQueryContext *context, const hknpClosestPointsQuery &query,
                  const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
                  const hknpQueryFilterData &targetShapeFilterData,
                  const hknpShapeQueryInfo &targetShapeInfo, const hkTransform &queryToTarget,
                  bool queryAndTargetSwapped,
                  hknpCollisionQueryCollector *collector); /* derived name */
void FUN_00056e00(void *argument1, void *argument2, void *argument3, void *argument4,
                  void *argument5, void *argument6, void *argument7, bool argument8,
                  void *argument9); /* derived name */
void FUN_00056e30(void *argument1, void *argument2, void *argument3, void *argument4,
                  void *argument5, void *argument6, void *argument7, bool argument8,
                  void *argument9); /* derived name */
void FUN_00057050(void *argument1, void *argument2, void *argument3, void *argument4,
                  void *argument5, void *argument6, void *argument7, bool argument8,
                  void *argument9); /* derived name */

/* One cell's sums over its bodies (derived names): their integer
 * positions' coordinates and their number, 64-bit (0x60d50 converts them
 * with vcvtsi2ss of a quadword); sixteen cells to a block, one block a
 * thread. */
struct CellSums00060d50 /* derived name */
{
    s64 x;
    s64 y;
    s64 z;
    s64 count;
};

struct CellSumsBlock00060d50 /* derived name */
{
    CellSums00060d50 cells[16];
};

/* Up to 16 points over the space splitters' base (derived names; vtable
 * 0x1699510, address point 0x1699520, stored by its constructor
 * FUN_00060c70): the world builds it in 0x170 bytes (0x4991f) when its
 * cinfo's byte at +0x50 is 1, and it is kind 1, whose cell is the nearest
 * point (FUN_00061060). A flag per point from +0x28 (the constructor clears
 * them) and the points from +0x70. Slot 3 (0x61280) moves every flagged
 * point by an offset. */
class FlaggedPoints00060c70 : public hknpSpaceSplitter /* derived name */
{
  public:
    /* Out of line (0x60c70): numPoints points on a grid four wide, 10 apart
     * (the rows also rise by 5), none flagged, and their pairs. */
    FlaggedPoints00060c70(int numPoints);

    virtual void FUN_00061280(const Vec4 &offset); /* vtable slot 3; derived name */

    /* The cell of a position, its nearest point (0x61060; the world's motion
     * update at 0xcd50a). derived name. */
    void FUN_00061060(const Vec4 &position, int *cellOut) const;

    /* New bodies spread over the points (0x611a0; the island activation
     * calls it for a splitter of kind 1 at 0x63bc8): the running total
     * raised, and as many points as the bodies' share of the points, at
     * most one per eight bodies, moved in turn from the least used one to
     * even steps along the box's diagonal, each given its share of the
     * bodies. derived name. */
    void FUN_000611a0(int numBodies, const hkAabb &aabb);

    /* The points moved to their bodies' mean positions (0x60d50; the solve
     * finalize task calls it for a splitter of kind 1 at 0x14ed86): the
     * threads' sums added up per point, each point's count kept and its
     * position the mean taken out of the integer space, an empty point at
     * the origin; then the least used point merged into the most used one
     * when more points are in use than one per eight bodies, or the most
     * used one split onto an empty point when fewer are and it holds
     * fifteen bodies or more; every empty point sent far away. derived
     * name. */
    void FUN_00060d50(const CellSumsBlock00060d50 *blocks, int numBlocks,
                      const hkIntSpaceUtil &intSpace);

    int flags[16];   /* derived name */
    Vec4 points[16]; /* derived name */
};

/* The cell of a position by the splitter's kind: one cell, the nearest
 * point, or the grid's (inline in the world's motion update, 0xcd4f6, and
 * in a motion's set-up, 0x1572c4). derived name. */
inline int cellOf(const hknpSpaceSplitter *splitter, const Vec4 &position)
{
    int cell = 0;
    switch (splitter->type) {
    case 0:
        cell = 0;
        break;
    case 1:
        static_cast<const FlaggedPoints00060c70 *>(splitter)->FUN_00061060(position, &cell);
        break;
    case 2:
        static_cast<const hknpGridSpaceSplitter *>(splitter)->FUN_00060c10(position, &cell);
        break;
    }
    return cell;
}

/* Deleting destructors written as calls while their classes' destructors
 * are not (cookbook 15, 97): the base destructor, then the object back to
 * the thread's heap at its recorded size, the class's own by default. The
 * base destructors not declared elsewhere come first. derived names. */
void FUN_0004b040(hknpWorld *self);
void FUN_0008d2c0(hkxScene *self);

void FUN_000231b0(hkMemoryMeshBody *self);                 /* slot 1 of 0x1691600 */
void FUN_00033f40(hknpStaticCompoundShapeInternals *self); /* slot 1 of 0x1692830 */
void FUN_0003b050(hknpDecoratorShape *self);               /* slot 1 of 0x16958d0 */
/* Also slot 1 of hknpConvexShape's vtable 0x1697d90 (one body for the
 * classes of 0x30 bytes, named for the sphere's constructor beside it,
 * 0x3c540; D15). */
void FUN_0003c370(hknpSphereShape *self);           /* slot 1 of 0x1695c10 */
void FUN_0004aff0(hknpWorld *self);                 /* slot 1 of 0x1699220 */
void FUN_0006b7d0(RefArrays0005a230 *self);         /* slot 1 of 0x169ab10 */
void FUN_0008beb0(hkxMesh *self);                   /* slot 1 of 0x16a25a0 */
void FUN_0008d270(hkxScene *self);                  /* slot 1 of 0x16a2910 */
void FUN_000aa680(hkSkinnedRefMeshShape *self);     /* slot 1 of 0x16a38b0 */
void FUN_00157ea0(hknpBallGun *self);               /* slot 1 of 0x16a48d0 */
void FUN_00159600(hknpProjectileGun *self);         /* slot 1 of 0x16a4b30 */
void FUN_0016a640(hknpScaledConvexShapeBase *self); /* slot 1 of 0x16a5390 */

/* An object the collide step 0x15c5f0 resets before its work (derived
 * names): 0x420 bytes, cleared to zero vectors when the thread's timer
 * stream has room, else every word set to one; the choice kept at +0x410
 * (FUN_0017a360). */
struct Object0017a360 /* derived name */
{
    void FUN_0017a360(bool timersEnabled); /* derived name */

    Vec4 unknown0[65];
    bool timersEnabled; /* derived name */
};

/* A constraint atom's solver setup (derived names): the parameters at
 * 0x17d430's first argument, the scales at its second, the result at its
 * third; the 0x50-byte schema of type 10 written at the stream position
 * and the position moved past it. */
struct SetupParams0017d430 /* derived name */
{
    float unknown0;
    float unknown4;
    float unknown8;
    float unknownc;
    float unknown10;
    float unknown14;
};

struct SetupScales0017d430 /* derived name */
{
    float unknown0;
    float unknown4;
    float unknown8;
};

struct SetupOut0017d430 /* derived name */
{
    u8 unknown0[0xc];
    float unknownc;
};

struct Schema0017d430 /* derived name */
{
    u8 type;
    u8 unknown1[0x2f];
    float unknown30;
    float unknown34;
    float unknown38;
    float unknown3c;
    float unknown40;
    u8 unknown44[0xc];
};

/* derived name: 0x17d430, called by the solver's setup at 0xcc9aa. */
void FUN_0017d430(const SetupParams0017d430 *params, const SetupScales0017d430 *scales,
                  SetupOut0017d430 *out, Schema0017d430 **schemaInOut);

/* What a loaded buffer of the thread's heap keeps at its end (derived
 * names): the number of objects to clean up in its last four bytes, after
 * that many records of an object's type info and the object. */
struct LoadedObjectRecord /* derived name */
{
    const hkTypeInfo *type; /* derived name */
    void *object;           /* derived name */
};

/* A loaded buffer given back (0x19bb80; the loader's 0x19a7c0 frees each of
 * its buffers with it): each recorded object cleaned up through its type
 * info, then the block freed; always 0. derived name. */
int FUN_0019bb80(void *buffer); /* derived name */

/* INFERRED: a vertex as a class of its own over hkVector4. No type info names it; two sites show it:
 * the search 0xa1960 starts its loop pointer behind the first four (0xa19b6), which LLVM 3.3 gives
 * where the pointer was converted to hkVector4's on the way in, and 0x16a9c0 keeps a vertex's w
 * through the scale and the translation, so w is no coordinate. */
struct Vertex000a6d60 : hkVector4 /* derived name */
{};

/* A convex shape's vertices as the ray cast against them reads them
 * (derived names): the first and their count, a convex shape's
 * hkRelArray<hkVector4> (0x435a0 passes hknpConvexShape's vertices). */
struct VertexView000a6d60 /* derived name */
{
    const Vertex000a6d60 *vertices;
    int numVertices;
};

/* The support provider the ray cast 0x9fed0 asks for a shape's farthest
 * vertex along a direction (vtable 0x16a37f0, ruled by D14 from the 16-byte
 * object 0xa6d60 builds on its stack: an int 0 at +8, a byte 0x41 at +0xc;
 * slot 0 the empty 0x8c0a0, slot 1 the folded 16-byte delete 0x13e50).
 * derived names. */
class Collector000a6d60 /* derived name */
{
  public:
    Collector000a6d60() : unknown8(0), unknownC(0x41) {}

    virtual ~Collector000a6d60() {}

    /* Slot 2 (0xa1960): the vertex of the view whose dot product with the
     * direction is the largest, four at a time; the two vectors at the end
     * cleared. derived name. */
    virtual void FUN_000a1960(const VertexView000a6d60 *view, const Vec4 &direction,
                              const void *argument3, const void *argument4, Vec4 *vertexOut,
                              Vec4 *argument6, Vec4 *argument7) const;

    int unknown8; /* derived name */
    u8 unknownC;  /* derived name */
};

/* The working storage of the ray cast 0x9fed0, 0xc0 bytes it writes
 * before it reads (derived names). */
struct RayCastStorage0009fed0 /* derived name */
{
    Vec4 unknown[12];
};

/* Where the ray cast leaves a hit (derived names): the normal, then the
 * fraction along the ray, which comes in as the limit. */
struct RayHit000a6d60 /* derived name */
{
    Vec4 normal;
    Vec4 fraction;
};

/* A ray cast between two support providers and their data (0x9fed0, the
 * second's data null when it is a point): true when it hits within the
 * fraction, which it lowers, with the normal. derived name. */
bool FUN_0009fed0(RayCastStorage0009fed0 *storage, const Collector000a6d60 *shapeA,
                  const VertexView000a6d60 *dataA, const void *dataB, const void *ray,
                  const Collector000a6d60 *shapeB, Vec4 *fractionInOut, Vec4 *normalOut);

/* A ray cast against a set of vertices (0xa6d60): true when it hits with a
 * fraction other than zero. derived name. */
bool FUN_000a6d60(const Vertex000a6d60 *vertices, int numVertices, const void *ray,
                  RayHit000a6d60 *hit);

/* Lists of indices and their packed copy (derived names): a list is its
 * indices and their count, 16 bytes; a range is where a list's copy starts
 * among the packed indices and its count, zero for a list of fewer than two
 * (the solve data task 0x16e0e0 sets every range to -1 and 0 first). */
struct IndexList000477f0 /* derived name */
{
    const int *indices;
    int numIndices;
};

struct IndexRange000477f0 /* derived name */
{
    IndexRange000477f0(int start_, int count_) : start(start_), count(count_) {}

    int start;
    int count;
};

/* The lists at +0x28 of the solve data task's object at +0x110 (derived
 * names). */
struct IndexLists000477f0 /* derived name */
{
    /* 0x477f0 (called at 0x16e270): each list of two or more indices
     * copied into the packed indices, its first index written as zero and
     * the copy padded with zeros to a multiple of four, its range recorded;
     * the packed indices reserved for all of them first. derived name. */
    void FUN_000477f0(hkArray<IndexRange000477f0> &ranges, hkArray<int> &indices) const;

    u8 unknown0[0x28];
    IndexList000477f0 *lists;
    int numLists;
};

/* Positions kept once each (derived names; the mesh builder 0x9b500 keeps
 * one on its stack, its arrays and map freed at its end): the positions, a
 * map from a position's hash to the first entry of its chain, and the
 * chains' entries, each a position's index and the next entry's (-1 ends
 * the chain). */
struct UniquePositions000aa8b0 /* derived name */
{
    struct Entry {
        int positionIndex;  /* derived name */
        int nextEntryIndex; /* derived name */
    };

    /* The index of a position equal in x, y and z, the position added when
     * there is none (0xaa8b0). derived name. */
    int FUN_000aa8b0(const hkVector4 &position);

    hkArray<hkVector4> positions; /* derived name */
    OwnedPointerMap hashMap;      /* derived name */
    hkArray<Entry> entries;       /* derived name */
};

/* A polytope's volume integration over its faces (derived names after
 * Mirtich's: the projection axis C, the projection integrals of a face, its
 * face integrals). */
/* A polytope's volume integration face by face (derived names after
 * Mirtich's algorithm, which the arithmetic follows term for term): the
 * projection axis C at +0, the face's projection integrals packed four to a
 * vector from +0x10 (0x29b60 sums them over the face's edges), its face
 * integrals from +0x70. */
struct VolumeIntegrator00029b60 /* derived name */
{
    void FUN_00029b60(const Vec4 *vertices);                     /* derived name */
    void FUN_00029f00(const Vec4 *vertices, const Vec4 &normal); /* derived name */
    /* The volume integrals of a closed triangle mesh, its vertices moved
     * by an offset (Mirtich's compVolumeIntegrals; 0x2a1c0, called at
     * 0x288c0). derived name. */
    void FUN_0002a1c0(const hkGeometry &geometry, const Vec4 &offset);

    int axisC;
    Vec4 p1;
    Vec4 pab;
    Vec4 paab;
    Vec4 pabb;
    Vec4 pa;
    Vec4 pb;
    Vec4 faab;
    Vec4 fbbc;
    Vec4 fcca;
    Vec4 fa;
    Vec4 fb;
    Vec4 fc;
    /* The volume integrals (Mirtich's T0, T1, T2 and TP), every lane of the
     * first. derived names. */
    Vec4 t0;
    Vec4 t1;
    Vec4 t2;
    Vec4 tp;
};

/* Here and not in its class: the array's growth and the placement new are
 * this header's. derived name. */
inline void hknpBodyManager::scheduleBodyChange(int bodyId, u16 kind)
{
    int &index = scheduledBodyChangeIndices[bodyId];
    ScheduledBodyChange *change;
    if (index == 0x7fffffff) {
        index = scheduledBodyChanges.getSize();
        change = new (&scheduledBodyChanges.expandOneUnconstructed()) ScheduledBodyChange();
        change->bodyId = bodyId;
    } else {
        change = &scheduledBodyChanges[index];
    }
    change->flags |= kind;
}

#endif
