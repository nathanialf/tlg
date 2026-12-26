/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_soundsourceliner.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_5939080; /* derived name: the nodes' type */
/* the name of the type the made node is of */
extern const char D_15adb15[17];

/* derived name: the liner made between three named nodes: null when one of the
 * nodes is missing or the liner's type has no name (one way out for all, 0xa46833);
 * the liner's type is 4 for a looped sound, else 3 (0xa4670a). Its one caller
 * holds it in line: the empty name's place is that of an inlined body's own
 * object (0xa4665d, the hashed strings' slot) */
static SoundSourceLiner *makeLiner(const Name &parentName, const Name &firstName,
                                   const Name &secondName, const Name &file, const Name &request,
                                   int type)
{
    Object016b85e0 *parent = findNamed<Object016b85e0>(parentName, D_5939080);
    Object016b85e0 *first = findNamed<Object016b85e0>(firstName, D_5939080);
    Object016b85e0 *second = findNamed<Object016b85e0>(secondName, D_5939080);
    if (!parent || !first || !second)
        return 0;
    SoundSourceLiner *liner =
        static_cast<SoundSourceLiner *>(D_5945a38->object(Name(D_15adb15), Name()));
    if (!liner)
        return 0;
    liner->flags16 |= 1;
    liner->unknown24 |= 0x800;
    liner->type = type;
    liner->speedtype = 4;
    liner->file = file;
    liner->request = request;
    FUN_00b51aa0(liner, first);
    FUN_00b51aa0(liner, second);
    FUN_00c55dd0(liner, parent, 0);
    return liner;
}

/* derived name: the script C function FUN_00a44ab0 registers (lea at
 * 0xa44ca9): the three nodes the first three arguments name (usable by this
 * thread, of the type D_5939080 points to); when all three exist a node of
 * the type the name D_15adb15 gives is made under the empty name, flagged,
 * given the fourth and fifth arguments' names and the sixth's truth (only
 * when there are six arguments), handed the second and third nodes
 * (FUN_00b51aa0) and put under the first (FUN_00c55dd0); its name's string
 * is pushed, 1 result, else none. */
// NONMATCHING: 1,557 bytes for 1,600, 399 instructions for 424, 269 alike in a mini (round 2706C). The
// base's: the one way out of makeLiner() (0xa46833), the empty name in the hashed strings' slot
// (0xa4665d), the sixth argument's truth kept (0xa464b5) and 3 added at the store (0xa4670a, 0xa4670d).
// Left, registers: the state in r12, the third name in r13d, the fifth in edi, D_17ac870's address held
// (0xa464c9, 0xa466af); here the allocator splits the stack guard's address first and gives it r12.
int FUN_00a46330(lua_State *state) /* derived name */
{
    Name first = nameArgument(state, 1);
    Name second = nameArgument(state, 2);
    Name third = nameArgument(state, 3);
    Name fourth = nameArgument(state, 4);
    Name fifth = nameArgument(state, 5);
    bool sixth = argumentCount(state) == 6 ? toBoolean(state, 6) : false;
    int type;
    if (sixth)
        type = 4;
    else
        type = 3;
    if (SoundSourceLiner *liner = makeLiner(first, second, third, fourth, fifth, type)) {
        pushString(state, liner->name.string());
        return 1;
    }
    return 0;
}
