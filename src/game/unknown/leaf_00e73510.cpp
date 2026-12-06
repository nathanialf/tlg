/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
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
