/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

struct Owner002a45c0; /* derived name (leaf_00accd20.cpp) */

struct Record002a45c0 /* derived name */
{
    u8 unknown0[0x58];
    Name name; /* +0x58 */
};

/* derived names: the component of the type D_57d4a68 points to, as far as
 * FUN_0046a5c0 uses it: its owner at +0x28 (leaf_00accd20.cpp's) and a
 * flag at +0x488 */
struct Component0046a5c0 { /* derived name */
    u8 unknown0[0x28];
    Owner002a45c0 *owner28; /* +0x28 */
    u8 unknown30[0x458];
    bool unknown488; /* +0x488 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern const Name D_57d6d38;    /* derived name: the key looked up (leaf_00accd20.cpp) */
extern const Name D_57d6ce4;    /* derived name */
extern const Name D_57d6b88;    /* derived name (leaf_004af420.cpp) */

void FUN_00489c30(const char *part, Owner002a45c0 *owner); /* derived name: leaf_004a6d50.cpp */
Record002a45c0 *FUN_002a45c0(Owner002a45c0 *owner, const Name *key,
                             int unknown2);                                  /* derived name */
void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */

/* derived name: a script C function: the first argument's node (null unless
 * of the type D_5939080 points to or one derived from it) is asked for its
 * component of the type D_57d4a68 points to; with one, its flag at +0x488
 * is set, with a second argument FUN_00489c30 posts that string for the
 * owner at +0x28, and when the owner holds a record of the key at
 * 0x57d6d38 the names at 0x57d6ce4 and 0x57d6b88 and the record's name go
 * to FUN_004a6bf0. Returns 0. */
int FUN_0046a5c0(lua_State *state) /* derived name */
{
    const int count = argumentCount(state);
    Object016b9108 *object = objectArgument(state);
    Object016b85e0 *node =
        static_cast<Object016b85e0 *>(object && object->isKindOf(D_5939080) ? object : 0);
    if (Component0046a5c0 *component =
            reinterpret_cast<Component0046a5c0 *>(node->component(D_57d4a68))) {
        component->unknown488 = true;
        if (count > 1) {
            HksObject *value = state->base + 1;
            FUN_00489c30(value < state->top ? FUN_00db6b20(state, value, 0) : 0,
                         component->owner28);
        }
        if (Owner002a45c0 *owner = component->owner28) {
            if (Record002a45c0 *record = FUN_002a45c0(owner, &D_57d6d38, 1))
                FUN_004a6bf0(D_57d6ce4, D_57d6b88, record->name);
        }
    }
    return 0;
}
