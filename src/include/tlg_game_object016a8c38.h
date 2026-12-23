/* src/include/tlg_game_object016a8c38.h: the class whose vtable is at 0x16a8c38
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8C38_H
#define TLG_GAME_OBJECT016A8C38_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_part0134af20.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16a8c38
 * (config/vtables.derived.base.txt, stored by FUN_003720d0 FUN_00372a40), derived from
 * Object016b9108: its slots 2 to 4 are the base's. It is the type registered
 * as "CondorAi2AssumedGaze" (0x6a0 bytes, the record D_57d0140, FUN_002370b0
 * at 0x262fd9); the fields' names are the registration's. Its constructor
 * FUN_003720d0 clears the fields, makes the five gaze objects through
 * FUN_00cbc5a0 (the records D_57d0598, D_57d06e0, D_57d0450, D_57d0828,
 * D_57d0970, registered under the five references' names) and calls
 * FUN_003726a0. The creator FUN_00371f70 allocates 0x6a0 bytes (`mov edi,
 * 0x6a0` before operator new). */
class Object016a8c38 : public Object016b9108 /* derived name */
{
  public:
    Object016a8c38(const Name &name); /* FUN_003720d0, its row named after it (D15) */
    virtual ~Object016a8c38();

  private:
    int active;     /* +0x24 */
    int prevActive; /* +0x28 */
    u8 unknown2c[0x4];
    Float4 gazePos;                                            /* +0x30 */
    Float4 prevGazePos;                                        /* +0x40 */
    int isOverwrite;                                           /* +0x50 */
    Ref00503fb0<Object016b9108> CondorAi2AssumedGaze_Jump;     /* +0x58 */
    Ref00503fb0<Object016b9108> CondorAi2AssumedGaze_Narrow;   /* +0x60 */
    Ref00503fb0<Object016b9108> CondorAi2AssumedGaze_Forward;  /* +0x68 */
    Ref00503fb0<Object016b9108> CondorAi2AssumedGaze_SpEdge;   /* +0x70 */
    Ref00503fb0<Object016b9108> CondorAi2DestinationGazePoint; /* +0x78 */
    u32 playingAnimFlags;                                      /* +0x80 */
    float moveElapsedTime;                                     /* +0x84 */
    int gazeNeckSideId;                                        /* +0x88 */
    float activeElapsedTime;                                   /* +0x8c */
    float inactiveElapsedTime;                                 /* +0x90 */
    /* +0x98: an array of vectors, its block released by the destructor
     * (`mov rax, [rbx+0x98]; ... cmp ecx, 0xa`), its int at +0xac cleared */
    Array002e2940<Float4A> pathFrontLinePath;
    float viewRayHitElapsedTime;    /* +0xb0 */
    float ceilingRayHitElapsedTime; /* +0xb4 */
    /* +0xc0 to +0x380 and +0x3e0 to +0x6a0: eight members of 0xb0 bytes
     * (FUN_013455b0 for each), not in the registration; the destructor
     * releases the reference at +0x98 of each */
    Member013455b0 unknownc0;          /* +0xc0 */
    Member013455b0 unknown170;         /* +0x170 */
    Member013455b0 unknown220;         /* +0x220 */
    Member013455b0 unknown2d0;         /* +0x2d0 */
    float jumpFinishedElapsedTime;     /* +0x380 */
    float bhvPathStabilityElapsedTime; /* +0x384 */
    u8 unknown388[0x8];
    Float4 prevBhvPathFrontPos;          /* +0x390 */
    Float4 prevBhvPathFrontDir;          /* +0x3a0: the unit's VECTOR_Z */
    Float4 prevInterestPos;              /* +0x3b0 */
    float param_ceilingRayYOffset;       /* +0x3c0 */
    float param_ceilingRayLength;        /* +0x3c4 */
    float param_ceilingRayStartDistance; /* +0x3c8 */
    float param_ceilingRayEndDistance;   /* +0x3cc */
    Name debug_gazeTypeStr;              /* +0x3d0 */
    Member013455b0 unknown3e0;           /* +0x3e0 */
    Member013455b0 unknown490;           /* +0x490 */
    Member013455b0 unknown540;           /* +0x540 */
    Member013455b0 unknown5f0;           /* +0x5f0 */
};

/* derived name: the gaze put back; called by the constructor (0x372668) and
 * FUN_00301810 (0x3018ba); its body is not written */
void FUN_003726a0(Object016a8c38 *gaze);

#endif
