/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks.h"

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived name: the distance an animation of the names covers, never worked
 * out: what comes back has no value. Read out of line
 * (animdistance00335790.cpp); the link inlines it: the vector turns at
 * 0x335980 step by 8 alone, as the link vectorises, where the unit steps
 * by 32 */
float animDistance(const CharacterAnimationExt *animation, const Name &name, long kind);

/* the script C function "Ai2GetAnimDistance" (FUN_002212a0 registers it,
 * 0x22383a): of an AI (first argument), a list of animations' names (second)
 * and a number (third): the sum of the animations' distances, one result;
 * none without the AI. The number and the AI's CharacterAnimationExt are
 * fetched and not used (0x335906, 0x335912 to 0x335959), and what the loop
 * adds for each name has no value (0x335980: the sum's register is not set
 * on the way there). */
// NONMATCHING: 763 bytes for 756, 106 of 188 instructions the base's by position (round 2926D, linked mini)
int FUN_00335790(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b85e0 *node = static_cast<Object016b2930 *>(object)->node;
    Array01343a80<Name> names;
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_01348360(&second, state, &names, second.index, second.unknown14, 0);
    long kind = 0;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d080(&third, &kind);
    const CharacterAnimationExt *animation =
        static_cast<CharacterAnimationExt *>(node->component(D_57db090));
    float total = 0.0f;
    for (unsigned i = 0; i < names.size(); ++i)
        total += animDistance(animation, names.at(i), kind);
    pushNumber(state, total);
    return 1;
}
