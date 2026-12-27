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

/* derived name: defined with the VM's functions (leaf_00dba890.cpp), the link brings it in line */
void defineStructure(lua_State *s, const HksStructurePrototype *definition);

/* derived names: slot 144 of the vtable at 0x16bb0c0 (Havok Script's
 * hstructure, its end): when structures are on, the structure defined (an
 * empty one an error) is checked against one of its name already defined,
 * which it must equal (the messages are facts), else made a new type */
// NONMATCHING: 223/278, 1157 bytes for 1161 (round 2782E), in a mini with leaf_00dba890.cpp and defineStructure() brought in
// line at the link. Left: the loop over the slots: the base keeps one byte counter one ahead (0xdb3130) and makes the
// index from it (0xdb3140), with the slot at +0x28 from the structure; this build keeps the index and the count apart
// and the slots' address in a register; and the stack guard's address, in rdi in the base (0xdb2d57), here in r9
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
