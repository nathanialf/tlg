/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_game_object013c8500.h"
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"
#include "tlg_libc.h"
#include "tlg_types.h"

extern const char D_15babe5[45]; /* "Empty structure definitions are not allowed." */
extern const char D_15bac12[51]; /* "Structure '%s' already has a different definition." */
extern const char D_15bac45
    [75]; /* "Cannot define another structure in this VM: too many structure prototypes." */
extern const char D_15b9fc2[29]; /* "Too many structures defined." */

void *FUN_00dba890(lua_State *state, unsigned long size);
void *FUN_013bd790(lua_State *s, size_t size, int kind); /* derived name */
void FUN_00d9cfb0(lua_State *s, const char *format, ...);

/* derived name: two definitions of a structure alike: the name, the count
 * of slots, the flags and every slot's fields */
static inline bool sameDefinition(const HksStructurePrototype *a, const HksStructurePrototype *b)
{
    if (a->name != b->name || a->slotCount != b->slotCount || a->meta != b->meta ||
        a->allowsBackingTable != b->allowsBackingTable)
        return false;
    for (u64 i = 0; i < a->slotCount; ++i) {
        const HksStructSlot &x = a->slots[i];
        const HksStructSlot &y = b->slots[i];
        if (x.name != y.name || x.structure != y.structure || x.type != y.type ||
            x.internal != y.internal || x.position != y.position || x.index != y.index)
            return false;
    }
    return true;
}

/* derived name: a collected object pushed with its tag, the tag stored
 * first */
static inline void pushObject(lua_State *s, int type, void *object)
{
    HksObject *top = s->top;
    top->type = type;
    top->value.pointer = object;
    s->top = top + 1;
}

/* derived name: the VM's side of a new structure type: its id the count
 * plus one, its prototype a userdata holding a copy of the definition, set
 * in the table of structure types under its name and kept in the array by
 * id (doubled when full); a slot holding the structure itself (0x3ff) given
 * the new id */
static inline void defineStructure(lua_State *s, const HksStructurePrototype *definition)
{
    const u16 id = s->global->structureCount + 1;
    if (id >= 0x400)
        FUN_00d9cfb0(s, D_15b9fc2);
    if (s->top + 3 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 3);
    pushObject(s, 5, s->global->structureTypes);
    pushObject(s, 4, definition->name);
    const size_t size =
        offsetof(HksStructurePrototype, slots) + definition->slotCount * sizeof(HksStructSlot);
    HksStructurePrototype *structure = static_cast<HksStructurePrototype *>(FUN_00dba890(s, size));
    memcpy(structure, definition, size);
    FUN_00db84e0(s, s->top - 3, s->top - 2, s->top - 1);
    s->top -= 3;
    if (s->global->structureCapacity == s->global->structureCount) {
        HksStructurePrototype **grown = static_cast<HksStructurePrototype **>(FUN_013bd790(
            s, s->global->structureCapacity * 2 * sizeof(HksStructurePrototype *), 0x13));
        memcpy(grown, s->global->structuresById,
               s->global->structureCapacity * sizeof(HksStructurePrototype *));
        externalFree(s, s->global->structuresById,
                     s->global->structureCapacity * sizeof(HksStructurePrototype *), 0x13);
        s->global->structureCapacity *= 2;
        s->global->structuresById = grown;
    }
    structure->id = id;
    s->global->structuresById[s->global->structureCount] = structure;
    ++s->global->structureCount;
    for (u8 i = 0; i < structure->slotCount; ++i)
        if (structure->slots[i].structure == 0x3ff)
            structure->slots[i].structure = id;
}

/* derived names: slot 144 of the vtable at 0x16bb0c0 (Havok Script's
 * hstructure, its end): when structures are on, the structure defined (an
 * empty one an error) is checked against one of its name already defined,
 * which it must equal (the messages are facts), else made a new type */
// NONMATCHING: round 2116C: 84/278 in the mini with leaf_00dd2820.cpp (1147 bytes, base 1161) with findString
// by value: the lookup and its join are now the base's (0xdb2da3..0xdb2e62, the nil value's addresses word
// first); left the stack guard's address (the base reloads it, `mov rdi, [rip+..]` 0xdb2d57, 0xdb2e6e,
// 0xdb2e7e; the build keeps it in rbx) and the classes below. Before:
// 106/280 in a mini with leaf_00dd2820.cpp (1157 bytes, base 1161; single-unit 98/281, 1173 bytes, with
// d95b60's size passed): the pushes are the base's (tag first, value read before the tag's store: pushObject).
// Left: (1) the base reloads the global and its count after the compiler's own count check on both paths
// (`mov rax, [r12+0x10]; movzx r15d, [rax+0x1e0]`); here GVN reuses the check's load (PRE, a reload only after
// the error call), which also moves the stack guard's register (rdi in the base, r9 here); (2) the slot loop:
// the base keeps one u8 counter one ahead (`mov cl, 1`, index `cl - 1` by `dec dl; movzx`) and addresses from
// the structure (+0x28), this build keeps the index and the next value apart with the slots' address hoisted
void FUN_00db2d40(Object016bb0c0 *self) /* derived name */
{
    if (!self->structures)
        return;
    HksStructurePrototype &defining = self->defining;
    if (defining.slotCount == 3 && !defining.meta && !defining.allowsBackingTable)
        self->lexer->error(D_15babe5);
    const HksObject value = findString(self->state->global->structureTypes, defining.name);
    if ((value.type & 0xf) == 7) {
        if (sameDefinition(&static_cast<StructureObject016bb0c0 *>(value.value.pointer)->structure,
                           &defining))
            return;
        char message[0x400];
        FUN_00d95b60(message, sizeof(message), D_15bac12, defining.name->data);
        self->lexer->error(message);
    }
    if (static_cast<u16>(self->state->global->structureCount + 1) >= 0x400)
        self->lexer->error(D_15bac45);
    defineStructure(self->state, &defining);
}
