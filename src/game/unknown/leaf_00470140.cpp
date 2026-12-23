/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the parts of the component of the type D_57d4a68 points to
 * that this reads, as leaf_00ad11a0.cpp's Component057d4a68 lays them out */
struct Slot00470140 { /* derived name: leaf_00ad11a0.cpp's Slot057d4a68_378 */
    int index;        /* +0x0 */
    u8 unknown4[0x20];
    int state24; /* +0x24: 2 once ended */
};

struct Part00470140_378 { /* derived name */

    /* whether the slot that ended last is the one of this index (3 at
     * 0x442646, 14 at 0xaaff76) */
    bool hasEnded(int index) const /* derived name */
    {
        bool result = false;
        if (endeda0 && endeda0->state24 == 2 && endeda0->index == index)
            result = true;
        return result;
    }

    u8 unknown0[0xa0];
    Slot00470140 *endeda0; /* +0xa0: the slot that ended last */
};

struct Part00470140_340 { /* derived name */
    u8 unknown0[0x24];
    Name unknown24; /* +0x24 */
};

struct Record00470140 { /* derived name */
    u8 unknown0[0x10];
    int kind10; /* +0x10 */
};

struct Part00470140_370 { /* derived name */
    u8 unknown0[0x78];
    Record00470140 *unknown78; /* +0x78 */
};

struct Component00470140 : Object01343880 { /* derived name */
    u8 unknown34[0x308];
    Part00470140_340 *part340; /* +0x340 */
    u8 unknown348[0x28];
    Part00470140_370 *part370; /* +0x370 */
    Part00470140_378 *part378; /* +0x378 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern const Name D_57d5630;    /* derived name */

/* derived names: a script C function: pushes whether the component of the
 * object its first argument holds has its last ended slot of index 14
 * ended, or else has the name D_57d5630 at its part at +0x340 and a record
 * of kind 3 or 4 at its part at +0x370; false without a component. Returns
 * 1. */
int FUN_00470140(lua_State *state) /* derived name */
{
    bool result = false;
    Object016b9108 *object = nodeArgument(state);
    Component00470140 *component =
        object ? static_cast<Component00470140 *>(
                     static_cast<Object016b85e0 *>(object)->component(D_57d4a68))
               : 0;
    if (component) {
        if (component->part378->hasEnded(14))
            result = true;
        else if (component->part340->unknown24 == D_57d5630) {
            const Record00470140 *record = component->part370->unknown78;
            result = record && (unsigned)(record->kind10 - 3) < 2;
        }
    }
    pushBoolean(state, result);
    return 1;
}
