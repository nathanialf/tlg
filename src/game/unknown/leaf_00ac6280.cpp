/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae478.h"
#include "tlg_game_object016b3730.h"
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: what the object at 0x57c9390 holds at +0x38, +0x900 and
 * +0x50 (leaf_00ad1c10.cpp's chain): two objects at +0x18 and +0x20, each
 * with the object the mode's start posts to at +0x28 */
struct Target00ac6280 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *object28; /* +0x28 */
};

struct Member057c9390_38_900_50_ac6280 { /* derived name */
    u8 unknown0[0x18];
    Target00ac6280 *unknown18; /* +0x18 */
    Target00ac6280 *unknown20; /* +0x20 */
};

struct Member057c9390_38_900_ac6280 { /* derived name */
    u8 unknown0[0x50];
    Member057c9390_38_900_50_ac6280 *unknown50; /* +0x50 */
};

struct Member057c9390_38_ac6280 { /* derived name */
    u8 unknown0[0x900];
    Member057c9390_38_900_ac6280 *unknown900; /* +0x900 */
};

struct Object057c9390_ac6280 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38_ac6280 *unknown38; /* +0x38 */
};

extern Object057c9390_ac6280 *D_57c9390;

extern const Type00503fb0 *D_581b040;   /* derived name: the type "CloneMaterialExt" */
extern const Name D_57d6c4c;            /* derived name */
extern const Name D_57d6b8c;            /* derived name */
extern const Entry0582ba10 D_582ba10[]; /* derived name */

Object016b85e0 *FUN_0045bad0(SimpleSoldierAi2Ext *soldier);                  /* derived name */
void FUN_0045bc50(SimpleSoldierAi2Ext *soldier);                             /* derived name */
void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */
void FUN_0048af30(Object016b9108 *object, bool on, int unknown);             /* derived name */
void FUN_0048fc20(Object016b85e0 *entity);                                   /* derived name */
void FUN_00ad7ec0(const Object016b9108 *from, const Object016b9108 *to,
                  int value); /* derived name */

/* derived name: the soldier the mode acts on, read again at every ask, as slot 7 reads it
 * (leaf_00ac7130.cpp) */
static inline SimpleSoldierAi2Ext *soldierOf(const Mode016b3730 *self)
{
    return static_cast<SimpleSoldierAi2Ext *>(self->owner->owner);
}

/* derived names: slot 5 of the mode at 0x16b3730, its start: the soldier's
 * position and direction kept, the mode's fields reset, the soldier's
 * order (+0x390) named in a message, the ramp of the node's cloned material settled,
 * the node switched on or off by the order's flag at +0x34, the mode's
 * entry looked up by the order's key (or its kind's) unless the two flags
 * differ, and the two targets of the world told of the soldier */
void FUN_00ac6280(Mode016b3730 *self) /* derived name */
{
    /* one read (rbx, 0xac6295), kept to the end */
    SimpleSoldierAi2Ext *soldier = soldierOf(self);
    soldier->unknown348->stand(soldier->pos, soldier->time520);
    soldier->position = soldier->pos;
    soldier->unknown270 = soldier->dirXZ;
    self->unknown24 = 0;
    self->unknown20 = -1.0f;
    self->entry = 0;
    self->unknown28 = false;
    if (FUN_0045bad0(soldier))
        FUN_0045bc50(soldier);
    const State004590c0 *order = soldier->state390;
    if (!order)
        return;
    FUN_004a6bf0(D_57d6c4c, D_57d6b8c, soldier->node->name);
    const bool differ = (order->unknown2e != 0) != (soldier->unknown9dc != 0);
    if (Object016b85e0 *node = FUN_0045bad0(soldier)) {
        if (Object016ae478 *clone = static_cast<Object016ae478 *>(node->component(D_581b040))) {
            if (MaterialDefinition *material = clone->held60.get()) {
                material->incidenceAngleRampIntensity = 0.001f;
                material->incidenceAngleRampRange = 0.0f;
                material->incidenceAngleYupCutoff = 0.0f;
            }
        }
    }
    /* the two calls stand once a side of the difference (0xac6409 and
     * 0xac6419, 0xac642a and 0xac643a), the flag tested in each */
    if (differ) {
        if (order->unknown34)
            FUN_0048af30(soldier->node, false, 0);
        else
            FUN_0048af30(soldier->node, true, 0);
        FUN_0048fc20(soldierOf(self)->node);
    } else {
        if (order->unknown34)
            FUN_0048af30(soldier->node, false, 0);
        else
            FUN_0048af30(soldier->node, true, 0);
        FUN_0048fc20(soldierOf(self)->node);
        int key = order->key;
        if (key < 0) {
            if (!soldierOf(self)->unknown358)
                key = -1;
            else if (order->kind == 10)
                key = 100;
            else if (order->kind == 9)
                key = 101;
        }
        if (key >= 0) {
            /* by its index: the entry found is tested again after it is stored (0xac655e jumps
             * back to the test at 0xac64a8) */
            for (int i = 0; D_582ba10[i].key != -1; ++i) {
                if (D_582ba10[i].key == key) {
                    self->entry = &D_582ba10[i];
                    break;
                }
            }
        }
    }
    if (self->entry)
        self->unknown24 = self->entry->value;
    soldier->unknown48c = true;
    if (order->unknown32) {
        Target00ac6280 *target = D_57c9390->unknown38->unknown900->unknown50->unknown18;
        if (target && target->object28)
            FUN_00ad7ec0(soldier->unknownd68, target->object28, 4);
    }
    if (order->unknown33) {
        Target00ac6280 *target = D_57c9390->unknown38->unknown900->unknown50->unknown20;
        if (target && target->object28)
            FUN_00ad7ec0(soldier->unknownd68, target->object28, 4);
    }
}
