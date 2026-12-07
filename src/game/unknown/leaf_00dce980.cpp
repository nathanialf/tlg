/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_load.h"

/* derived names: a collected object (leaf_00d98ac0.cpp), the loader's
 * value on the stack's top kept (leaf_00dcde90.cpp), a value read from the
 * source and pushed (its body not written) and a kept value pushed by its
 * reference (leaf_00dcbbb0.cpp) */
void *FUN_00d98ac0(lua_State *s, size_t size, unsigned type);
void FUN_00dcde90(Source00dce910 *loader);
void FUN_00dcbd20(Source00dce910 *source);
void FUN_00dcbbb0(Source00dce910 *source);

/* FUN_00dce980: an upvalue read from the source by its tag: 0x12 a new one,
 * closed over the value read after it (the upvalue itself kept first, as a
 * light userdata), 0xe one kept before, by its reference; it is given to the
 * closure's slot when there is a closure and linked first in the thread's
 * open upvalues when there is a thread, each barriered. Any other tag is
 * an error. derived name */
HksUpvalue *FUN_00dce980(Source00dce910 *source, HksClosure *closure, int index, lua_State *thread)
{
    hksi_luaL_checkstack(source->state, 4, "");
    const int tag = readValue<int>(source);
    if (tag == 0xe) {
        FUN_00dcbbb0(source);
        HksUpvalue *upvalue = static_cast<HksUpvalue *>(toUserdataAt(source->state, -1));
        hksi_lua_pop(source->state, 1);
        if (closure) {
            closure->upvalues[index] = upvalue;
            gcBarrier(source->state, reinterpret_cast<HksGcObject *>(closure), upvalue->value);
        }
        if (thread) {
            upvalue->next = thread->openUpvalues;
            thread->openUpvalues = upvalue;
            gcBarrier(source->state, reinterpret_cast<HksGcObject *>(thread), upvalue->value);
        }
        return upvalue;
    }
    if (tag == 0x12) {
        NewUpvalue00df0050 *upvalue = static_cast<NewUpvalue00df0050 *>(
            FUN_00d98ac0(source->state, sizeof(NewUpvalue00df0050), 0x12));
        upvalue->body.closed.type = 0;
        upvalue->body.value = &upvalue->body.closed;
        upvalue->body.next = 0;
        if (source->state->global->collector.gcState == 1)
            upvalue->marked |= 1;
        HksUpvalue *result = reinterpret_cast<HksUpvalue *>(upvalue);
        if (closure)
            closure->upvalues[index] = result;
        if (thread) {
            upvalue->body.next = thread->openUpvalues;
            thread->openUpvalues = result;
        }
        pushLightUserdata(source->state, upvalue);
        FUN_00dcde90(source);
        hksi_lua_pop(source->state, 1);
        FUN_00dcbd20(source);
        lua_State *s = source->state;
        HksObject *top = s->top - 1;
        const int type = top->type;
        void *const pointer = top->value.pointer;
        s->top = top;
        upvalue->body.closed.type = type;
        upvalue->body.closed.value.pointer = pointer;
        gcBarrier(source->state, reinterpret_cast<HksGcObject *>(upvalue), &upvalue->body.closed);
        return result;
    }
    FUN_00d9cfb0(source->state, "Error parsing file - unexpected tag - %d", tag);
    return 0;
}
