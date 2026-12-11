/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_condorai2slidecontroller.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_request00912740.h"
#include "tlg_hks.h"

/* derived names: reads the argument of a reader as a list of floats into
 * the array (leaf_01348360.cpp) */
void FUN_013487c0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<float> *values,
                  int index, int operation, int element);

/* the script C function "CondorSlideSpaceCheck" (FUN_002212a0 registers it,
 * 0x222949): for a condor (first argument), two paths (second and third)
 * and a list of distances (fourth): for each distance the navigation mesh
 * is searched between the two paths' positions at it, and the two points,
 * whether something was found and where are handed to the condor's slide
 * controller; the first distance with something found ends it. One result:
 * 1 when nothing was found, else 0. No results without the three objects. */
// NONMATCHING: 346 instructions against 349, 1710 bytes against 1704, in the reader family's mini
// with leaf_01348360.cpp and leaf_01349750.cpp (round 1752E; 13 differing blocks, about 20
// instructions). The number of results is the base's now: the zero made once in r14 before the
// object's test (0x335efb), all six failed tests straight to the guard's check, `mov r14d, 1`
// after the list's release, the state in r13, the guard's address in rbx. That is the two nested
// scopes below (measured: with early returns the four later failures and the success share the
// block that ends the second and third readers' lifetimes, the result needs two joins and the
// zero is made again before each test, 1700 bytes; with the later tests inside the object's
// scope and `return 1` inside theirs, the failures leave that scope apart from the success and
// one join takes all seven). Left, one thing: the pushed number. The base holds 0 or 1 as an int
// (`xor eax, eax` at 0x336470 when something was found, `mov eax, 1` at 0x33648b for an empty
// list and at 0x336492 after the last distance) and converts it once (`vcvtsi2ss` at 0x33649f);
// this build pushes one of two float constants, loading 1.0f before the loop, which also moves
// the list's block from rax to rcx at each distance (0x3361d1, 0x33622d). A bool or an int flag
// set in the loop gives the constants; `i >= count` after the loop gives a compare and the
// constants (1711 bytes, round 1749E). Not a form: the three objects read through a value helper
// (measured in round 1752E, taken back: the readers then share one slot, a 392-byte frame for
// the base's 504, and the first path is loaded before the third read).
int FUN_00335e80(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5829020)) {
        Object016a8430 *condor = static_cast<Object016a8430 *>(object);
        Object016b9108 *from = 0;
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8c290(&second, &from);
        Object016b9108 *to = 0;
        ArgumentReader00c8c290 third(state, 2);
        FUN_00c8c290(&third, &to);
        if (from && from->isKindOf(D_57dad78) && to && to->isKindOf(D_57dad78)) {
            Object016ab1d8 *fromPath = static_cast<Object016ab1d8 *>(from);
            Object016ab1d8 *toPath = static_cast<Object016ab1d8 *>(to);
            Array01343a80<float> distances;
            ArgumentReader00c8c290 fourth(state, 3, 2, 0);
            FUN_013487c0(&fourth, state, &distances, fourth.index, fourth.unknown14, 0);
            bool clear = true;
            const unsigned count = distances.size();
            for (unsigned i = 0; i < count; ++i) {
                float offset;
                PathPoint0051b980 *point = fromPath->pointAtLength(distances.at(i), offset);
                const PathPose0051e210 start =
                    FUN_0051e210(fromPath, point, offset, distances.at(i) >= 0.0f);
                point = toPath->pointAtLength(distances.at(i), offset);
                const PathPose0051e210 end =
                    FUN_0051e210(toPath, point, offset, distances.at(i) >= 0.0f);
                Object016c7368 request(start.position.value, end.position.value);
                FUN_00912740(condor->navmesh.get(), &request);
                Ref00503fb0<CondorAi2SlideController>(condor->CondorAi2SlideController)
                    .get()
                    ->add(request.unknown10, request.unknown20, request.found, request.hitTime);
                if (request.found) {
                    clear = false;
                    break;
                }
            }
            pushNumber(state, clear);
            return 1;
        }
    }
    return 0;
}
