/* src/game/unknown/: game-region data (0x1a3e00 and up; docs/TARGETS.md) whose translation unit is not known. */
#include <float.h>

#include "tlg_game_float2.h"
#include "tlg_math.h"

/* derived names: the constants of tlg_math.h, constant-initialised. No
 * function of the executable reads them: every copy was folded at the link,
 * and no copy of them is placed. */
const Float4Data FLOAT4_POINT_MIN = {-FLT_MAX, -FLT_MAX, -FLT_MAX, 1.0f};
const Float4Data FLOAT4_POINT_MAX = {FLT_MAX, FLT_MAX, FLT_MAX, 1.0f};
const Float4Data FLOAT4_POINT_ORIGIN = {0.0f, 0.0f, 0.0f, 1.0f};
const Float4Data FLOAT4_ONE = {1.0f, 1.0f, 1.0f, 1.0f};
const float FLOAT_ONE = 1.0f;
extern const float FLOAT_ZERO;
const float FLOAT_ZERO = 0.0f;
const Float4Data FLOAT4_X = {1.0f, 0.0f, 0.0f, 0.0f};
const Float3Data FLOAT3_LIMITS_90 = {-90.0f, 90.0f, 90.0f};
/* derived name: Object016a9200's +0x30 is built from it lane by lane; the
 * link folds the copy, whose zeros merge with +0x40's after +0x50's store
 * (FUN_003e7730 at 0x3e7852) */
extern const Float4Data FLOAT4_ZERO;
const Float4Data FLOAT4_ZERO = {0.0f, 0.0f, 0.0f, 0.0f};
/* derived name: three zeros, copied float by float into the angles of
 * FUN_013989c0's draw: the values reach the link as integers, whose lowest
 * two merge (0x13989d1 stores 8 bytes at +0x0, then 4 at +0x8; three float
 * stores give 4 then 8, docs/DECISIONS-2.md D113) */
extern const Float3Data FLOAT3_ZERO;
const Float3Data FLOAT3_ZERO = {0.0f, 0.0f, 0.0f};
/* derived name: a zero vector with the 16-byte alignment, initialised by its
 * constructor (the link evaluates it and folds every copy: FUN_00afa2f0's
 * zero at +0xa0, a copy turned into a store of zero in place) */
extern const Float4A FLOAT4A_ZERO;
const Float4A FLOAT4A_ZERO(0.0f, 0.0f, 0.0f, 0.0f);
/* derived name: tlg_game_float2.h's pitch limits, folded the same way */
const Float2 FLOAT2_LIMITS_90(-90.0f, 90.0f);
extern const float FLOAT_BOUND;
const float FLOAT_BOUND = 1e9f;
