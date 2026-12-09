/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* the four keys of the result */
extern const char D_15a58ea[4];
extern const char D_15a595a[8];
extern const char D_15a58ee[7];
extern const char D_1568556[10];

/* derived name: table[key] = number, the key a string of known length */
static inline void setNumberField(lua_State *state, const char *key, size_t length, float number)
{
    FUN_013aacc0(state, key, length);
    pushNumber(state, number);
    setTable(state);
}

/* derived name: table[key] = vector, the key a string of known length */
static inline void setVectorField(lua_State *state, const char *key, size_t length,
                                  const Float4A *vector)
{
    FUN_013aacc0(state, key, length);
    FUN_00c8aa70(state, vector);
    setTable(state);
}

/* derived names: a script C function (its name not traced): for an Ai2Ext
 * (first argument), its navigation mesh (+0x118) is asked along the segment
 * between the second and the third arguments (a kind-2 request, 0.2 at
 * +0x54); a table is pushed with "hit" (0 only when nothing was found and
 * both +0x70 and +0x90 are set), "hitTime", "hitPos" (the point at that time
 * along the segment, the start when nothing was found) and "hitNormal".
 * Returns 1, or 0 without an Ai2Ext. */
// NONMATCHING: 1120 bytes for 1093 in a mini with func_00503fb0.cpp (4 compiles, rounds 1633B and
// 1639B). The two vectors are copied as plain floats before the request (`const Float4Data`): their
// halves are loaded once into registers and the request's lanes stored from them with `shr`, as the
// base. Left: the "hit" value is computed (and spilled) before its key is pushed, where the base
// reads the request's words after FUN_013aacc0 returns; the halves' registers and spill slots
// (frame 0x178 for 0x168) and the lerp's reads follow from it
int FUN_003e5440(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b2930 *ai = static_cast<Object016b2930 *>(object);
    Float4A from(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A to(0.0f, 0.0f, 0.0f, 0.0f);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &from);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &to);
    const Float4Data start = from;
    const Float4Data end = to;
    Object016c7368 request(start, end);
    request.unknown54 = 0.2f;
    FUN_00912740(ai->navmesh.get(), &request);
    FUN_00d91880(state, 0, 0);
    const bool hit = request.found || !request.unknown70 || !request.unknown90;
    setNumberField(state, D_15a58ea, 3, hit ? 1.0f : 0.0f);
    setNumberField(state, D_15a595a, 7, request.hitTime);
    const Float4A position = request.found
                                 ? Float4A(start.x + (end.x - start.x) * request.hitTime,
                                           start.y + (end.y - start.y) * request.hitTime,
                                           start.z + (end.z - start.z) * request.hitTime, start.w)
                                 : Float4A(start);
    setVectorField(state, D_15a58ee, 6, &position);
    setVectorField(state, D_1568556, 9, &request.hitNormal);
    return 1;
}
