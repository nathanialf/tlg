/* src/include/tlg_game_particleswing.h: the particles' swing objects (game
 * region; docs/TARGETS.md). The class names and the field names are the
 * executable's own (its type registrations in FUN_0092ddb0:
 * "ParticleObject" 0x40 bytes, "TricoSwingObjectFactory" 0x40,
 * "ParticleSwingObjectInformation" 0x58, "TricoParticleSwingSetNormal" 0x70
 * with the array "ParticlePositionSwing" at +0x58, "TricoParticleSwingNormal"
 * 0x98 with "amplitude" at +0x40 to "cycleOffsetRange" at +0x8c,
 * "ParticlePositionSwing" 0x98); every other name is derived. */
#ifndef TLG_GAME_PARTICLESWING_H
#define TLG_GAME_PARTICLESWING_H

#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_types.h"

/* derived names: three floats, zero when made and copied lane by lane
 * (FUN_00b3e370: fifteen floats cleared in one block and 22 dword moves for
 * one copy of the parameters below) */
struct Float3 { /* derived name */
    float x;
    float y;
    float z;

    Float3() : x(0.0f), y(0.0f), z(0.0f) {}

    /* three values in turn (the emission shapes' constructors,
     * tlg_game_object016d3018.h) */
    Float3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    Float3 &operator=(const Float3 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

/* derived name: a swing's parameters, 0x58 bytes, the part of
 * TricoParticleSwingNormal from +0x40 that the particles' object keeps a
 * copy of (its level at +0x6c and its array at +0xd0). A pointer to a swing
 * turned into one is tested for null (`lea rbx, [rdi+0x40]; test rdi, rdi;
 * cmove rbx, rdi` at 0xb3e5cb), so it is a base of the swing's class. */
struct Level01395e80 {       /* derived name */
    Float3 amplitude;        /* +0x0 */
    Float3 amplitudeRange;   /* +0xc */
    Float3 cycle;            /* +0x18 */
    Float3 cycleRange;       /* +0x24 */
    Float3 bootTime;         /* +0x30 */
    int isRandom;            /* +0x3c: 1 when made (`mov dword [rdx+rax+0x3c], 1` at 0xb3e574) */
    Float3 cycleOffset;      /* +0x40 */
    Float3 cycleOffsetRange; /* +0x4c */

    Level01395e80() : isRandom(1) {}
};

static_assert(sizeof(Level01395e80) == 0x58, "the swing's parameters: 0x98 - 0x40");

class ParticleObject : public Object016b9108
{
    u8 unknown24[0x1c];
};

static_assert(sizeof(ParticleObject) == 0x40, "ParticleObject is registered with 0x40 bytes");

class TricoParticleSwingNormal : public ParticleObject, public Level01395e80
{
};

static_assert(sizeof(TricoParticleSwingNormal) == 0x98,
              "TricoParticleSwingNormal is registered with 0x98 bytes");

class ParticlePositionSwing : public TricoParticleSwingNormal
{
};

class TricoSwingObjectFactory : public ParticleObject
{
};

/* derived name: what the information's pointer at +0x40 holds, as
 * FUN_00b3e370 reads it: a float at +0x88 (the amplitudes' scale:
 * FUN_00b3e690 multiplies by the copy of it); the rest is not traced */
struct SwingOwner00b3e370 { /* derived name */
    u8 unknown0[0x88];
    float unknown88; /* +0x88 */
};

class ParticleSwingObjectInformation : public TricoSwingObjectFactory
{
  public:
    SwingOwner00b3e370 *unknown40; /* +0x40 (derived name) */

  private:
    u8 unknown48[0x10];
};

static_assert(sizeof(ParticleSwingObjectInformation) == 0x58,
              "ParticleSwingObjectInformation is registered with 0x58 bytes");

class TricoParticleSwingSetNormal : public ParticleSwingObjectInformation
{
  public:
    Array05943280<ParticlePositionSwing *> swings; /* +0x58: "ParticlePositionSwing" */
};

static_assert(sizeof(TricoParticleSwingSetNormal) == 0x70,
              "TricoParticleSwingSetNormal is registered with 0x70 bytes");

#endif
