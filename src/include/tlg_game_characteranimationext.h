/* src/include/tlg_game_characteranimationext.h: the components of the
 * types "AnimationExt" and "CharacterAnimationExt" (game region;
 * docs/TARGETS.md). The type and field names are the registrations'
 * (FUN_00cbb0e0): "AnimationExt" (FUN_00be6470, 0xbe6be4; size 0x3aa0,
 * parent "EntityExt", the global D_58b65c0) and "CharacterAnimationExt"
 * (FUN_00523080, 0x525379; size 0x4e40, parent "AnimationExt", the global
 * D_57db090, stored at 0x52537e). Only the members a written function
 * reads are laid out; the rest is not traced. */
#ifndef TLG_GAME_CHARACTERANIMATIONEXT_H
#define TLG_GAME_CHARACTERANIMATIONEXT_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_map00be3040.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_math.h"

/* the type "CharacterAnimationExt" registers (0x52537e) */
extern Type00503fb0 *D_57db090;

struct AnimationExt : Object01343880 {
    u8 unknown34[0x20];
    /* +0x54: what one animation has is given to another one more: FUN_00719c40 sets the character's
     * own to that of the one it follows and one (0x71e3a5 to 0x71e3aa) */
    int unknown54;
    u8 unknown58[0x8];
    /* +0x60: "BhvNode", the graph its states are found in (FUN_004c0160) */
    Ref00503fb0<AnimationGraph> graph; /* derived name */
    u8 unknown68[0x20];                /* +0x68: "BhvNode", not traced */
    Name userdata;                     /* +0x88 */
    u8 unknown8c[0xc];
    /* +0x98: the transforms of its joints, the entry of a node that of its index: FUN_00719c40 reads
     * an entry's rotation and position (0x71ecf1 to 0x71ed2b); tested by FUN_007204d0 (0x720841) */
    const Transforms00beee10 *unknown98;
    /* +0xa0: a pose: FUN_00719c40 keeps its address (0x719ec6), hands it to the ragdoll's driver
     * and constraint controller (0x71a9ce, 0x71af89) and copies its first table into the
     * character's own (0x71b098 to 0x71b246: its count, parents, entries38, marks and first
     * read there) */
    Object016b7e70 unknowna0;
    u8 unknownf8[0x48];
    /* +0x140, +0x150: read by FUN_007204d0 into the character's "posDeltaOs" and "rotDeltaOs"
     * (0x72460c to 0x724625) */
    Float4A posDeltaOs;    /* derived name */
    Quaternion rotDeltaOs; /* derived name */
    /* +0x160, +0x170: the step's move and turn, set by FUN_007204d0 (0x724576 to 0x72458d) */
    Float4A posDelta;    /* derived name */
    Quaternion rotDelta; /* derived name */
    /* +0x180: the heap FUN_00be8770 takes its block of transforms from */
    Owner05943280 *heap; /* derived name */
    u8 unknown188[0x2880];
    /* +0x2a08: the records made for its clips' keys (FUN_00be3040) */
    Map00be3040 records;                                   /* derived name */
    u8 unknownrest[0x3aa0 - 0x2a08 - sizeof(Map00be3040)]; /* to the registered size: not traced */
};

static_assert(sizeof(AnimationExt) == 0x3aa0 && __builtin_offsetof(AnimationExt, graph) == 0x60 &&
                  __builtin_offsetof(AnimationExt, records) == 0x2a08,
              "AnimationExt's registered size");

/* derived name: what CharacterAnimationExt holds at +0x4a28, its class not traced */
struct Object011309eb {
    float time;     /* +0x0: derived name: divided by the clip's length (0x2dc743 to 0x2dc74f) */
    float unknown4; /* +0x4 (0x11309fb) */
};

struct CharacterAnimationExt : AnimationExt {
    u8 unknown3aa0[0xd38]; /* not traced */
    /* +0x47d8: the named parts (animation states) played, the last the
     * one playing (FUN_00502410, FUN_0050a0e0 read its name) */
    Array05943280<Object016b9108 *> parts; /* derived name */
    /* +0x47f0: an array whose first is tested ahead of the first part (FUN_01035ba0, 0x1037c16 to
     * 0x1037c30) */
    Array05943280<Object016b9108 *> unknown47f0;
    u8 unknown4808[0x30];
    /* +0x4838: the base layer's states, the first the one playing
     * (FUN_002dbfe0 reads its name) */
    Array05943280<Object016b9108 *> baseParts; /* derived name */
    u8 unknown4850[0x1d0];
    Ref00503fb0<CustomAnimationClip> customAnimationClip; /* +0x4a20: "CustomAnimationClip" */
    Object011309eb *unknown4a28;                          /* +0x4a28 (0x11309eb) */
    u8 unknown4a30[0xf0];
    /* +0x4b20: the names FUN_00719c40 hands to the controller's "ProxyCommands" each step (the
     * block at +0x4b20 read by fours, the count at +0x4b28 read again each turn: 0x71c011 to
     * 0x71c044). The element type is INFERRED from FUN_01344a20's argument
     * (Array05943280<Name>::add); the array's layer was not read (the constructor's bytes) */
    Array05943280<Name> proxyCommands; /* derived name */
    u8 unknown4b38[0x288];
    /* +0x4dc0: the markers the clips posted (the count at +0x4dc8, FUN_00719c40 0x71b759). The
     * element type is INFERRED: the registered AnimationMarker, by the names FUN_00719c40 reads
     * at +0x34 and +0x38 of each (0x71b77c, 0x71b789) */
    Array01343a80<Ref00503fb0<Object016b7c98>> markers; /* derived name */
    u8 unknown4dd8[0x28];
    int isSoundMarkerOff; /* +0x4e00: set while the focus is over 30 away (FUN_00502410) */
    u8 unknown4e04[0x3c]; /* from +0x4e0c the registered scalars, not traced */
};

static_assert(sizeof(CharacterAnimationExt) == 0x4e40 &&
                  __builtin_offsetof(CharacterAnimationExt, parts) == 0x47d8 &&
                  __builtin_offsetof(CharacterAnimationExt, baseParts) == 0x4838 &&
                  __builtin_offsetof(CharacterAnimationExt, customAnimationClip) == 0x4a20 &&
                  __builtin_offsetof(CharacterAnimationExt, proxyCommands) == 0x4b20 &&
                  __builtin_offsetof(CharacterAnimationExt, isSoundMarkerOff) == 0x4e00,
              "CharacterAnimationExt's registered layout");

#endif
