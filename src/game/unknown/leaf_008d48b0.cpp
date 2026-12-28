/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_libc.h"

void FUN_008e08e0(Object016b02e0 *list, const Name &name, Object016b02e0::Bodies *out);
void FUN_008d8ed0(char *path, Object016b02e0::List *list);

/* derived name: the index of the first impulse one of whose bodies is of the root a name gives and
 * whose other body node answers a search command, -1 for none */
static inline int findImpulse(Object016b02e0 *list, const Name &root, const char *command)
{
    Object016b02e0::Bodies bodies;
    FUN_008e08e0(list, root, &bodies);
    for (unsigned i = 0; i < list->entriesb0.size(); ++i) {
        const Object016b9108 *first = list->entriesb0.at(i).pair8.first.get();
        if (!static_cast<const Object01343880 *>(first)->node)
            continue;
        const Object016b9108 *second = list->entriesb0.at(i).pair8.second.get();
        if (!static_cast<const Object01343880 *>(second)->node)
            continue;
        int which = 0;
        for (unsigned j = 0; j < bodies.size(); ++j) {
            const Object016b9108 *body = bodies.at(j);
            if (first == body) {
                which = 1;
                break;
            }
            if (second == body) {
                which = 2;
                break;
            }
        }
        if (which == 0)
            continue;
        Object016b02e0::List found;
        char path[0x200];
        if (which == 2)
            sprintf(path, "F:%s | W | %s",
                    static_cast<Object01343880 *>(list->entriesb0.at(i).pair8.first.get())
                        ->node->name.string(),
                    command);
        else if (which == 1)
            sprintf(path, "F:%s | W | %s",
                    static_cast<Object01343880 *>(list->entriesb0.at(i).pair8.second.get())
                        ->node->name.string(),
                    command);
        FUN_008d8ed0(path, &found);
        if (found.size() == 1)
            return i;
    }
    return -1;
}

/* the script C function "GetImpulseSearch" (FUN_001db8b0 registers it at 0x1ddde8): the index of the
 * first impulse of the first argument root whose other root answers the second one command; pushes it,
 * returns 1. The C function own name is unknown */
// NONMATCHING: first text, 816 bytes for 1,267, 148 of 276 instructions aligned (round 2850S)
int FUN_008d48b0(lua_State *state) /* derived name */
{
    Name root = Name(HashedString(state, 1));
    const char *command = toLString(state, 2, 0);
    pushInteger(state, findImpulse(D_581f4b8, root, command));
    return 1;
}
