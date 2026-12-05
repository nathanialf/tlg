/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the nil value a lookup gives when the key is not there
 * (tlg_game_scriptcode.h declares it by its own model) */
extern const HksObject D_1557370;

/* derived name: the value of an object key (compared by its pointer and
 * its tag) in a table's hash part, the nil value when it is not there */
inline const HksObject *findObject(const HksTable *table, const HksObject key)
{
    if (HksNode *nodes = table->nodes) {
        const u64 pointer = reinterpret_cast<u64>(key.value.pointer);
        HksNode *node = &nodes[table->mask & (pointer ^ (pointer >> 5) ^ (pointer >> 8))];
        do {
            if (node->key.value.pointer == key.value.pointer &&
                (node->key.type & 0xf) == (key.type & 0xf))
                return &node->value;
            node = reinterpret_cast<HksNode **>(nodes)[~(node - nodes)];
        } while (node);
    }
    return &D_1557370;
}

/* derived names: Lua's luaT_gettmbyobj: an object's metamethod for an
 * event (the global's key of its name): the metatable a table, a userdata
 * and a structure keep, else the registry's for the object's type (its low
 * bit set when that is a structure); nil (both words 0) without one */
// NONMATCHING: the nil value's class of FUN_00d96dd0: the base carries the found value as two
// pointer phis (`lea r8, D+8; lea r9, D` before the nodes test, the node's +0x10 and +0x18), both
// lookups; the build carries one pointer and loads both words through it
HksObject FUN_00ddc390(lua_State *state, const HksObject object, int event)
{
    u64 metatable;
    switch (object.type & 0xf) {
    case 5:
        metatable = reinterpret_cast<u64>(object.value.table->metatable);
        break;
    case 7:
        metatable =
            reinterpret_cast<u64>(static_cast<HksUserdata *>(object.value.pointer)->metatable);
        break;
    case 12:
        metatable = reinterpret_cast<u64>(object.value.structure->metatable);
        break;
    default: {
        HksGlobal *global = state->global;
        const HksObject found =
            *findObject(global->registry.value.table, global->unknown208[(object.type & 0xf) + 27]);
        switch (found.type & 0xf) {
        case 0:
            metatable = 0;
            break;
        case 12:
            metatable = reinterpret_cast<u64>(found.value.structure) | 1;
            break;
        default:
            metatable = reinterpret_cast<u64>(found.value.table);
            break;
        }
        break;
    }
    }
    if (!metatable) {
        HksObject nil;
        nil.type = 0;
        nil.value.pointer = 0;
        return nil;
    }
    if (metatable & 1)
        return FUN_00dc74e0(state->global,
                            reinterpret_cast<const HksStruct *>(metatable & ~static_cast<u64>(1)),
                            event);
    return *findObject(reinterpret_cast<const HksTable *>(metatable),
                       state->global->unknown208[event]);
}
