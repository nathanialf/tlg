/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_condorpavariableext.h"
#include "tlg_game_direction.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_math.h"

void FUN_00c8c990(ArgumentReader00c8c290 *reader, long *value); /* derived name */

static inline float dot(const Float4A &a, const Float4A &b) /* derived name */
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

/* the script C function "CondorCheckWallInflSpace" (FUN_002212a0 registers
 * it, lea at 0x222d3a): for a condor (first argument) with a node, whether a
 * wall leaves it space. With 1 for the second argument the way ahead is
 * asked about, for the side in the third (any with a negative one), over the
 * length in the fourth (the generator's "frontFullLen" without one): returns
 * 0 and the distance at the first step where a wall is on that side, or 1
 * and 0. Else returns 0 when the wall kept by the path generator stands on
 * the side the neck is turned to, ahead of the condor and at a distance on
 * the ground between the generator's "totalFrontLen" and twice its
 * "cutFrontLen", else 1. */
// NONMATCHING: 1281 bytes, 280/290, registers alone, in a mini of 417 units (round 2446S, run r1): the component's
// walk holds its answer in rax and the count in ecx in the base (0x3d6278 to 0x3d62c4), the other way round here: the
// two live ranges have the same size here, where the answer's is the longer one in the base.
// Round 2998D (r876, a list of 125 units): componentInLine() gives the same 280 of 290.
int FUN_003d6020(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    if (!condor->node)
        return 0;
    long mode = 0; /* derived name */
    if (count >= 2) {
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8d080(&second, &mode);
    }
    const Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    if (mode == 1) {
        long side = 0;
        ArgumentReader00c8c290 third(state, 2);
        FUN_00c8c990(&third, &side);
        float length = holder->frontFullLen;
        if (count >= 4) {
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d380(&fourth, &length);
        }
        int steps = (int)(length / holder->wallInflSmplIntv) + 1;
        if ((int)holder->wallInflSpaces.size() <= steps)
            steps = holder->wallInflSpaces.size();
        float space = 1.0f;
        float distance = 0.0f;
        for (int i = 0; i < steps; ++i) {
            const WallInflSpace003d6020 &wall = holder->wallInflSpaces.at(i);
            /* each arm of the test has a loop of its own in the base
             * (0x3d6460, 0x3d6480) */
            if ((int)side >= 0 ? (wall.sides & (1 << (int)side)) != 0 : wall.sides != 0) {
                space = 0.0f;
                distance = wall.distances[(int)side];
                break;
            }
        }
        pushNumber(state, space);
        pushNumber(state, distance);
        return 2;
    }
    float space = 1.0f;
    const CondorPaVariableExt *variables =
        static_cast<CondorPaVariableExt *>(condor->node->component(D_57db6d8));
    if (variables && holder->hasWallInflSpace) {
        int side = -1; /* none */
        if (variables->GazeNeckSide == -1)
            side = 0;
        else if (variables->GazeNeckSide == 1)
            side = 1;
        if (holder->wallInflSpace.isOnSide(side)) {
            const Object016ab1d8 *path = condor->held120.get();
            /* made ahead of the test: inferred from the order of the product's
             * sum (0x3d638c, 0x3d6390), which asks for a longer chain beside
             * it, and from y's register (0x3d633e: z's difference is made
             * before y is read) */
            const float x = holder->wallInflSpace.position.x - path->BasePos.x;
            const float z = holder->wallInflSpace.position.z - path->BasePos.z;
            const float distance = sqrtf(x * x + z * z);
            if (dot(holder->wallInflSpace.position - path->BasePos, holder->wallInflSpace.normal) >
                    0.0f &&
                distance > holder->totalFrontLen && distance < holder->cutFrontLen * 2.0f)
                space = 0.0f;
        }
    }
    pushNumber(state, space);
    return 1;
}
