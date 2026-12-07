/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: the script C function "Sound_RefreshSource" (its usage
 * "Sound_RefreshSource()"; FUN_00a44ab0's registration through FUN_00c87e30,
 * lea at 0xa44aed): for each source in the list at +0xc8 of the object the
 * pointer at 0x5827b50 holds (linked through +0x238), the points at +0x120
 * of the source's nodes (+0x280, their count at +0x288) are copied into a
 * local array of twenty and given to the source's component of the type the
 * pointer at 0x5833be8 holds (FUN_00d5ccb0); no results. The types are not
 * traced beyond these fields. */
struct Entry00d5ccb0 { /* derived name: one point as FUN_00d5ccb0 copies it */
    Float4A point;
};

/* the component FUN_00d5ccb0 sets the points of */
struct Object00d5ccb0 : public Component00503fb0 { /* derived name */
    u8 unknown34[0x58];
};

void FUN_00d5ccb0(Object00d5ccb0 *self, u32 count, const Entry00d5ccb0 *entries); /* derived name */

class Source00a44df0 : public Object016b85e0 /* derived name */
{
  public:
    Source00a44df0 *next; /* +0x238 */
    u8 unknown240[0x40];
    Object016b85e0 **nodes; /* +0x280 */
    int nodeCount;          /* +0x288 */
};

struct Object05827b50 { /* derived name */
    u8 unknown0[0xc8];
    Source00a44df0 *sources; /* +0xc8 */
};

extern Object05827b50 *D_5827b50;
extern Type00503fb0 *D_5833be8; /* derived name */

int FUN_00a44df0(lua_State *state) /* derived name */
{
    Source00a44df0 *source = D_5827b50->sources;
    while (source) {
        Source00a44df0 *next = source->next;
        if (Component00503fb0 *component = source->component(D_5833be8)) {
            int count = source->nodeCount;
            Object016b85e0 **nodes = source->nodes;
            Entry00d5ccb0 points[20];
            for (int i = 0; i < count; ++i)
                points[i].point = nodes[i]->unknown120;
            FUN_00d5ccb0(static_cast<Object00d5ccb0 *>(component), count, points);
        }
        source = next;
    }
    return 0;
}
