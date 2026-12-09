/* src/include/tlg_game_rigidbodyext.h: the component classes whose types
 * register as "PhysicsExt", "VolumeExt" and "RigidBodyExt" (game region;
 * docs/TARGETS.md). The class and field names in quotes are the
 * registrations' strings; every other name here is derived. */
#ifndef TLG_GAME_RIGIDBODYEXT_H
#define TLG_GAME_RIGIDBODYEXT_H

#include <stddef.h>

#include "tlg_game_node.h"
#include "tlg_math.h"

/* FUN_00ceb0b0 registers it (FUN_00cbb0e0 at 0xcebc99: the name
 * "PhysicsExt", the parent "EntityExt", the size 0x60) with the field
 * records named in quotes below (each of record kind 0, an int); the
 * derived classes put their first fields at +0x5c, in this one's tail
 * padding */
struct PhysicsBody00ea20b0; /* derived name: the physics world's body (its id at +0x34) */

struct PhysicsExt : Component00503fb0 {
    u8 unknown34[0x14];
    PhysicsBody00ea20b0 *body; /* +0x48: null while it has none (0xea214b) */
    int physicsType;           /* +0x50: "physicsType" */
    int phase;                 /* +0x54: "phase" */
    int active;                /* +0x58: "active" */
};

/* FUN_00cebf60 registers it (FUN_00cbb0e0 at 0xced3c4: the name
 * "VolumeExt", the parent "PhysicsExt", the size 0xb0) with the field
 * records "selfFilter" at +0x5c, "targetFilter" +0x60, "nonContactGroup"
 * +0x64, "PhysicsShape" +0x68, "centerOfMass" +0x80, "invInertiaTensor"
 * +0x90, "volumeFlags" +0xa0, "impulseFlags" +0xa4 and "userFlags" +0xa8 */
struct VolumeExt : PhysicsExt {
    int selfFilter;   /* +0x5c: "selfFilter" */
    int targetFilter; /* +0x60: "targetFilter"; a change sets flag 4 of `flags` (0x48f788) */
    /* +0x64: "nonContactGroup"; bit 28 is set by FUN_00abb6d0 and cleared
     * by FUN_00abbbe0, each time with flag 4 of `flags` at +0x20 (`and ecx,
     * 0xefffffff; cmp edx, ecx; je` at 0xabbc7a) */
    unsigned flags64;
    u8 unknown68[0x44];
};

/* the class of the type D_5946a58 points to: FUN_00cf2ea0 registers it
 * (FUN_00cbb0e0 at 0xcf52ff: the name "RigidBodyExt", the parent
 * "VolumeExt", the size 0x160), its own field records from +0xac */
struct RigidBodyExt : VolumeExt {
    /* +0xac: a field record with no name (an int); a change sets flag 0x10
     * of `flags` (0x48f771, 0xac50c0) */
    int unknownac;
    u8 unknownb0[0xc];
    float gravityFactor; /* +0xbc: "gravityFactor"; a change sets flag 2 of `flags` */
    u8 unknownc0[0xa0];
};

/* the class of the type D_5a8d750 points to: FUN_00e8efc0 registers it
 * (FUN_00cbb0e0 at 0xe90187: the name "CharacterBodyExt", the parent
 * "VolumeExt", the size 0xf0) with the field records "velocity" at +0xb0,
 * "angularVelocity" +0xc0 and "mass" +0xd0 */
struct CharacterBodyExt : VolumeExt {
    Float4A velocity;        /* +0xb0: "velocity" */
    Float4A angularVelocity; /* +0xc0: "angularVelocity" */
    float mass;              /* +0xd0: "mass" */
    u8 unknownd4[0x1c];
};

static_assert(offsetof(CharacterBodyExt, velocity) == 0xb0 &&
                  offsetof(CharacterBodyExt, mass) == 0xd0 && sizeof(CharacterBodyExt) == 0xf0,
              "CharacterBodyExt");

static_assert(offsetof(PhysicsExt, body) == 0x48 && offsetof(PhysicsExt, physicsType) == 0x50 &&
                  offsetof(PhysicsExt, active) == 0x58 && sizeof(PhysicsExt) == 0x60 &&
                  offsetof(VolumeExt, flags64) == 0x64 && sizeof(VolumeExt) == 0xb0 &&
                  sizeof(RigidBodyExt) == 0x160,
              "RigidBodyExt");

#endif
