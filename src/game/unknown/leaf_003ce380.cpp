/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_hks_gettop.h"

/* derived name: reads the reader's argument as a list of vectors into the
 * array (leaf_003e3570.cpp) */
void FUN_0134be00(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Float4A> *out,
                  int index, int unknown14, int unknown18);

/* the script C function "CondorBuildFreemovePathFromLinePath" (FUN_002212a0
 * registers it, 0x222db7): for a condor (first argument) and a path
 * (second): with three arguments or more the path is built from the line of
 * points the third holds, up to the length the fourth gives; with fewer from
 * the path generator's own line and length. Pushes what the build gives;
 * returns 1, or 0 without a condor or a path. The generator is read through
 * a copy of the condor's reference to it, dropped at once (FUN_0031de50's
 * form). */
// NONMATCHING: 259/267, 1272 bytes against 1266, in a mini with argumentreader00c8c290.cpp,
// func_00503fb0.cpp, func_00c14bc0.cpp, leaf_0139e0d0.cpp, leaf_00ebf3f0.cpp and
// hksi_lua_gettop.cpp (rounds 1745E and 1747E). Left: the two null pointers of the first arm's
// call without the flag: the base has `xor edx, edx; xor ecx, ecx` (0x3ce797), this build
// `mov edx, 0; mov ecx, 0`; the second arm's two are `xor` in both. Measured in round 1747E (the
// mini's machine dumps): before allocation the block is `MOV32r0; SUBREG_TO_REG; LEA <points>;
// RDI = COPY; RSI = COPY; RDX = COPY zero; RCX = COPY zero`: the coalescer rematerialises the zero
// at the RDX copy, and X86InstrInfo::reMaterialize keeps `xor` only when isSafeToClobberEFLAGS
// finds a dead flags definition within FOUR instructions back: here MOV32r0 is the fifth (the
// frame address of the points stands between; the second arm's line is an `add` before the call
// sequence, so its zero is the fourth). The base's block therefore has no instruction of its own
// for the points' address between the zero and the copies: the address reaches the call in a
// register made in an earlier block (not a cast of the local: CodeGenPrepare sinks a cast into
// the call's block) or is formed before the zero. The source form that gives that is not found.
// Everything else is the base's: the count read first (r13), the two objects declared between the
// count and the reader (their zero stores stand between the reader's +0x14 and +0x18 stores,
// 0x3ce3cb), the points' array with the lock word emptied with room for 16 (clear(16) in line),
// and both arms written out: the base forms the generator's own line in each of the second arm's
// two paths (`add r15, 0x4f8` twice, 0x3ce632 and 0x3ce663), where one inline function taking the
// line forms it once before the flag's test (137/267).
int FUN_003ce380(lua_State *state) /* derived name */
{
    const int count = hksi_lua_gettop(state);
    Object016b9108 *object = 0;
    Object016b9108 *second = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    ArgumentReader00c8c290 secondReader(state, 1);
    FUN_00c8c290(&secondReader, &second);
    if (!second || !second->isKindOf(D_57dad78))
        return 0;
    Object016ab1d8 *path = static_cast<Object016ab1d8 *>(second);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    int built;
    if (count >= 3) {
        Array01343a80<Float4A> points;
        points.clear(16);
        ArgumentReader00c8c290 third(state, 2, 2, 2);
        FUN_0134be00(&third, state, &points, third.index, third.unknown14, third.unknown18);
        float length = 0.0f;
        ArgumentReader00c8c290 fourth(state, 3);
        FUN_00c8d380(&fourth, &length);
        float front = holder->curAnimZProgress * 2.0f;
        if (holder->cutFrontLen > front)
            front = holder->cutFrontLen;
        if (!(front < length))
            front = length;
        if (holder->flags & 0x80) {
            holder->array3ad0.removeAll();
            holder->unknown3ae8 = -1;
            built = FUN_00ab2fb0(&points, path, &holder->array3ad0, &holder->unknown3ae8, front,
                                 holder->cutFrontLen, holder->totalBackLen, path->Interval);
        } else {
            built = FUN_00ab2fb0(&points, path, 0, 0, front, holder->cutFrontLen,
                                 holder->totalBackLen, path->Interval);
        }
    } else {
        float front = holder->curAnimZProgress * 2.0f;
        if (holder->cutFrontLen > front)
            front = holder->cutFrontLen;
        if (!(front < holder->unknown454))
            front = holder->unknown454;
        if (holder->flags & 0x80) {
            holder->array3ad0.removeAll();
            holder->unknown3ae8 = -1;
            built = FUN_00ab2fb0(&holder->line4f8, path, &holder->array3ad0, &holder->unknown3ae8,
                                 front, holder->cutFrontLen, holder->totalBackLen, path->Interval);
        } else {
            built = FUN_00ab2fb0(&holder->line4f8, path, 0, 0, front, holder->cutFrontLen,
                                 holder->totalBackLen, path->Interval);
        }
    }
    pushInteger(state, built);
    return 1;
}
