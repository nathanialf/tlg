/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the VM's nil object, what a lookup that finds nothing
 * reads (leaf_00d96dd0.cpp) */
extern const HksObject D_1557370;

/* derived name: Lua's luaH_getstr: the value under a string key in a
 * table's hash part, the key hashed by its address (`p ^ p >> 5 ^ p >> 8`
 * under the mask), its node's key compared by the pointer, then by the tag
 * of a string (4); the nil object when there is none or no hash part */
static inline const HksObject *getString(const HksTable *table, const HksString *key)
{
    const HksNode *nodes = table->nodes;
    if (nodes) {
        const u64 p = reinterpret_cast<u64>(key);
        const HksNode *node = &nodes[(p ^ (p >> 5) ^ (p >> 8)) & table->mask];
        do {
            if (node->key.value.pointer == key && (node->key.type & 0xf) == 4)
                return &node->value;
            node = reinterpret_cast<HksNode *const *>(nodes)[~(node - nodes)];
        } while (node);
    }
    return &D_1557370;
}

/* derived names: the structure library's "isdefined" (its entry in the
 * table at 0x16bd0a0): whether the first argument, a string, names a
 * defined structure type (a userdata, tag 7, in the VM's table of
 * structure types); one result */
// NONMATCHING: register assignment only (68/79, 295 bytes both): the hash of the key's address, the base's key in rdi and `and rdx, rsi` (hash the destination), the build's key in rdx and `and rsi, rax`.
int FUN_00de02e0(lua_State *s)
{
    hksi_luaL_checklstring(s, 1, 0);
    const HksString *name = static_cast<const HksString *>(s->base->value.pointer);
    const HksObject *type = getString(s->global->structureTypes, name);
    pushBoolean(s, (type->type & 0xf) == 7);
    return 1;
}
