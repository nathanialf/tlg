/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks.h"

/* derived names: the readers of a list of ints and of a list of floats
 * (leaf_0134ea50.cpp, leaf_01348360.cpp) */
void FUN_0134e5d0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<int> *values,
                  int index, int operation, int element);
void FUN_013487c0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<float> *values,
                  int index, int mode, int element);

/* FUN_00a90880: the script function "Ai2SetAreaCost" (registered at
 * 0x2220a7): for an Ai2Ext (first argument), a list of areas (second) and a
 * list of costs (third): each area that has a cost gets it as its weight and
 * its bit in the word at +0x430. Returns 1, 0 without the object. derived
 * name */
/* Equal in a mini with argumentreader00c8c290.cpp, func_00503fb0.cpp, leaf_0139e0d0.cpp and
 * leaf_00ebf3f0.cpp (round 1743E; single unit the readers' constructors are calls). The two lists
 * are arrays with the lock word at +0x14 (tlg_game_array01343a80.h): the first's volatile store
 * (`mov dword [rbp-0x9c], 0` at 0xa9095a) stands between the two constructors, so the second
 * reads the thread's heap again (0xa9096c). The counter is unsigned and the elements are read
 * through at(int) (`movsxd rcx, ebx` .. `inc ebx; cmp eax, ebx; jne`). The area is read BEFORE the
 * cost (the areas' block and the area in rdx, the costs' in rsi, 0xa90a48 to 0xa90a60: the
 * allocator gives rdx to the first read) and read again from the list for its bit after the
 * weight's store (`mov rdx, [rbp-0xb0]; mov cl, [rdx+rcx*4]` at 0xa90a68). */
int FUN_00a90880(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b2930 *holder = static_cast<Object016b2930 *>(object);
    Array01343a80<int> areas;
    Array01343a80<float> costs;
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_0134e5d0(&second, state, &areas, second.index, second.unknown14, second.unknown18);
    ArgumentReader00c8c290 third(state, 2, 2, 0);
    FUN_013487c0(&third, state, &costs, third.index, third.unknown14, third.unknown18);
    const unsigned count = areas.size();
    for (unsigned i = 0; i < count; ++i) {
        if (i < costs.size()) {
            const int area = areas.at(i);
            holder->weights.values[area] = costs.at(i);
            holder->unknown430 |= 1ULL << areas.at(i);
        }
    }
    return 1;
}
