/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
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
// NONMATCHING: 40/164, 670 bytes against 686, in a mini with argumentreader00c8c290.cpp,
// func_00503fb0.cpp, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp (round 1739E, 2 compiles). The frame,
// the saved registers, both split loads and the loop's shape are the base's (the counter unsigned
// and the elements read through at(int): `movsxd rcx, ebx` .. `inc ebx; cmp eax, ebx; jne`; with an
// int counter it is widened to `inc rdx`). Left: (1) the base reads the thread's heap again for the
// second array (`mov rax, fs:[0]; add rax, [rip]; mov rax, [rax]; test rax, rax` at 0xa9096c, the
// zero of its index in ebx from 0xa90926) where the link here keeps the first read and tests it
// twice (one load in the linked IR): nothing between the two constructors is a store the first
// read could not be forwarded over, so the source form that keeps two reads is not known; (2) the
// loop holds the costs' block in rsi and the areas' in rdx (0xa90a48), swapped here; (3) the store
// at +0x14 of the second array after the reader's first stores (the family's shared residual).
int FUN_00a90880(lua_State *state)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b2930 *holder = static_cast<Object016b2930 *>(object);
    Array002e2940<int> areas;
    Array002e2940<float> costs;
    ArgumentReader00c8c290 second(state, 1, 2, 0);
    FUN_0134e5d0(&second, state, &areas, second.index, second.unknown14, second.unknown18);
    ArgumentReader00c8c290 third(state, 2, 2, 0);
    FUN_013487c0(&third, state, &costs, third.index, third.unknown14, third.unknown18);
    const unsigned count = areas.size();
    for (unsigned i = 0; i < count; ++i) {
        if (i < costs.size()) {
            holder->weights.values[areas.at(i)] = costs.at(i);
            holder->unknown430 |= 1ULL << areas.at(i);
        }
    }
    return 1;
}
