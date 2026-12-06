/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"

/* derived names: the record FUN_00ddbb60 hands the protected call with
 * FUN_00df0050 (its frame at rbp-0xc0): the loader at +0x0, whose function's
 * code FUN_00d98d00 leaves at +0x78, and the second argument of the load */
struct LoadSource00df0050 { /* derived name */
    u8 unknown0[0x78];
    HksProto *proto; /* +0x78 */
};

struct Load00df0050 {           /* derived name */
    LoadSource00df0050 *source; /* +0x0 */
    void *unknown8;             /* +0x8 */
};

/* derived names: an upvalue as it is made, closed: its header's mark bit at
 * +0x0, its own value at +0x10, which the pointer at +0x20 reaches, and the
 * link at +0x28 (tlg_hks.h's HksUpvalue, the fields this file writes) */
struct NewUpvalue00df0050 { /* derived name */
    u8 marked;              /* derived name */
    u8 unknown1[0xf];

    struct Body {         /* derived name */
        HksObject closed; /* +0x10 */
        HksObject *value; /* +0x20 */
        HksUpvalue *next; /* +0x28 */
    } body;
};

int FUN_00d98d00(LoadSource00df0050 *source, void *unknown); /* derived name: nonzero when loaded */
int FUN_00db3c80(lua_State *state, int code);                /* derived name */
HksClosure *FUN_00dbc360(lua_State *s, HksProto *proto, void *environment); /* derived name */
void *FUN_00d98ac0(lua_State *s, size_t size, int type); /* derived name: a collected object */

/* hksi_lua_error (the name from its assertion message, vm-core.cpp line
 * 1424), inlined: the error at the stack's top raised with the code -100 */
static inline int hksi_lua_error(lua_State *s)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xf001a886, "s != NULL", "hksi_lua_error",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1424);
        __builtin_trap();
    }
    return FUN_00db3c80(s, -100);
}

/* derived name: a new upvalue object of the state, cleared, marked when
 * the collector is marking; the caller closes it over its own value */
static inline NewUpvalue00df0050 *newUpvalue(lua_State *s) /* derived name */
{
    NewUpvalue00df0050 *upvalue =
        static_cast<NewUpvalue00df0050 *>(FUN_00d98ac0(s, sizeof(NewUpvalue00df0050), 0x12));
    memset(&upvalue->body, 0, sizeof(upvalue->body));
    if (s->global->gcState == 1)
        upvalue->marked |= 1;
    return upvalue;
}

/* derived names: the protected part of a load (Lua's f_parser): the chunk
 * loaded (an error when it fails), its function made a closure over the
 * globals' table with a new upvalue for each of its upvalues and pushed */
void FUN_00df0050(lua_State *s, Load00df0050 *load) /* derived name */
{
    if (!FUN_00d98d00(load->source, load->unknown8))
        hksi_lua_error(s);
    hksi_lua_checkstack(s, 1);
    pushNil(s);
    HksClosure *closure = FUN_00dbc360(s, load->source->proto, s->globalTable.value.pointer);
    HksObject *pushed = s->top - 1;
    pushed->type = 9;
    pushed->value.pointer = closure;
    for (int i = 0; i < closure->proto->upvalueCount; ++i) {
        NewUpvalue00df0050 *upvalue = newUpvalue(s);
        closure->upvalues[i] = reinterpret_cast<HksUpvalue *>(upvalue);
        upvalue->body.value = &upvalue->body.closed;
    }
}
