/* src/include/tlg_game_object016b2388.h: the class whose vtable is at
 * 0x16b2388 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B2388_H
#define TLG_GAME_OBJECT016B2388_H

#include <stdlib.h>

#include "tlg_game_array01343a80.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"

class Object016a8430;  /* tlg_game_object016a8430.h */
struct Holder00301740; /* tlg_game_object016a8430.h */
struct Query003c8210;  /* tlg_game_query003c8210.h */

struct lua_State;
class Object016b2930; /* tlg_game_object016b2930.h: "Ai2Ext" */

/* derived names: the class whose vtable is at 0x16b2388
 * (config/vtables.derived.base.txt, stored by FUN_00a773b0 FUN_00a77570): the
 * type FUN_00a74150 registers as "Ai2ApproachData" (FUN_00cbb0e0 at
 * 0xa77207, the size 0x140, the type at D_5828c68), whose field records name
 * its fields (the names in quotes below; kinds: regs.py), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields from +0x24
 * are traced where its constructor FUN_00a773b0 sets them and its destructor
 * FUN_00a77570 tears them down (the Names at +0x9c, +0x98, +0x94, the arrays
 * at +0x128, +0x110). 0x140 bytes. */
class Object016b2388 : public Object016b9108 /* derived name */
{
  public:
    Object016b2388(const Name &name); /* FUN_00a773b0 */
    virtual ~Object016b2388();

    /* the approach data FUN_00a7a570 ("Ai2CopyApproachData") copies from
     * another object of the class: the values from +0x70 (not +0x88) first,
     * then the four rows from +0x30 */
    /* FUN_00a77750 (leaf_00a77570.cpp; called by FUN_00301ea0) */
    Object016b2388 &operator=(const Object016b2388 &other);

    void copyApproach(const Object016b2388 &other) /* derived name */
    {
        radius = other.radius;
        minRadius = other.minRadius;
        maxRadius = other.maxRadius;
        centerAngle = other.centerAngle;
        outMinRadius = other.outMinRadius;
        outMaxRadius = other.outMaxRadius;
        reachedAngle = other.reachedAngle;
        partitionNum = other.partitionNum;
        destination = other.destination;
        destinationDir = other.destinationDir;
        pos = other.pos;
        dir = other.dir;
    }

    /* the script function "Ai2ResetApproachData"'s body (leaf_00a7a0b0.cpp) */
    friend int FUN_00a7a0b0(lua_State *state);
    /* the constructor of "Ai2Ext" (func_00a8b610.cpp) names the two names
     * of the one it makes "debug" */
    friend class Object016b2930;
    /* FUN_00a7c0c0 reads the centre angle, the direction and the local directions */
    friend class Object016b2430;
    /* the rest of a path to the ring reads the radii, the angle and the two action names */
    friend void FUN_003c8210(Holder00301740 *generator, Object016a8430 *condor,
                             Query003c8210 *query);

  private:
    u8 unknown24[0xc];
    /* +0x30 to +0x93: four vectors, eight floats and a count, cleared
     * together by the constructor (its stores of zero made one memset,
     * `vmovups ymm` at +0x70, +0x50, +0x30 and `mov dword [+0x90], 0`) */
  public:
    /* read by the script function at 0xa78640 (leaf_00a78640.cpp) */
    Float4A destination;    /* +0x30 */
    Float4A destinationDir; /* +0x40 */
    Float4A pos;            /* +0x50 */

  private:
    Float4A dir;           /* +0x60 */
    float radius;          /* +0x70 */
    float minRadius;       /* +0x74 */
    float maxRadius;       /* +0x78 */
    float centerAngle;     /* +0x7c */
    float outMinRadius;    /* +0x80 */
    float outMaxRadius;    /* +0x84 */
    float outCenterAngle;  /* +0x88: not copied by copyApproach */
    float reachedAngle;    /* +0x8c */
    unsigned partitionNum; /* +0x90 */
    Name name94; /* +0x94: "name"; released by the destructor (`mov eax, [rbx+0x94]; shl 5`) */
    Name
        name98; /* +0x98: "intrActName"; released by the destructor (`mov eax, [rbx+0x98]; shl 5`) */
    Name name9c; /* +0x9c: "spActName"; released by the destructor (`mov eax, [rbx+0x9c]; shl 5`) */
    int isProxy; /* +0xa0: "isProxy"; zero from the constructor */
    int isOnNavmesh;     /* +0xa4: "isOnNavmesh"; zero from the constructor */
    int isUnsafe;        /* +0xa8: "isUnsafe"; zero from the constructor */
    int isRelay;         /* +0xac: "isRelay"; zero from the constructor */
    int isOverwrite;     /* +0xb0: "isOverwrite"; zero from the constructor */
    int isProxyOff;      /* +0xb4: "isProxyOff"; zero from the constructor */
    int isPredictProxy;  /* +0xb8: "isPredictProxy"; zero from the constructor */
    int isDetour;        /* +0xbc: "isDetour"; zero from the constructor */
    int isExtBodyLength; /* +0xc0: "isExtBodyLength"; zero from the constructor */
    u8 unknownc4[0xc];
    Float4A spRelayGoal; /* +0xd0: "spRelayGoal"; zero from the constructor (one aligned store) */
    float guideRadius;   /* +0xe0: zero from the constructor */
    u8 unknowne4[0xc];
    /* +0xf0 and +0x100: zero from the constructor; each copied whole by
     * operator= (`vmovaps` at 0xa7799f and 0xa779b0) */
    Float4A guideCirclePos;
    Float4A guideTangentPos;
    /* +0x110: an array of vectors (operator='s block
     * asked with alignment 16 and the byte count `shl r15d, 4`), which need
     * no destructor, with its lock (the word at +0x124): the destructor
     * releases only its block (`mov rax, [rbx+0x110]; ... cmp ecx, 0xa`) */
    Array01343a80<Vec4> localPositions;
    /* +0x128: the same kind of array (its lock at +0x13c) */
    Array01343a80<Vec4> localDirs;
};

#endif
