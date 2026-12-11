/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_string01331840.h"

/* derived names: a path of the condor not in use, marked in use and its
 * index given back through `index`: the first whose bit of the mask is
 * clear, when the array holds one there; else, while the condor has fewer
 * than 64, an empty reference appended and a path made for it (FUN_00cbc5a0,
 * mode 1, under the condor's name and the index, "%s_dynamicpath_%d"); null
 * when there are 64 and all are in use. The table of objects is read before
 * the name is formatted (0x31dc8d). */
Object016ab1d8 *FUN_0031db80(Object016a8430 *condor, unsigned long *index) /* derived name */
{
    *index = 0;
    for (unsigned long i = 0; i < condor->parts628.size(); ++i) {
        if (!(condor->pathMask & (1ull << i))) {
            condor->pathMask |= 1ull << i;
            Object016ab1d8 *path = condor->parts628.at(i).get();
            *index = i;
            if (path)
                return path;
            break;
        }
    }
    if (condor->parts628.size() >= 64)
        return 0;
    condor->parts628.push(Ref00503fb0<Object016ab1d8>());
    *index = condor->parts628.size() - 1UL;
    Ref00503fb0<Object016ab1d8> &slot = condor->parts628.at(*index);
    Object05945a38 *objects = D_5945a38;
    String01331840 text;
    FUN_01331840(&text, "%s_dynamicpath_%d", condor->name.string(), *index);
    slot.set(makePath(objects, Name(text)));
    Object016ab1d8 *path = condor->parts628.at(*index).get();
    condor->pathMask |= 1ull << *index;
    return path;
}
