/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016b3730.h"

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

/* derived names: the component of the type at 0x581b040 (Object016ae478,
 * tlg_game_object016ae478.h) as func_0088b4e0.cpp reads it: the object its
 * reference at +0x60 holds, three floats of which the mode's start sets */
struct Held0581b040_60 { /* derived name */
    u8 unknown0[0xbc];
    float unknownbc; /* +0xbc */
    u8 unknownc0[0x4];
    float unknownc4; /* +0xc4 */
    float unknownc8; /* +0xc8 */
};

struct Component0581b040 { /* derived name */
    u8 unknown0[0x60];
    Held0581b040_60 *held60; /* +0x60 */
};

extern const Type00503fb0 *D_581b040;   /* derived name: the component's type */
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

/* derived names: slot 5 of the mode at 0x16b3730, its start: the soldier's
 * position and direction kept, the mode's fields reset, the soldier's
 * order (+0x390) named in a message, the node's camera component settled,
 * the node switched on or off by the order's flag at +0x34, the mode's
 * entry looked up by the order's key (or its kind's) unless the two flags
 * differ, and the two targets of the world told of the soldier */
// NONMATCHING: 717 bytes for 739, 137 of 188 instructions alike (round 2544C, in a mini): the base reads
// the soldier once (rbx, 0xac6295) where this build reads it twice, for the soldier and for the
// component; it leaves the entry's store behind the function's end (0xac655a) and ends in a jump to
// FUN_00ad7ec0 (0xac6546)
void FUN_00ac6280(Mode016b3730 *self) /* derived name */
{
    Soldier016b3730 *soldier = self->soldier();
    SimpleSoldierAi2Ext *component = static_cast<SimpleSoldierAi2Ext *>(self->owner->owner);
    soldier->part348->set(soldier->pos, soldier->unknown520);
    soldier->unknown260 = soldier->pos;
    soldier->unknown270 = soldier->dirXZ;
    self->unknown24 = 0;
    self->unknown20 = -1.0f;
    self->entry = 0;
    self->unknown28 = false;
    if (FUN_0045bad0(component))
        FUN_0045bc50(component);
    Order016b3730 *order = soldier->order;
    if (!order)
        return;
    FUN_004a6bf0(D_57d6c4c, D_57d6b8c, soldier->node->name);
    const bool differ = (order->unknown2e != 0) != (soldier->unknown9dc != 0);
    if (Object016b85e0 *node = FUN_0045bad0(component)) {
        Component0581b040 *camera =
            reinterpret_cast<Component0581b040 *>(node->component(D_581b040));
        if (camera) {
            if (Held0581b040_60 *held = camera->held60) {
                held->unknownbc = 0.001f;
                held->unknownc4 = 0.0f;
                held->unknownc8 = 0.0f;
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
        FUN_0048fc20(self->soldier()->node);
    } else {
        if (order->unknown34)
            FUN_0048af30(soldier->node, false, 0);
        else
            FUN_0048af30(soldier->node, true, 0);
        FUN_0048fc20(self->soldier()->node);
        int key = order->key;
        if (key < 0) {
            if (!self->soldier()->unknown358)
                key = -1;
            else if (order->kind == 10)
                key = 100;
            else if (order->kind == 9)
                key = 101;
        }
        if (key >= 0) {
            for (const Entry0582ba10 *entry = D_582ba10; entry->key != -1; ++entry) {
                if (entry->key == key) {
                    self->entry = entry;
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
