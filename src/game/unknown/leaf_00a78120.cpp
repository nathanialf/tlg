/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* the two keys of the result */
extern const char D_15a58ea[4];
extern const char D_15a58ee[7];

/* derived names: a script C function of Ai2Ext (its name not traced): for
 * an Ai2Ext (first argument) with a navigation mesh, the mesh is asked along
 * the segment between the second and the third arguments (a kind-2
 * request); a table is pushed with "hit" (0 only when nothing was found and
 * both +0x70 and +0x90 are set) and "hitPos" (the point at the answer's time
 * along the segment, zero when nothing was found); while debugDisp's bit 1
 * is set the segment's end, the answer and the point are kept for the
 * display. Returns 1, or 0 without an Ai2Ext or a mesh. */
// NONMATCHING: 1326 bytes for 1310, 66/266 by position, in a mini with func_00503fb0.cpp (round 1778D, 2
// compiles and one diagnostic). The base takes each vector's x and z from the 64-bit halves loaded for the
// request before FUN_00912740 (`vmovd xmm0, r14d`) and reads y and w from the vectors again after the calls
// (`vmovss xmm5, [rbp-0x15c]`): the link knows FUN_00c8edb0 does not keep its vector's address, so the
// same-address loads are forwarded across the calls and the others are not. FUN_00c8edb0 (5230 bytes) has
// no unit: here the vectors are taken as captured and all four lanes are read again. Diagnostic (a throwaway
// body for FUN_00c8edb0 that only stores through the vector, not kept): 1313 bytes, 78 differing of 265,
// the lanes as the base. Left under it: the base computes y and z of the point as one two-lane vector
// (`vinsertps`, `vsubps`, `vmulps`, `vaddps`, stored after the join) with x and w stored in each arm, and
// keeps the point's lanes in registers for the kept segment (FUN_00c8aa70's body in the link: its unit was
// not in the mini); the halves' load order (from's two, then to's high, then to's low spilled at -0x178).
// Blocker: FUN_00c8edb0's unit (also FUN_003e5440, FUN_003e6030, FUN_003e64f0, the same reads).
int FUN_00a78120(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b2930 *ai = static_cast<Object016b2930 *>(object);
    if (!ai->navmesh.get())
        return 0;
    Float4A from;
    Float4A to;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &from);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &to);
    FUN_00d91880(state, 0, 0);
    const Float4Data start = from;
    const Float4Data end = to;
    Object016c7368 request(start, end);
    FUN_00912740(ai->navmesh.get(), &request);
    FUN_013aacc0(state, D_15a58ea, 3);
    pushNumber(state, request.found || !request.unknown70 || !request.unknown90 ? 1.0f : 0.0f);
    setTable(state);
    const Float4A position = request.found
                                 ? Float4A(from.x + (to.x - from.x) * request.hitTime,
                                           from.y + (to.y - from.y) * request.hitTime,
                                           from.z + (to.z - from.z) * request.hitTime, from.w)
                                 : Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_013aacc0(state, D_15a58ee, 6);
    FUN_00c8aa70(state, &position);
    setTable(state);
    if (ai->debugDisp & 2) {
        DebugSegment00a78120 segment;
        segment.end = to;
        segment.found = request.found;
        segment.position = position;
        ai->debugSegments.pushOwned(segment);
    }
    return 1;
}
