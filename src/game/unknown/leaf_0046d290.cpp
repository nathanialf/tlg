/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks_string.h"

/* derived names: a script C function: when the object its first argument
 * holds is a node of the type D_5939080 points to (or one derived from it)
 * with a soldier, the component of the type D_57d4a68 points to, pushes the
 * soldier's subtype as a string and returns 1, else returns 0. The subtype
 * is leaf_0046d150.cpp's: the soldier's own name at +0x39c, else the name
 * at +0x58 of the record FUN_002a45c0 finds for the key at 0x57d5304 in its
 * node, else the name at 0x57d4f60. */
struct Record002a45c0 { /* derived name */
    u8 unknown0[0x58];
    Name name; /* +0x58 */
};

struct Soldier0046d290 : Component00503fb0 { /* derived name: leaf_0046d150.cpp's Soldier0046d150 */
    u8 unknown8c[0x310];
    Name subtype; /* +0x39c */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the soldier's type */
extern const Name D_57d5304;    /* derived name: the key of a soldier's subtype record */
extern const Name D_57d4f60;    /* derived name: the subtype of a soldier without one */

Record002a45c0 *FUN_002a45c0(Object016b85e0 *node, const Name *key,
                             int unknown2); /* derived name */

/* derived name: the index of the soldier's subtype in the name table: its
 * own name's, read once and tested (`mov eax, [rcx+0x39c]; test eax, eax;
 * jne`), else its record's or the default's */
static inline unsigned subtypeOf(const Soldier0046d290 *soldier)
{
    unsigned index = soldier->subtype.index;
    if (index == 0) {
        const Record002a45c0 *record = FUN_002a45c0(soldier->node, &D_57d5304, 1);
        index = (record ? record->name : D_57d4f60).index;
    }
    return index;
}

int FUN_0046d290(lua_State *state) /* derived name */
{
    Object016b9108 *object = nodeArgument(state);
    if (!object)
        return 0;
    const Soldier0046d290 *soldier =
        static_cast<Soldier0046d290 *>(static_cast<Object016b85e0 *>(object)->component(D_57d4a68));
    if (!soldier)
        return 0;
    const NameTableEntry017ac870 &entry = D_17ac870[subtypeOf(soldier)];
    FUN_013aacc0(state, entry.string0, entry.length14);
    return 1;
}
