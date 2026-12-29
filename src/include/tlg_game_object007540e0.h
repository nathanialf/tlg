/* src/include/tlg_game_object007540e0.h: the part at +0x4630 of the body
 * Object00774560 holds: a path's edges and how a point stands to one of them
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT007540E0_H
#define TLG_GAME_OBJECT007540E0_H

#include <float.h>
#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object0136b4f0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what two walks from an edge answered, one each way: whether
 * each was answered, where, and the number FUN_007a5aa0 sets beside it */
struct Answers007540e0 { /* derived name */
    int hasFound[2];     /* +0x0 */
    float found[2];      /* +0x8 */
    int unknown10[2];    /* +0x10 */
};

/* derived names: what the two functions below fill: FUN_00753b90 writes +0x0
 * to +0x67 (0x753e8d to 0x7540ac), a point as it stands to an edge and to a
 * second point; FUN_007540e0 the two groups of answers; the three ints behind
 * are set by Object016ad610's slot 17 (0x793efd, 0x793f0a, 0x793f7c) */
struct Target007540e0 { /* derived name */

    void reset() /* derived name */
    {
        point = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        nearEnd = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        farEnd = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        isSet = 0;
        distance = FLT_MAX;
        wayAlong = FLT_MAX;
        distanceXZ = FLT_MAX;
        height = FLT_MAX;
        flags = 0;
        index = -1;
        object = 0;
        weight = 1.0f;
        edgeAngle = 0.0f;
        edgeLength = 0.0f;
        angle = 0.0f;
        name68.release();
        unknown6c = FLT_MAX;
        unknown70 = 0;
        unknown74 = 0;
        unknown78 = FLT_MAX;
        answers.hasFound[0] = 0;
        answers.hasFound[1] = 0;
        answers.found[0] = FLT_MAX;
        answers.found[1] = FLT_MAX;
        answers.unknown10[0] = 0;
        answers.unknown10[1] = 0;
        otherAnswers.hasFound[0] = 0;
        otherAnswers.hasFound[1] = 0;
        otherAnswers.found[0] = FLT_MAX;
        otherAnswers.found[1] = FLT_MAX;
        otherAnswers.unknown10[0] = 0;
        otherAnswers.unknown10[1] = 0;
        active = 0;
        sideFlags = 0;
        otherActive = 0;
    }

    Float4A point;                /* +0x0 */
    Float4A nearEnd;              /* +0x10: the edge's end nearer to the point */
    Float4A farEnd;               /* +0x20 */
    int isSet;                    /* +0x30: 1 (0x753ede) */
    float distance;               /* +0x34: to the second point */
    float wayAlong;               /* +0x38: the next, below 0 against the edge's direction */
    float distanceXZ;             /* +0x3c: the same on the ground */
    float height;                 /* +0x40: the point's y over the position's */
    u32 flags;                    /* +0x44: the edge's */
    int index;                    /* +0x48: the edge's */
    const Object016b9108 *object; /* +0x50: the edge's support, not counted (0x753eee) */
    float weight;                 /* +0x58: 0 at the nearer end, 1 from the reach on */
    float edgeAngle;              /* +0x5c: FUN_0075cee0's, of the edge's direction */
    float edgeLength;             /* +0x60 */
    float angle;                  /* +0x64: from ahead to the second point, 0 beside it */
    Name name68;                  /* +0x68: let go by reset() (0x794011 to 0x794046) */
    float unknown6c;              /* +0x6c: FLT_MAX from reset(), as +0x78 */
    int unknown70;                /* +0x70 */
    int unknown74;                /* +0x74 */
    float unknown78;              /* +0x78 */
    Answers007540e0 answers;      /* +0x7c: the walks with the first flags */
    Answers007540e0 otherAnswers; /* +0x94: the walks with the other flags */
    /* +0xac: 1, or whether one of the owner's first sides is active where bit 0x10 of its flags is set */
    int active;
    int sideFlags;   /* +0xb0: FUN_0136b4f0's flags of the owner's first sides */
    int otherActive; /* +0xb4: whether one of the owner's second sides is active */
};

/* derived names: the owner of the edges walked */
struct Object007540e0 { /* derived name */

    void FUN_00753b90(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                      const Float4A &point, const Float4A &turn, const Float4A &position,
                      const Float4A &d); /* derived name */
    void FUN_007540e0(Target007540e0 *target, int index, const PathPoint00b0bbf0 *edge,
                      const Float4A &point, const Float4A &turn, const Float4A &position,
                      const Float4A &d, int flags, int otherFlags); /* derived name */

    /* +0x0: what the character's step leaves of its sensorAvailableFlags (FUN_00719c40); bit 20 makes
     * Object016ad610's slot 17 ask the first sides (0x793d88) */
    int sensorFlags; /* derived name */
    u8 unknown4[0x4];
    int flags; /* +0x8: used where the caller gives none */
    u8 unknownc[0x20];
    float reach; /* +0x2c: how far from an edge's end the weight grows (0x753d82) */
    u8 unknown30[0x70];
    Array05943280<PathPoint00b0bbf0> path; /* +0xa0 */
    u8 unknownb8[0xc];
    float edgeReach; /* +0xc4: handed to FUN_007a5d90 with the path (leaf_0077ac30.cpp) */
    u8 unknownc8[0x8];
    Object0136b4f0 sidesd0; /* +0xd0 */
    u8 unknown250[0x10];
    Object0136b4f0 sides260; /* +0x260 */
    u8 unknown3e0[0x10];
    Target007540e0 target; /* +0x3f0 */
};

static_assert(sizeof(Object007540e0) == 0x4b0 && offsetof(Object007540e0, path) == 0xa0 &&
                  offsetof(Object007540e0, edgeReach) == 0xc4 &&
                  offsetof(Object007540e0, sides260) == 0x260 &&
                  offsetof(Object007540e0, target) == 0x3f0,
              "Object007540e0");
static_assert(offsetof(Target007540e0, name68) == 0x68 &&
                  offsetof(Target007540e0, answers) == 0x7c &&
                  offsetof(Target007540e0, active) == 0xac,
              "Target007540e0");

#endif
