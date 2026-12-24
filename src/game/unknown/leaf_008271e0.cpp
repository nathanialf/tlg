/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016aeb28.h"
#include "tlg_game_object016c7948.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_words00c90d90.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_581b938; /* derived name: the graph's type, registered "Path" */

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: an argument's string, null past the frame's top */
static inline const char *stringArgument(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

/* derived name: an object of a graph's type made under a name, null when the
 * type is no graph's. In line at its one use; read as a function from the
 * frame: the name it makes stands in the stack slot of the arguments' strings
 * (0x827dc2, 0x827dd1), and the null of the other types meets the object
 * before the one test of it (0x827d84, 0x827e15) */
static inline Object016b9108 *makePath(Object05945a38 *registry, const char *name,
                                       Type00503fb0 *type)
{
    return type->parent == D_581b938 ? registry->object(Name(Name::intern(name)), type) : 0;
}

/* the script function "PathMngr_Command( command, ... )" (FUN_001db8b0
 * registers it at 0x1ddce2): a command on the graphs and their nodes and
 * edges, each named by an argument. What the command answers is pushed,
 * then whether it was carried out. */
// NONMATCHING: round 2376S (mini of 119 units): 7738 bytes for 8234, frame 0x1078 for 0x1068, the
// local slots and the calls the base's. Register moves and the blocks' order set aside, the base
// holds 29 instructions the build lacks, 15 of them the canary's address formed again. Left: (1) the
// state: the build keeps it in r14 throughout, the base splits it (r8, r13, r12, [rbp-0x1060]);
// inferred: the frame's 16 bytes go with its spill slot; (2) "DeletePath": the base tests the graph
// for null again after the lock (0x8286d6, 0x8287b5, 0x828b64), the build's link folds removePath()'s
// tests.
int FUN_008271e0(lua_State *state)
{
    int result = -1; /* the values a command has pushed, -1 for a failure */
    Object016aeb28 *manager = D_57c9390->pathManager();
    if (manager && argumentCount(state) > 0) {
        const char *command = stringArgument(state, 1);
        if (strcmp(command, "CreatePath") == 0) {
            if (argumentCount(state) >= 3) {
                const char *pathName = stringArgument(state, 2);
                const Name typeName = nameArgument(state, 3);
                Object05945a38 *registry = D_5945a38;
                Type00503fb0 *type = registry->type(typeName);
                Object016b9108 *path = makePath(registry, pathName, type);
                result = path ? 0 : -1;
            }
        } else if (strcmp(command, "CreateNode") == 0) {
            if (argumentCount(state) >= 3) {
                const Name name = nameArgument(state, 2);
                const char *position = stringArgument(state, 3);
                Object016c7948 *path = findNamed<Object016c7948>(name, D_581b938);
                const Words00c90d90 words(position);
                if (path && words.count >= 3) {
                    const Float4A point(atof(words[0]), atof(words[1]), atof(words[2]), 1.0f);
                    pushString(state, path->FUN_008230d0(&point));
                    result = 1;
                }
            }
        } else if (strcmp(command, "CreateEdge") == 0) {
            if (argumentCount(state) >= 4) {
                const Name name = nameArgument(state, 2);
                const Name fromName = nameArgument(state, 3);
                const Name toName = nameArgument(state, 4);
                Object016c7948 *path = findNamed<Object016c7948>(name, D_581b938);
                Object016aea40 *from = findNamed<Object016aea40>(fromName, D_581b928);
                Object016aea40 *to = findNamed<Object016aea40>(toName, D_581b928);
                if (path && from && to) {
                    pushString(state, path->slot13(from, to));
                    result = 1;
                }
            }
        } else if (strcmp(command, "DeletePath") == 0) {
            if (argumentCount(state) >= 2) {
                const Name name = nameArgument(state, 2);
                Object016c7948 *path = findNamed<Object016c7948>(name, D_581b938);
                if (path) {
                    manager->removePath(path);
                    result = 0;
                }
            }
        } else if (strcmp(command, "DeleteNode") == 0) {
            if (argumentCount(state) >= 3) {
                const Name name = nameArgument(state, 2);
                Object016c7948 *path = findNamed<Object016c7948>(name, D_581b938);
                if (path) {
                    const Name nodeName = nameArgument(state, 3);
                    if (path->FUN_008233b0(nodeName.string())) {
                        Object016aea40 *node = findNamed<Object016aea40>(nodeName, D_581b928);
                        if (node)
                            FUN_00c57220(node);
                        result = 0;
                    }
                }
            }
        } else if (strcmp(command, "DeleteEdge") == 0) {
            if (argumentCount(state) >= 3) {
                const Name name = nameArgument(state, 2);
                Object016c7948 *path = findNamed<Object016c7948>(name, D_581b938);
                if (path) {
                    const Name edgeName = nameArgument(state, 3);
                    if (path->removeEdgeNamed(edgeName.string())) {
                        Object016aeab0 *edge = findNamed<Object016aeab0>(edgeName, D_581b930);
                        if (edge)
                            FUN_00c57220(edge);
                        result = 0;
                    }
                }
            }
        } else if (strcmp(command, "AddPath") == 0) {
            if (argumentCount(state) >= 2) {
                const Name name = nameArgument(state, 2);
                Object016c7948 *path = findNamed<Object016c7948>(name, D_581b938);
                if (path) {
                    manager->FUN_00829210(path);
                    result = 0;
                }
            }
        } else if (strcmp(command, "AddNode") == 0) {
            if (argumentCount(state) >= 3) {
                const Name name = nameArgument(state, 2);
                const Name nodeName = nameArgument(state, 3);
                Object016c7948 *path = findNamed<Object016c7948>(name, D_581b938);
                Object016aea40 *node = findNamed<Object016aea40>(nodeName, D_581b928);
                if (path && node) {
                    pushString(state, path->addNode(node));
                    result = 1;
                }
            }
        } else if (strcmp(command, "AddEdge") == 0) {
            if (argumentCount(state) >= 3) {
                const Name name = nameArgument(state, 2);
                const Name edgeName = nameArgument(state, 3);
                Object016c7948 *path = findNamed<Object016c7948>(name, D_581b938);
                Object016aeab0 *edge = findNamed<Object016aeab0>(edgeName, D_581b930);
                if (path && edge) {
                    pushString(state, path->slot14(edge));
                    result = 1;
                }
            }
        } else if (strcmp(command, "LoadPath") == 0) {
            const int count = argumentCount(state);
            if (count >= 2) {
                const char *file = stringArgument(state, 2);
                if (count >= 3 && toBoolean(state, 3)) {
                    manager->namec0 = Name(Name::intern(file));
                    manager->flags98 |= 2;
                    result = 0;
                } else {
                    result = manager->FUN_008293f0(file) ? 0 : -1;
                }
            }
        } else if (strcmp(command, "GetPathList") == 0) {
            manager->paths.lock.lock();
            const int count = manager->paths.size();
            if (count > 0) {
                Array01343a80<Name> names;
                for (int i = 0; i < count; ++i) {
                    Object016c7948 *path = manager->paths.at(i).get();
                    if (path && path->parent)
                        names.pushOwned(path->parent->name);
                }
                FUN_00d91880(state, 0, names.size());
                for (unsigned i = 0; i < names.size(); ++i) {
                    pushInteger(state, i + 1);
                    pushString(state, names.at(i).string());
                    setTable(state);
                }
                result = 1;
            }
            manager->paths.lock.unlock();
        }
    }
    if (result == -1) {
        pushBoolean(state, false);
        return 1;
    }
    pushBoolean(state, true);
    return result + 1;
}
