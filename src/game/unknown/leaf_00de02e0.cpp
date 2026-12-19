/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_scriptcode.h"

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

/* derived name: the VM's type names, by tag plus two (the parser's
 * messages, leaf_00da9860.cpp) */
extern const char *const D_16bc020[];

/* derived name: Lua's lua_setfield as the structure library writes it: room
 * for two more values, the key pushed and swapped under the value, the
 * table at an index (read after the swap) given the value at the key; both
 * popped */
static inline void setFieldAt(lua_State *s, int index, const char *k)
{
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, k);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, indexToHksObjectFast(s, index), top - 2, top - 1);
    s->top -= 2;
}

/* derived name: pushes the description of a slot's structure type:
 * "structure " and the type's name, concatenated */
static inline void pushStructureName(lua_State *s, const HksStructSlot &slot)
{
    pushString(s, "structure ");
    const u32 number = slot.structure - 1;
    pushString(s, s->global->structuresById[number]->name->data);
    FUN_00d94bc0(s, 2);
}

/* derived names: the structure library's "describe" (its entry in the
 * table at 0x16bd0a0): the first argument, a string, names a defined
 * structure type; a table of its name, whether it allows a backing table,
 * its id, its meta slot's type and each declared slot's type by the slot's
 * name, the argument removed under it; else the error "Structure '%s' is
 * not defined."; one result */
// NONMATCHING: round 2116C, findString by value: 119/395 (1628 B of 1661) in the mini with hks_assert.cpp. Before:
// 113/391 (1596 B of 1661) in the mini with hks_assert.cpp and the callees' units: the order of tests and the loads equal the base's; the base tests a slot's type name by its index (`lea ecx, [rax+2]; cmp ecx, 0xf`, 0xde0908: the null last entry of D_16bc020 folded, so the table's initializer is in the base's module), this build loads the entry and tests it for null; the registers follow (the state in r12, the prototype's address kept in r15 for the loop, 0xde069f)
int FUN_00de0410(lua_State *s)
{
    hksi_luaL_checklstring(s, 1, 0);
    const HksString *name = static_cast<const HksString *>(s->base->value.pointer);
    const HksObject type = findString(s->global->structureTypes, name);
    if ((type.type & 0xf) != 7) {
        FUN_00dbe320(s, "Structure '%s' is not defined.", name->data);
        return 1;
    }
    const HksStructurePrototype *prototype =
        &static_cast<StructureObject016bb0c0 *>(type.value.pointer)->structure;
    FUN_00d91880(s, 0, 0);
    pushString(s, prototype->name->data);
    setFieldAt(s, 2, "__name");
    if (prototype->allowsBackingTable) {
        pushBoolean(s, true);
        setFieldAt(s, 2, "__proxytable");
    }
    pushNumber(s, prototype->id);
    setFieldAt(s, 2, "__vmid");
    if (prototype->meta) {
        const HksStructSlot &meta = prototype->slots[1];
        switch (meta.type) {
        case 12:
            pushStructureName(s, meta);
            break;
        case 5:
            pushString(s, "table");
            break;
        default:
            pushString(s, "object");
            break;
        }
        setFieldAt(s, 2, "__meta");
    }
    for (unsigned i = 0; i < prototype->slotCount; ++i) {
        const HksStructSlot &slot = prototype->slots[i];
        if (slot.internal)
            continue;
        pushString(s, slot.name->data);
        switch (slot.type) {
        case 12:
            pushStructureName(s, slot);
            break;
        case 0:
            pushString(s, "object");
            break;
        default:
            pushString(s, D_16bc020[slot.type + 2]);
            break;
        }
        hksi_lua_settable(s, 2);
    }
    hksi_lua_remove(s, 1);
    return 1;
}
