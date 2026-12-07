/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_record006df470.h"

/* derived names: a script C function: pushes the node of the component at
 * +0x18 of the member at +0x50 of the mission (the object at +0x900 of the
 * game's member at +0x38) when that node's component of the type D_5814678
 * points to has its record at +0x2300 set and holding the node the first
 * argument holds (else nil), then whether the mission's name at +0xe8 is the
 * name of that node's component of the type D_57d4a68 points to (the node
 * taken as it is, not tested). Returns 2. */
struct Member00468c40_50 { /* derived name */
    u8 unknown0[0x18];
    Component00503fb0 *unknown18; /* +0x18 */
};

struct Mission00468c40 { /* derived name */
    u8 unknown0[0x50];
    Member00468c40_50 *unknown50; /* +0x50 */
    u8 unknown58[0x90];
    Name namee8; /* +0xe8 */
};

struct Member00468c40 { /* derived name */
    u8 unknown0[0x900];
    Mission00468c40 *unknown900; /* +0x900 */
};

struct Game00468c40 { /* derived name */
    u8 unknown0[0x38];
    Member00468c40 *unknown38; /* +0x38 */
};

struct Component00468c40 : Component00503fb0 { /* derived name */
    u8 unknown34[0x22cc];
    Record006df470 unknown2300; /* +0x2300 */
};

extern Game00468c40 *D_57c9390; /* derived name */
extern Type00503fb0 *D_5814678; /* derived name: the holding component's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the named component's type */

// NONMATCHING: in a mini with func_00503fb0.cpp 130/146 at 543 bytes: only the registers of the
// second component lookup's loop (count, index and found in eax, ecx, edx where the base has ecx,
// edx, eax); the comparison's operand order does not move it
int FUN_00468c40(lua_State *state) /* derived name */
{
    Object016b9108 *object = nodeArgument(state);
    Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
    Object016b85e0 *holder = 0;
    if (object) {
        Mission00468c40 *mission = D_57c9390->unknown38->unknown900;
        if (Component00503fb0 *held = mission->unknown50->unknown18) {
            if (Object016b85e0 *owner = held->node) {
                Component00468c40 *component =
                    static_cast<Component00468c40 *>(owner->component(D_5814678));
                if (component && component->unknown2300.unknown0) {
                    Object016b9108 *rider = component->unknown2300.object.get();
                    if (rider && rider == object)
                        holder = owner;
                }
            }
        }
    }
    FUN_00c89360(state, holder);
    Component00503fb0 *named = node->component(D_57d4a68);
    pushBoolean(state,
                named && D_57c9390->unknown38->unknown900->namee8 == named->Object016b9108::name);
    return 2;
}
