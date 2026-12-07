/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_condor0031e070.h"
#include "tlg_game_object016a8430.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived names: one point of the holder's path, 0x30 bytes: the float at
 * +0x24 is what a free space reports */
struct PathPoint003c6b30 {     /* derived name */
    u8 unknown0[0x24];         /* not traced */
    float unknown24;           /* +0x24 */
    u8 unknown28[0x30 - 0x28]; /* not traced */
};

/* derived names: one space checked on the path, 0xb0 bytes: its value at
 * +0x0, free from 0 up to 1 */
struct Space003c6b30 {       /* derived name */
    float value;             /* +0x0 */
    u8 unknown4[0xb0 - 0x4]; /* not traced */
};

/* derived names: the condor's holder (tlg_game_object016a8430.h) as far as
 * its check of space on the path: the points at +0x888, the spaces from
 * +0x8d0, a row of `spacesPerPoint` for each point, and that count at
 * +0x34a4 */
struct Holder003c6b30 : Holder00301740 {           /* derived name */
    u8 unknown648[0x888 - sizeof(Holder00301740)]; /* not traced */
    Array05943280<PathPoint003c6b30> points;       /* +0x888 */
    u8 unknown8a0[0x8d0 - 0x8a0];                  /* not traced */
    Space003c6b30 spaces[63];                      /* +0x8d0 */
    u8 unknown3420[0x34a4 - 0x3420];               /* not traced */
    unsigned spacesPerPoint;                       /* +0x34a4 */
};

/* the three keys of the result */
extern const char D_1596eb0[7];
extern const char D_15a58ea[4];
extern const char D_15680ed[11];

/* derived name: table[key] = number, the key a string of known length */
static inline void setNumberField(lua_State *state, const char *key, size_t length, float number)
{
    FUN_013aacc0(state, key, length);
    pushNumber(state, number);
    setTable(state);
}

/* the script C function "CondorRecieveSpaceCheckOnPath" (FUN_002212a0
 * registers it): for a condor (first argument), the holder's spaces are
 * looked through point by point for the first whose value is from 0 up to
 * but not 1; a table is pushed with 1 under the first key, whether one was
 * found under the second and its point's float at +0x24 (0 when none) under
 * the third. Returns 1, or 0 without a condor. The holder is read through a
 * copy of the condor's reference to it, dropped at once (FUN_0031de50's
 * form). */
// NONMATCHING: mini (with func_00503fb0.cpp and func_00c14bc0.cpp) 32/182, 716 bytes against 720,
// one compile. Left: the base keeps the null holder's path (`test r14, r14; je` before the copy's
// raise, the holder a phi of 0 and r14 whose loads stay); here SimplifyCFG drops it as a load from
// null (passingValueIsAlwaysUndefined looks at the phi's first use only); the point's float is
// carried in r14d (an i32 across the three pushes, no spill) where this build spills an xmm; the
// spaces' base folded into each load (`[rax+rbx+0x8d0]`) where this build forms it before the loop.
// Next lead: how the base's value of +0x24 reaches the push as an integer (its type or its copy).
int FUN_003c6b30(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Condor0031e070 *condor = static_cast<Condor0031e070 *>(object);
    Holder003c6b30 *holder =
        static_cast<Holder003c6b30 *>(Ref00503fb0<Holder00301740>(condor->holder6d0).get());
    int found = 0;
    float free = 0.0f; /* derived name */
    const int count = holder->points.size();
    for (int i = 0; i < count; ++i) {
        for (unsigned j = 0; j < holder->spacesPerPoint; ++j) {
            const float value = holder->spaces[i * holder->spacesPerPoint + j].value;
            if (value < 0.0f || value >= 1.0f)
                continue;
            found = 1;
            free = holder->points[i].unknown24;
            i = count;
            break;
        }
    }
    FUN_00d91880(state, 0, 0);
    setNumberField(state, D_1596eb0, 6, 1.0f);
    setNumberField(state, D_15a58ea, 3, found);
    setNumberField(state, D_15680ed, 10, free);
    return 1;
}
