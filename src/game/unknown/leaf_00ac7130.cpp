/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_object016b3730.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_simplesoldierai2ext.h"

extern const Name D_57d5304; /* derived name: the key of a soldier's subtype record */
extern const Name D_57d4f60; /* derived name: the subtype of a soldier without one */
extern Name D_582bb20;       /* derived name: the key of the child whose body is set back */
extern const Type00503fb0 *D_5946a58; /* derived name: RigidBodyExt's type */

bool FUN_004590c0(const SimpleSoldierAi2Ext *soldier);           /* derived name */
void FUN_0048af30(Object016b9108 *object, bool on, int unknown); /* derived name */
void FUN_0048fc20(Object016b85e0 *entity);                       /* derived name */
void FUN_004bc570(unsigned soldier, int state, bool force);      /* derived name */

/* derived name: the soldier the mode acts on, read again at every ask */
static inline SimpleSoldierAi2Ext *soldierOf(const Mode016b3730 *self)
{
    return static_cast<SimpleSoldierAi2Ext *>(self->owner->owner);
}

/* derived name: the index of the soldier's subtype, asked twice (0xac7215, 0xac724e): its own
 * name's (0xac7215 loads the value, tests it and hands it on), else the record's, else the one for
 * a soldier without a record. The answer as an index and not as a name is inferred from that load */
static inline unsigned subtypeIndexOf(const SimpleSoldierAi2Ext *soldier)
{
    if (soldier->name39c.index != 0)
        return soldier->name39c.index;
    const GameObjectExt *record = FUN_002a45c0(soldier->node, &D_57d5304, 1);
    return record ? record->name58.index : D_57d4f60.index;
}

/* derived names: slot 7 of the mode at 0x16b3730, its end, given the mode
 * after it: the soldier's name at +0x3b0 released and its node set back, the
 * subtype told of unless the next mode is of kind 10 or 13 (as slot 7 of the
 * mode at 0x16b36e0, leaf_00ac5eb0.cpp), the object at +0xd68 given 4 for a
 * next mode of kind 9 and 1 for any other; then the mass the mode kept
 * (+0x20, negative for none) given back to the body of the node's child that
 * has the record */
void FUN_00ac7130(Mode016b3730 *self, const State00abf750 *next) /* derived name */
{
    if (SimpleSoldierAi2Ext *soldier = soldierOf(self)) {
        soldier->name3b0.release();
        soldier->unknown3b4 = false;
        FUN_0048af30(soldier->node, true, 0);
        if (!FUN_004590c0(soldier)) {
            FUN_0048af30(soldier->node, true, 0);
            FUN_0048fc20(soldierOf(self)->node);
        }
        /* the answer is not read (0xac71df) */
        if (soldier->state390)
            FUN_004590c0(soldier);
        if (next && next->kind != 10 && next->kind != 13) {
            const SimpleSoldierAi2Ext *leaving = soldierOf(self);
            if (leaving->unknown49b && subtypeIndexOf(leaving) != 0)
                FUN_004bc570(subtypeIndexOf(leaving), 2, false);
        }
        if (next && next->kind == 9) {
            if (soldier->unknownd68)
                soldier->unknownd68->unknown294 = 4;
        } else {
            soldier->unknownd68->unknown294 = 1;
        }
    }
    if (self->unknown20 >= 0.0f) {
        if (Object016b85e0 *node = soldierOf(self)->node) {
            Object016b85e0 *found = 0;
            const int count = node->children.size();
            for (int i = 0; i < count; i++) {
                Object016b85e0 *child = node->children.at(i);
                if (FUN_002a45c0(child, &D_582bb20, 0)) {
                    found = child;
                    break;
                }
            }
            if (found) {
                if (RigidBodyExt *body = static_cast<RigidBodyExt *>(found->component(D_5946a58))) {
                    body->setMass(self->unknown20);
                    self->unknown20 = -1.0f;
                }
            }
        }
    }
    if (soldierOf(self)->state390->unknown28 >= 0.0f) {
        /* one read for the test and the store (0xac73e8) */
        SimpleSoldierAi2Ext *soldier = soldierOf(self);
        if (soldier->unknowna84 == 0)
            soldier->unknowna84 = 1;
    }
}
