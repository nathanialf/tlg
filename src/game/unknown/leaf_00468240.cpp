/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "Soldier_SetArmorMaterial"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x222fe4): reads
 * its first argument as an object through FUN_00c8c290 with a reader of the
 * frame (as leaf_0046f650.cpp's); when it is a node of the type D_5939080
 * points to (or one derived from it) with a component of the type D_57d4a68
 * points to whose record at +0x390 is there, the component is handed to
 * FUN_0048e180 with 1 when the record's flag at +0x31 is set and bit 0 of
 * the byte at +0x205 of the game's settings is too, or when the flag is
 * clear and the record's int at +0x48 is 4; returns 0 (no results). The C
 * function's own name is unknown. */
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

/* derived names: the record at +0x390 of the component */
struct Record00468240 { /* derived name */
    u8 unknown0[0x31];
    bool unknown31; /* +0x31 */
    u8 unknown32[0x16];
    int unknown48; /* +0x48 */
};

/* derived names: the component of the type D_57d4a68 points to, as far as
 * this function reads it: the record at +0x390 */
struct Component00468240 : Component00503fb0 { /* derived name */
    u8 unknown8c[0x304];
    Record00468240 *unknown390; /* +0x390 */
};

/* derived names: the object the pointer at 0x57c9390 holds, its settings
 * reached through +0x38 and +0x900: bit 0 of the byte at +0x205 */
struct Settings057c9390 { /* derived name */
    u8 unknown0[0x205];
    u8 flags205; /* +0x205 */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Settings057c9390 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;
extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_0048e180(Component00503fb0 *component, int unknown);               /* derived name */

int FUN_00468240(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5939080)) {
        Component00468240 *component = static_cast<Component00468240 *>(
            static_cast<Object016b85e0 *>(object)->findComponent(D_57d4a68));
        if (component) {
            if (Record00468240 *record = component->unknown390) {
                bool setting = D_57c9390->unknown38->unknown900->flags205 & 1;
                if ((setting && record->unknown31) ||
                    (!record->unknown31 && record->unknown48 == 4))
                    FUN_0048e180(component, 1);
            }
        }
    }
    return 0;
}
