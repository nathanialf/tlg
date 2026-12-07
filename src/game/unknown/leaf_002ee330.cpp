/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the 0x60-byte entries FUN_002e9ef0 scores (an array of
 * them, `lea rax, [rax+rax*2]; shl rax, 5`), as FUN_002ee330 reads them */
struct Holder002ee330 { /* derived name */
    u8 unknown0[0x90];
    int unknown90; /* +0x90 */
};

struct Candidate002ee330 { /* derived name */
    float base;            /* +0x0 */
    int ahead;             /* +0x4: 0 costs 30 */
    int raised;            /* +0x8 */
    int reachable;         /* +0xc */
    float level;           /* +0x10 */
    float height;          /* +0x14 */
    float reach;           /* +0x18 */
    u8 unknown1c[0x4];
    Float4 position;  /* +0x20 */
    Float4 direction; /* +0x30 */
    int unknown40;    /* +0x40 */
    u8 unknown44[0x4];
    Holder002ee330 *holder; /* +0x48 */
    u8 unknown50[0x4];
    int unknown54;   /* +0x54 */
    int unknown58;   /* +0x58: cleared when out of reach */
    float unknown5c; /* +0x5c */
};

/* derived names: the query FUN_002e9ef0 keeps on its stack (rbp-0x3d0) */
struct Query002ee330 { /* derived name */
    float depth;       /* +0x0 */
    float step;        /* +0x4 */
    float level;       /* +0x8 */
    float angle;       /* +0xc: the cone's width in degrees */
    float limit;       /* +0x10 */
    float height;      /* +0x14 */
    int facing;        /* +0x18 */
    u8 unknown1c[0x4];
    Float4 position;  /* +0x20 */
    Float4 direction; /* +0x30 */
    int unknown40;    /* +0x40 */
    int unknown44;    /* +0x44 */
    int unknown48;    /* +0x48 */
};

/* derived name: a value kept to [low, high] */
static inline float clamp002ee330(float value, float low, float high)
{
    if (value > high)
        return high;
    if (value < low)
        return low;
    return value;
}

/* derived name: the score of a candidate for the query (FUN_002e9ef0 keeps
 * the best): the candidate's own value, costs for its height against the
 * query's, for facing away and for lying outside the query's cone */
// NONMATCHING: 35/163, 700 bytes for 732 (2 compiles; the raised test outermost gives the base's
// first blocks). Left: (a) the base loads the query's height at the top (`vmovss xmm1, [rbx+0x14]`
// after the raised flag's load), here in the height block; (b) the facing dot's sum rewritten
// (x+z)+y before its folded compare where the base keeps (y+x)+z (cookbook 3265); (c) the bonus'
// selects scheduled after the 6-test; (d) the cone's clamp folded to one select/min (the base keeps
// `ja`/`jae` branches, FUN_002ee610's open residual) and the squared distance summed z first
float FUN_002ee330(Candidate002ee330 *candidate, const Query002ee330 *query) /* derived name */
{
    float score =
        query->unknown40 && query->unknown44 && candidate->reachable ? 0.0f : candidate->base;
    if (!candidate->ahead)
        score -= 30.0f;
    float cost = 0.0f;
    if (candidate->raised) {
        if (!candidate->reachable) {
            cost = 15.0f;
        } else {
            if (candidate->level < query->level)
                cost = candidate->holder->unknown90 ? -3.0f : 1.0f;
            if (query->facing) {
                float dot = candidate->direction.x * query->direction.x +
                            candidate->direction.y * query->direction.y +
                            candidate->direction.z * query->direction.z;
                if (dot < 0.35f)
                    dot += query->unknown48 ? -2.0f : -1.0f;
                cost += dot * -4.0f;
            }
        }
    }
    if (candidate->reachable) {
        float top = query->height;
        if (candidate->raised)
            top += 1.0f;
        const float rise = candidate->height - top;
        const float below = rise - query->step;
        if (below < 0.0f) {
            const float penalty = below * -2.0f;
            cost += penalty > 2.0f ? penalty : 2.0f;
        }
        const float middle = rise + (query->step + query->depth) * -0.5f;
        if (middle < 0.0f) {
            const float penalty = middle * -2.0f;
            cost += penalty > 4.0f ? penalty : 4.0f;
        }
    }
    if (query->step < query->limit && query->step + candidate->reach < query->limit)
        candidate->unknown58 = 0;
    float bonus = candidate->unknown54 ? 6.0f : 0.0f;
    float total = cost;
    if (candidate->unknown40)
        total += 5.0f;
    if (!(cost <= 2.0f))
        bonus = 0.0f;
    if (score >= 6.0f)
        total += candidate->unknown5c < 3.0f ? candidate->unknown5c : 3.0f;
    if (!(score > 1.0f))
        bonus = 0.0f;
    float dx = candidate->position.x - query->position.x;
    float dz = candidate->position.z - query->position.z;
    const float lengthSquared = dx * dx + dz * dz;
    const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    dx = scale * dx;
    dz = scale * dz;
    const float cosine =
        clamp002ee330(dx * candidate->direction.x + dz * candidate->direction.z, -1.0f, 1.0f);
    const float angle = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.29578f;
    const float facing = query->angle * 0.5f < angle ? -15.0f : -total;
    return bonus + score + facing;
}
