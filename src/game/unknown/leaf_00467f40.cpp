/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks_string.h"

/* derived names: a script C function: with two arguments or more, the
 * record the settings' table maps the second argument's name to (or, where
 * it maps none, the record of the name D_57d71b8); with fewer, the record
 * at +0x390 of the first component of the type D_57d4a68 points to of the
 * node the first argument holds. The record gives a mode (its int at +0x48,
 * or where its flag at +0x31 is set 4 with bit 0 of the settings' byte at
 * +0x205 and 1 without), no record 0; the name of the mode (the table at
 * 0x16a9f30 for 0 to 4, else D_57d7148) is pushed as a string, "A" for the
 * empty name. Returns 1. */
struct Record00467f40 { /* derived name */
    u8 unknown0[0x31];
    bool unknown31; /* +0x31 */
    u8 unknown32[0x16];
    int unknown48; /* +0x48 */
};

/* a node of the records' table: the key a name's index, 64 chains picked by
 * its low six bits */
struct RecordNode00467f40 {   /* derived name */
    unsigned key;             /* +0x0 */
    Record00467f40 *record;   /* +0x8 */
    RecordNode00467f40 *next; /* +0x10 */
};

struct Settings00467f40 { /* derived name */
    u8 unknown0[0x68];
    RecordNode00467f40 **chains; /* +0x68 */
    u8 unknown70[0x195];
    u8 flags205; /* +0x205 */

    Record00467f40 *record(const Name &name) const /* derived name */
    {
        for (RecordNode00467f40 *node = chains[name.index & 0x3f]; node; node = node->next)
            if (node->key == name.index)
                return node->record;
        return 0;
    }

    int mode(const Record00467f40 *record) const /* derived name */
    {
        if (flags205 & 1) {
            if (record->unknown31)
                return 4;
            return record->unknown48;
        } else {
            if (record->unknown31)
                return 1;
            return record->unknown48;
        }
    }
};

struct World00467f40 { /* derived name */
    u8 unknown0[0x900];
    Settings00467f40 *settings; /* +0x900 */
};

struct Game00467f40 { /* derived name */
    u8 unknown0[0x38];
    World00467f40 *world; /* +0x38 */
};

struct Component00467f40 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x390 - sizeof(Component00503fb0)];
    Record00467f40 *record; /* +0x390 */
};

extern Game00467f40 *D_57c9390;
extern Type00503fb0 *D_57d4a68;        /* derived name: the component's type */
extern Name D_57d71b8;                 /* derived name: the default record's name */
extern Name D_57d7148;                 /* derived name: the name of an unknown mode */
extern const Name *const D_16a9f30[5]; /* derived name: the modes' names */
extern const char D_15bf4e6[2];

// Equal in the module, not alone (the walk of func_00503fb0.cpp and FUN_004a9300's body). The mode
// branches on the settings' bit first, each arm testing the record's flag: a select of 4 or 1 tested
// after it is one `lea`, where the base threads each arm's constant past `cmp ebx, 4`.
int FUN_00467f40(lua_State *state) /* derived name */
{
    int mode = 0;
    if (argumentCount(state) >= 2) {
        Name name = nameArgument(state, 2);
        Settings00467f40 *settings = D_57c9390->world->settings;
        if (Record00467f40 *record = settings->record(name))
            mode = settings->mode(record);
        else if (Record00467f40 *fallback = settings->record(D_57d71b8))
            mode = settings->mode(fallback);
    } else if (Object016b9108 *object = nodeArgument(state)) {
        Component00467f40 *component = static_cast<Component00467f40 *>(
            static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
        if (component && component->record)
            mode = D_57c9390->world->settings->mode(component->record);
    }
    const Name &modeName = (unsigned)mode <= 4 ? *D_16a9f30[mode] : D_57d7148;
    pushString(state, modeName.length() ? modeName.string() : D_15bf4e6);
    return 1;
}
