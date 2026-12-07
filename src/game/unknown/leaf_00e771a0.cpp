/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_libc.h"

extern const char D_15c056f[13]; /* derived name: the key of the object's name */
extern const char D_15c057c[12]; /* derived name: the key of the class's name */
extern const char D_15c0588[13]; /* derived name: the key of the object's address */
extern const char D_15c0595[5];  /* derived name: the address's format */
extern const char D_15c054e[7];  /* derived name: the root class's name */

/* derived names: what FUN_013513b0 pushes a property's value with (as
 * leaf_00e73510.cpp's). 0x20 bytes. */
struct PropertyPusher013513b0 {       /* derived name */
    lua_State *state;                 /* +0x0 */
    Object016b9108 *object;           /* +0x8 */
    const Property00e78f90 *property; /* +0x10 */
    int element;                      /* +0x18 */
};

void FUN_013513b0(const Property00e78f90 *property, Object016b9108 *object,
                  PropertyPusher013513b0 *pusher); /* derived name */

/* derived name: Lua's lua_remove as the game's script functions inline it:
 * the value at an index taken out and the ones above it moved down, with
 * none of the VM's own checks of the index (hksi_lua_remove's; 0xe7732d:
 * the two moves and the top, no test of the frame's size) */
static inline void removeValue(lua_State *state, int index)
{
    HksObject *top = state->top;
    for (int i = index; i < 0; ++i)
        top[i] = top[i + 1];
    state->top = top - 1;
}

/* derived name: the property of a name an object's script may read: one of
 * its type's (findProperty) without flag 9, else null */
static inline const Property00e78f90 *readableProperty(const Type00503fb0 *type, const Name &name)
{
    const Property00e78f90 *property = findProperty(type, name);
    return property && !property->unknown9 ? property : 0;
}

/* the script C function "__index" (FUN_00e77a00's registration) of the
 * objects: with two arguments or more, an object (FUN_00c8c290) and a
 * string key: the keys "_object_name", "_class_name" and "_object_addr"
 * (each tested by its string's hash first, then by its text) push the
 * object's name, its class's ("Object" for none) and its address as eight
 * hex digits; else a C function its metatable holds under the key is
 * pushed; else the value of the object's property of that name
 * (FUN_013513b0). Returns 1 with a value pushed, else 0. */
// NONMATCHING: 20/220 in a mini with func_00503fb0.cpp, 836 bytes for 846 (round 1280B, 2
// compiles): every block, load and store is the base's. Left: registers and one block's place.
// The base gives the result its own register at each exit (`xor eax, eax` at 0xe771c3 and again
// after the calls, `mov eax, 1` before the C function's test at 0xe77354), which leaves r12 for
// the key's hash and r15 for its string; here the result is one value in r14 from the start, the
// hash is spilled ([rbp-0x8c]) and the roles shift (object r15, string r12). The address's
// snprintf block is placed after the return in the base (0xe774bb), before it here. Round 1286B
// (1 compile, same 20/220; the IR after the link read): the exits are already `return n;` each;
// the result's phi has three predecessors only, the entry and two blocks that hold nothing but
// the locals' lifetime ends (one for the 0 exits, one for the 1 exits), so its 1 is materialized
// once in the shared block (r14). The base's `mov eax, 1` before the C function's test means its
// 1 exits reach the return directly: the lead is the locals' scopes (which lifetimes end on which
// exits). No matched binding removes a value without hksi_lua_remove's checks (grep of the tree:
// FUN_00db4540, FUN_00d95c10 keep them), so removeValue stays local.
int FUN_00e771a0(lua_State *state) /* derived name */
{
    if (argumentCount(state) >= 2) {
        Object016b9108 *read = 0;
        ArgumentReader00c8c290 reader(state);
        FUN_00c8c290(&reader, &read);
        Object016b9108 *object = read;
        if (object && typeOf(state, 2) == 4) {
            HashedString key;
            FUN_00e81bd0(&key, state, 2);
            if (key.string[0] == '_') {
                if (key.hash == 0x93647398 || strcmp(key.string, D_15c056f) == 0) {
                    pushString(state, object->name.string());
                    return 1;
                }
                if (key.hash == 0x2409969a || strcmp(key.string, D_15c057c) == 0) {
                    if (const Type00503fb0 *type = object->type)
                        pushString(state, type->name.string());
                    else
                        pushString(state, D_15c054e);
                    return 1;
                }
                if (key.hash == 0x475065ad || strcmp(key.string, D_15c0588) == 0) {
                    char text[16];
                    snprintf(text, sizeof text, D_15c0595, (unsigned)(size_t)object);
                    pushString(state, text);
                    return 1;
                }
            }
            if (getMetatable(state, 1)) {
                pushValue(state, 2);
                getTableBelow(state);
                removeValue(state, -2);
                if (topIsCFunction(state))
                    return 1;
                pop(state, 1);
            }
            const Type00503fb0 *type = object->type;
            if (const Property00e78f90 *property = readableProperty(type, Name(key))) {
                PropertyPusher013513b0 pusher;
                pusher.state = state;
                pusher.object = object;
                pusher.property = property;
                pusher.element = -1;
                FUN_013513b0(property, object, &pusher);
                return 1;
            }
        }
    }
    return 0;
}
