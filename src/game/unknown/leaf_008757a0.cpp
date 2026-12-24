/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"

/* derived names: the script C function FUN_00874ec0 registers (lea at
 * 0x874fdd, through FUN_00c87e30) under the script name "Guide_SaveData":
 * when the guide (the object the pointer at 0x581e3a8 holds) has entries,
 * the object the name "_guideProgress" (0x15abd27) names, of the type
 * D_5833b80 points to (that type itself), takes the int at +0xc8 of each
 * entry into its array at +0x28 (sized to the count first) and the guide's
 * int at +0x114 at +0x24; returns 0 (no results). The object is not tested
 * for null. The C function's own name is unknown; the classes are not
 * traced. */
struct Entry008757a0 { /* derived name */
    u8 unknown0[0xc8];
    int unknownc8; /* +0xc8 */
};

struct Guide008757a0 { /* derived name */
    u8 unknown0[0x20];
    Entry008757a0 **entries; /* +0x20 */
    int count;               /* +0x28 */
    u8 unknown2c[0xe8];
    int unknown114; /* +0x114 */
};

struct Progress008757a0 : Object016b9108 /* derived name */
{
    int unknown24;               /* +0x24 */
    Array05943280<int> values28; /* +0x28 */

    /* derived name: the guide's entries and its int taken (0x875871 to
     * 0x875927). That it is a function is inferred from the test of the
     * block's tag, kept at 0x8758a3 (ownerOfBlock(), tlg_game_block.h). The
     * entries are read by a signed index, as the base's 64-bit loop does */
    void take(const Guide008757a0 &guide)
    {
        values28.resize(guide.count);
        for (int i = 0; i < guide.count; i++)
            values28.at(i) = guide.entries[i]->unknownc8;
        unknown24 = guide.unknown114;
    }
};

extern Guide008757a0 *D_581e3a8;
extern const char D_15abd27[15];
extern const Type00503fb0 *D_5833b80; /* derived name: the progress object's type */

int FUN_008757a0(lua_State *) /* derived name */
{
    Guide008757a0 *guide = D_581e3a8;
    if (guide->count != 0) {
        Progress008757a0 *progress = findNamedOf<Progress008757a0>(Name(D_15abd27), D_5833b80);
        progress->take(*guide);
    }
    return 0;
}
