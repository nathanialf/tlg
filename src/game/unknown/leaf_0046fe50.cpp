/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_trophysetting.h"

/* derived names: the script C function "Soldier_TROPHY_IncCount_PulseDefeat"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x223590): reads
 * its first argument as an object through FUN_00c8c290 with a reader of the
 * frame (as leaf_0046f650.cpp's); unless it is a node of the type D_5939080
 * points to (or one derived from it) whose first component of the type
 * D_57d4a68 points to has its int at +0x480 set, the pulse defeats are
 * counted as leaf_00ad11a0.cpp's FUN_00ad2d70 counts them; returns 0 (no
 * results). The C function's own name is unknown. */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

/* derived names: the component of the type D_57d4a68 points to, as far as
 * this function reads it: an int at +0x480 (FUN_00ace7a0 acts for 1 to 5) */
struct Component0046fe50 : Component00503fb0 { /* derived name */
    u8 unknown34[0x44c];
    int unknown480; /* +0x480 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

struct Trophies00cb5f90; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xf68];
    Trophies00cb5f90 *unknownf68;
};

extern Object057c9390 *D_57c9390;
extern Object05938c40 *D_5938c40;
extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00cb5f90(Trophies00cb5f90 *member, const char *name);              /* derived name */
void FUN_00a1cd10(const char *name, int progress);                          /* derived name */
void FUN_00a26130(Object016b1c18 *member);                                  /* derived name */

int FUN_0046fe50(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5939080)) {
        Component0046fe50 *component = static_cast<Component0046fe50 *>(
            static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68));
        if (component && component->unknown480 != 0)
            return 0;
    }
    Object016ce308 *counts = D_57c9390->unknown108->PerpetualData.get();
    int count = ++counts->soldierPulseKill;
    if (count >= FUN_00a285e0()->soldierPulseKill)
        FUN_00cb5f90(D_5938c40->unknownf68, "TROPHY_Pulse_Soldier_Defeat");
    FUN_00a1cd10("TROPHY_Pulse_Soldier_Defeat", counts->soldierPulseKill);
    FUN_00a26130(D_57c9390->unknown108);
    return 0;
}
