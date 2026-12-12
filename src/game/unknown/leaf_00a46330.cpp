/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_soundsource.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_5939080; /* derived name: the nodes' type */
/* the name of the type the made node is of */
extern const char D_15adb15[17];

/* derived name: the script C function FUN_00a44ab0 registers (lea at
 * 0xa44ca9): the three nodes the first three arguments name (usable by this
 * thread, of the type D_5939080 points to); when all three exist a node of
 * the type the name D_15adb15 gives is made under the empty name, flagged,
 * given the fourth and fifth arguments' names and the sixth's truth (only
 * when there are six arguments), handed the second and third nodes
 * (FUN_00b51aa0) and put under the first (FUN_00c55dd0); its name's string
 * is pushed, 1 result, else none. */
// NONMATCHING: 50/424 single-unit, 1620 bytes for 1600 (round 1775E, two compiles; the registry's
// object() by the type's name, the type's name first: the base's walk, call and the empty name's
// store after the type name is made). Left, read from the base and not tried: (1) the five names
// live in registers and are copied to slots only before the first lookup (0xa46478, 0xa464a4:
// `mov [rbp-0x4c], r13d; mov [rbp-0x44], r14d`), here each is stored at its making; (2) the
// sixth argument's truth is kept as a byte (spilled whole at 0xa464b5) and `movzx; add eax, 3`
// is at the store (0xa4670a), here the sum is formed in the choice's arms; (3) the state in r12
// and the bextr mask in rbx (r14 / r15 here). Round 1777E (two compiles): the node is
// SoundSourceLiner (tlg_game_soundsource.h; its fields were at the wrong offsets before: the base
// stores at +0x258, 0xa46710); the sixth written `bool sixth = false; if (count == 6) sixth = ...`
// still forms the sum at the choice (`movzx r15d, cl; add r15d, 3` then a slot), no change: taken
// back.
int FUN_00a46330(lua_State *state) /* derived name */
{
    Name first = nameArgument(state, 1);
    Name second = nameArgument(state, 2);
    Name third = nameArgument(state, 3);
    Name fourth = nameArgument(state, 4);
    Name fifth = nameArgument(state, 5);
    bool sixth = argumentCount(state) == 6 ? toBoolean(state, 6) : false;
    Object016b85e0 *parent = findNamed<Object016b85e0>(first, D_5939080);
    Object016b85e0 *a = findNamed<Object016b85e0>(second, D_5939080);
    Object016b85e0 *b = findNamed<Object016b85e0>(third, D_5939080);
    if (parent && a && b) {
        SoundSourceLiner *node =
            static_cast<SoundSourceLiner *>(D_5945a38->object(Name(D_15adb15), Name()));
        if (node) {
            node->flags16 |= 1;
            node->unknown24 |= 0x800;
            node->unknown258 = sixth + 3;
            node->unknown25c = 4;
            node->name268 = fourth;
            node->request = fifth;
            FUN_00b51aa0(node, a);
            FUN_00b51aa0(node, b);
            FUN_00c55dd0(node, parent, 0);
            pushString(state, node->name.string());
            return 1;
        }
    }
    return 0;
}
