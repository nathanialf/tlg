/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_object00abf490.h"
#include "tlg_game_object016ae478.h"
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: what the object at 0x57c9390 holds at +0x38 and +0x900 (leaf_00ac6280.cpp's
 * chain), tested here and not read */
struct Member057c9390_38_ac2b90 { /* derived name */
    u8 unknown0[0x900];
    void *unknown900; /* +0x900 */
};

struct Object057c9390_ac2b90 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38_ac2b90 *unknown38; /* +0x38 */
};

extern Object057c9390_ac2b90 *D_57c9390;

/* derived names: the soldier's mode once it is dead, one of the states FUN_00abf490 builds, as its
 * start writes it and FUN_00ac2ea0, its step, reads it */
struct Mode00ac2b90 { /* derived name */
    u8 unknown0[0x8];
    Object00abf490 *owner; /* +0x8 */
    u8 unknown10[0x4];
    float time;      /* +0x14: since the start (FUN_00ac2ea0, 0xac2f46) */
    bool unknown18;  /* +0x18 */
    float unknown1c; /* +0x1c: -1.0f when the mode starts */
    bool unknown20;  /* +0x20 */
};

extern const Type00503fb0 *D_581b040; /* derived name: the type "CloneMaterialExt" */
extern const Name D_57d4f60;          /* derived name: the subtype of a soldier without one */
extern const Name D_57d5304;          /* derived name: the key of a soldier's subtype record */
extern const Name D_57d6b88;          /* derived name (leaf_004af420.cpp) */
extern const Name D_57d6cdc;          /* derived name */
extern const Name D_57d6d38;          /* derived name: the key looked up (leaf_00accd20.cpp) */

void FUN_00455180(Object016b85e0 *root);                                     /* derived name */
void FUN_0045ccb0(SimpleSoldierAi2Ext *soldier, int mode, int value);        /* derived name */
void FUN_0045e3a0(Object016b85e0 *root);                                     /* derived name */
void FUN_00456ac0(SimpleSoldierAi2Ext *soldier);                             /* derived name */
Object016b85e0 *FUN_0045bad0(SimpleSoldierAi2Ext *soldier);                  /* derived name */
void FUN_0048dec0(SimpleSoldierAi2Ext *soldier, int state);                  /* derived name */
void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */
void FUN_004bc570(unsigned soldier, int state, bool force);                  /* derived name */

/* derived name: the soldier the mode acts on, read again at every ask (leaf_00ac6280.cpp) */
static inline SimpleSoldierAi2Ext *soldierOf(const Mode00ac2b90 *self)
{
    return static_cast<SimpleSoldierAi2Ext *>(self->owner->owner);
}

/* derived name: the soldier's name at +0x39c, or its subtype where that is empty (0xac2e17 to
 * 0xac2e48 and 0xac2e4d to 0xac2e77) */
static inline unsigned nameOf(const SimpleSoldierAi2Ext *soldier)
{
    unsigned index = soldier->name39c.index;
    if (!index) {
        const GameObjectExt *record = FUN_002a45c0(soldier->node, &D_57d5304, 1);
        index = (record == 0 ? D_57d4f60 : record->name58).index;
    }
    return index;
}

/* derived names: the mode's start: its fields reset; with the world's object at +0x900 there, by how
 * the soldier died (its int at +0x47c) its parts are let go and the ramp of its cloned material is
 * settled; then the soldier's name is handed on with the state 3 */
void FUN_00ac2b90(Mode00ac2b90 *self) /* derived name */
{
    self->unknown18 = false;
    self->unknown1c = -1.0f;
    self->unknown20 = false;
    if (D_57c9390->unknown38->unknown900) {
        SimpleSoldierAi2Ext *soldier = soldierOf(self);
        if (soldier->unknown47c == 7 || soldier->unknown47c == 6) {
            FUN_0045ccb0(soldierOf(self), 0, 1);
            FUN_00455180(soldierOf(self)->node);
            FUN_0045e3a0(soldierOf(self)->node);
            FUN_00456ac0(soldierOf(self));
            if (Object016b85e0 *node = FUN_0045bad0(soldierOf(self))) {
                if (Object016ae478 *clone =
                        static_cast<Object016ae478 *>(node->component(D_581b040))) {
                    if (MaterialDefinition *material = clone->held60.get()) {
                        material->incidenceAngleRampIntensity = 20.0f;
                        material->incidenceAngleRampRange = 6.0f;
                        material->incidenceAngleYupCutoff = 0.1f;
                    }
                }
            }
        } else if (soldier->unknown47c == 8) {
            FUN_0048dec0(soldier, 1);
        } else {
            FUN_0045ccb0(soldier, 0, 0);
            FUN_00455180(soldierOf(self)->node);
            FUN_0045e3a0(soldierOf(self)->node);
            FUN_00456ac0(soldierOf(self));
            if (Object016b85e0 *node = FUN_0045bad0(soldierOf(self))) {
                if (Object016ae478 *clone =
                        static_cast<Object016ae478 *>(node->component(D_581b040))) {
                    if (MaterialDefinition *material = clone->held60.get()) {
                        material->incidenceAngleRampIntensity = 20.0f;
                        material->incidenceAngleRampRange = 6.0f;
                        material->incidenceAngleYupCutoff = 0.1f;
                    }
                }
            }
            FUN_0048dec0(soldierOf(self), 1);
            if (Object016b85e0 *node = soldierOf(self)->node) {
                if (const GameObjectExt *record = FUN_002a45c0(node, &D_57d6d38, 1))
                    FUN_004a6bf0(D_57d6cdc, D_57d6b88, record->name58);
            }
        }
    }
    const SimpleSoldierAi2Ext *soldier = soldierOf(self);
    if (soldier->unknown49b && nameOf(soldier))
        FUN_004bc570(nameOf(soldier), 3, false);
}
