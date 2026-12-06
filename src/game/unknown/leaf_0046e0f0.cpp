/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_counted004b5ff0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks_string.h"

/* derived names: a script C function: reads its first argument as an object
 * through FUN_00c8c290; when it is a component of the type D_57d4a68 points
 * to (or one derived from it) whose int at +0x30 is not zero, the object at
 * its +0x350 fills a list of 24-byte entries (FUN_004b5960) and the list is
 * pushed as an array of tables, each with its entry's two names, two floats
 * and three flags under seven keys; returns 1, else 0. */
struct Component0046e0f0 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x350 - sizeof(Component00503fb0)];
    Holder004b5760 *holder350; /* +0x350 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

extern const char D_14b29d8[5];  /* derived name: the key of the first name */
extern const char D_15a733f[6];  /* derived name: the key of the first float */
extern const char D_15a7380[10]; /* derived name: the key of the second float */
extern const char D_156bce3[10]; /* derived name: the key of the first flag */
extern const char D_156bced[15]; /* derived name: the key of the second flag */
extern const char D_156e385[5];  /* derived name: the key of the third flag */

// Equal in the module, not alone: with FUN_004b5960's body there (leaf_004b5960.cpp) its parameter is
// not captured, so the entries' block stays in a register across the loop's calls and the count
// across the destructor's releases. The array is the one with an int of its own at +0x14
// (`mov dword [rbp-0x3c], 0` after the owner's index).
int FUN_0046e0f0(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state, D_57d4a68);
    if (!object)
        return 0;
    Component0046e0f0 *component = static_cast<Component0046e0f0 *>(object);
    if (component->unknown30 == 0)
        return 0;
    Array002e2940<Entry0046e0f0> entries;
    FUN_004b5960(component->holder350, &entries);
    const int count = entries.size();
    FUN_00d91880(state, count, 0);
    for (int i = 0; i < count; ++i) {
        const Entry0046e0f0 &entry = entries[i];
        pushInteger(state, i + 1);
        FUN_00d91880(state, 0, 6);
        PUSH_KNOWN_STRING(state, D_14b29d8);
        FUN_013aacc0(state, entry.name0.string(), entry.name0.length());
        setTable(state);
        PUSH_KNOWN_STRING(state, D_14b2cd2);
        FUN_013aacc0(state, entry.name4.string(), entry.name4.length());
        setTable(state);
        PUSH_KNOWN_STRING(state, D_15a733f);
        pushNumber(state, entry.place10.x);
        setTable(state);
        PUSH_KNOWN_STRING(state, D_15a7380);
        pushNumber(state, entry.place10.y);
        setTable(state);
        PUSH_KNOWN_STRING(state, D_156bce3);
        pushBoolean(state, entry.flaga);
        setTable(state);
        PUSH_KNOWN_STRING(state, D_156bced);
        pushBoolean(state, entry.flagb);
        setTable(state);
        PUSH_KNOWN_STRING(state, D_156e385);
        pushBoolean(state, entry.flagc);
        setTable(state);
        setTable(state);
    }
    return 1;
}
