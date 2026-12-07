/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"

/* derived names: the object and the property a dotted path names
 * (FUN_00cbc910 copies the path and cuts it at its dots; its body is not
 * written): the property is copied out and the object written to `found`;
 * what it returns is tested for zero only */
const void *FUN_00cbc910(const char *path, Property00e78f90 *property, Object016b9108 **found);

/* derived names: what FUN_013513b0 pushes a property's value with: the
 * state, the object, the property and an element (-1 for the whole value).
 * 0x20 bytes. */
struct PropertyPusher013513b0 {       /* derived name */
    lua_State *state;                 /* +0x0 */
    Object016b9108 *object;           /* +0x8 */
    const Property00e78f90 *property; /* +0x10 */
    int element;                      /* +0x18 */
};

void FUN_013513b0(const Property00e78f90 *property, Object016b9108 *object,
                  PropertyPusher013513b0 *pusher); /* derived name */

/* derived name: the whole value of an object's property pushed on the
 * script's stack */
static inline void pushProperty(lua_State *state, Object016b9108 *object,
                                const Property00e78f90 *property)
{
    PropertyPusher013513b0 pusher;
    pusher.state = state;
    pusher.object = object;
    pusher.property = property;
    pusher.element = -1;
    FUN_013513b0(property, object, &pusher);
}

/* derived names: what FUN_013a6f60 reads a property's value from: a text
 * and the property (FUN_00d48080 makes one: it stores the two and cuts a
 * copy of the text at its spaces; not written). 0x18 bytes. */
struct PropertyText00d48080 {         /* derived name */
    const char *text;                 /* +0x0 */
    const Property00e78f90 *property; /* +0x8 */
    u64 unknown10;                    /* +0x10 */
};

void FUN_00d48080(PropertyText00d48080 *made, const char *text,
                  const Property00e78f90 *property); /* derived name */
void FUN_013a6f60(const Property00e78f90 *property, Object016b9108 *object,
                  PropertyText00d48080 *text, int mode); /* derived name */

/* derived name: an argument's string, null past the frame's top (no call
 * made for it: `xor r14d, r14d; cmp rsi, rax; jae` at 0xe736ac) */
static inline const char *stringOrNull(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

/* derived name: a script C function: with a string argument, the path of
 * an object's property (FUN_00cbc910), the property's value is pushed
 * (FUN_013513b0); nil for anything else. Returns 1. */
int FUN_00e73510(lua_State *state)
{
    if (argumentCount(state) > 0 && typeOf(state, 1) == 4) {
        const char *path = stringOf(state, 1);
        if (path) {
            Object016b9108 *found = 0;
            Property00e78f90 property;
            if (FUN_00cbc910(path, &property, &found)) {
                pushProperty(state, found, &property);
                return 1;
            }
        }
    }
    pushNil(state);
    return 1;
}

/* derived name: a script C function: with exactly two arguments, the path
 * of an object's property and a text, the property's value is read from
 * the text (FUN_00d48080, FUN_013a6f60 in mode 1). Returns 0 (no results). */
int FUN_00e73670(lua_State *state)
{
    if (argumentCount(state) == 2) {
        const char *path = stringOrNull(state, 1);
        const char *text = stringOrNull(state, 2);
        if (path && text) {
            Object016b9108 *found = 0;
            Property00e78f90 property;
            if (FUN_00cbc910(path, &property, &found) && found) {
                PropertyText00d48080 value;
                FUN_00d48080(&value, text, &property);
                FUN_013a6f60(&property, found, &value, 1);
            }
        }
    }
    return 0;
}

/* derived name: the script C function "GetObjName" (FUN_00e77a00's
 * registration): with exactly one argument, the path of a property
 * (FUN_00cbc910, no object asked for) of kind 12, a reference to an object:
 * the object's name is pushed (nil for none), or for an array of them a
 * table of their names under 1 to the count; nil for anything else.
 * Returns 1. */
// NONMATCHING: 50/153, 576 bytes for 600 (round 1289B, 1 compile): the counter is the base's now (an
// unsigned counter, the element by at(int) and the key by pushInteger: `lea r12d, [rcx+1]; movsxd rdx,
// ecx; vcvtsi2ss xmm0, xmm0, r12d` and `jb`, as round 1286B measured for FUN_00e73d90). Left: the base
// gives the counter and the result flag one register (r12) and hoists the name table's address into
// r13 before the loop (0xe738c1), the guard's rbx reloaded after it (0xe73969); here the flag shares
// rbx with the name's string and the table's address is taken in each pass.
int FUN_00e737d0(lua_State *state)
{
    if (argumentCount(state) == 1) {
        const char *path = stringOrNull(state, 1);
        if (path) {
            Property00e78f90 property;
            const void *value = FUN_00cbc910(path, &property, 0);
            if (value && property.kind == 12) {
                if (!property.isArray) {
                    pushString(state,
                               (*static_cast<Object016b9108 *const *>(value))->name.string());
                } else {
                    const Array05943280<Object016b9108 *> *objects =
                        static_cast<const Array05943280<Object016b9108 *> *>(value);
                    FUN_00d91880(state, objects->size(), objects->size());
                    for (unsigned i = 0; i < objects->size(); ++i) {
                        pushInteger(state, i + 1);
                        pushString(state, objects->at(i)->name.string());
                        setTable(state);
                    }
                }
                return 1;
            }
        }
    }
    pushNil(state);
    return 1;
}
