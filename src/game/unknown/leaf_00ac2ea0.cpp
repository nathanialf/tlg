/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mode00ac2b90.h"

extern const Name D_57d6b8c; /* derived name: "_soldier" (func_0045f8f0.cpp) */
extern const Name D_57d6b9c; /* derived name: "RequestDelete" (func_0045f8f0.cpp) */
extern const Name D_582b6f4; /* derived name (leaf_00ac31c0.cpp) */

void FUN_00456f30(SimpleSoldierAi2Ext *soldier);                             /* derived name */
void FUN_0045b4e0(const Object016b9108 *object, const Name &third);          /* derived name */
void FUN_0048d080(Object016b85e0 *node);                                     /* derived name */
void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */
/* derived name: something made where the soldier's node is, by a kind (0 and 2 here) */
void FUN_0048d450(Soldiers057c9390_ac2b90 *soldiers, Object016b85e0 *node, int kind);

/* derived names: the dead mode's step: by how the soldier died (its int at +0x47c) and the time
 * since, the name at 0x582b6f4 is posted for its node once, and in the end its node's deletion is
 * requested; where it died the way 8, FUN_0048d450 is called only near the character at +0x8 */
// NONMATCHING: 748 bytes against 784, 159 of 179 instructions in place (round 2780C, a mini): the
// time and the soldier tested in the other order (0xac2ecd), the way 9's node tested once (0xac2fb9)
void FUN_00ac2ea0(Mode00ac2b90 *self) /* derived name */
{
    const SimpleSoldierAi2Ext *dead = soldierOf(self);
    switch (dead->unknown47c) {
    case 8: {
        const float time = self->time;
        if (self->unknown1c < 0.0f && soldierOf(self)->motion340->unknowna0 != 0)
            self->unknown1c = time;
        if (self->unknown1c >= 0.0f) {
            if (time < 2.0f && time - self->unknown1c < 1.0f)
                return;
        } else if (time < 10.0f) {
            return;
        }
        if (const SimpleSoldierAi2Ext *soldier = soldierOf(self)) {
            Soldiers057c9390_ac2b90 *soldiers = D_57c9390->unknown38->unknown900;
            if (const Character00ac2ea0 *character = soldiers->unknown8) {
                const float height = soldier->pos.y - character->pos.y;
                if (height <= 16.0f && height >= -50.0f) {
                    const float x = character->pos.x - soldier->pos.x;
                    const float z = character->pos.z - soldier->pos.z;
                    if (sqrtf(x * x + z * z) <= 20.0f && soldier->node)
                        FUN_0048d450(soldiers, soldier->node, 0);
                }
            }
            if (const Object016b9108 *left = soldier->node)
                FUN_004a6bf0(D_57d6b9c, D_57d6b8c, left->name);
        }
        break;
    }
    case 6:
    case 7: {
        if (self->unknown20 || self->time <= 0.0f || !dead || !dead->node)
            return;
        Object016b85e0 *node = dead->node;
        FUN_0048d450(D_57c9390->unknown38->unknown900, node, 2);
        self->unknown20 = true;
        FUN_0045b4e0(soldierOf(self)->node, D_582b6f4);
        self->unknown18 = true;
        FUN_0048d080(node);
        if (const SimpleSoldierAi2Ext *soldier = soldierOf(self)) {
            if (const Object016b9108 *left = soldier->node)
                FUN_004a6bf0(D_57d6b9c, D_57d6b8c, left->name);
        }
        break;
    }
    case 9: {
        const float time = self->time;
        if (!self->unknown18) {
            FUN_0045b4e0(soldierOf(self)->node, D_582b6f4);
            self->unknown18 = true;
        }
        if (time > 0.5f) {
            if (const SimpleSoldierAi2Ext *soldier = soldierOf(self)) {
                if (soldier->node)
                    FUN_0048d450(D_57c9390->unknown38->unknown900, soldier->node, 0);
                if (const Object016b9108 *left = soldier->node)
                    FUN_004a6bf0(D_57d6b9c, D_57d6b8c, left->name);
            }
        }
        break;
    }
    default: {
        const float time = self->time;
        if (time >= 0.5f && !self->unknown18) {
            FUN_0045b4e0(soldierOf(self)->node, D_582b6f4);
            self->unknown18 = true;
        }
        if (time >= 0.33f)
            FUN_00456f30(soldierOf(self));
        if (time >= 7.0f) {
            if (const SimpleSoldierAi2Ext *soldier = soldierOf(self)) {
                if (const Object016b9108 *left = soldier->node)
                    FUN_004a6bf0(D_57d6b9c, D_57d6b8c, left->name);
            }
        }
        break;
    }
    }
}
