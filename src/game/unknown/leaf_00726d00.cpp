/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_bodyparams00726d00.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016b7c98.h"
#include "tlg_game_object016cb958.h"
#include "tlg_game_object016cb9c8.h"
#include "tlg_game_object016cba00.h"

/* derived name: the rigid-body parameters the object's current parameter
 * names. What the object's list holds for `group` is gathered first: every
 * item of the groups of its name, and the parameters and lists that stand in
 * no group. Then for each text of the parameter named by +0xe88 the first
 * one gathered with that name is taken: single parameters are appended to
 * `found`, a list's go into `byName` under their own names. Its caller is
 * FUN_00719c40 (0x71e5b5). */
// NONMATCHING: 1924 bytes for 2243 in a module of 414 units. Over the two models of its own it had before:
// 2240 bytes, .853 aligned; every instruction of the first half the base's and
// the second half has the base's blocks. Left: from 0x727133 the base holds the table in r13 and the
// null of the conversions in r12 and copies the table to rsi for each item of a list (`mov rsi, r13`,
// 0x727327); this build holds them in r12 and r13 and copies nothing. Refuted: isKindOf or isA in the
// conversions (.538, .572: the own type's match is not sent on alone); set() in line in the unit (the
// same registers).
void FUN_00726d00(Object016ac7c8 *self, const CustomAnimationClip *clip,
                  Array01343a80<Object016cb958 *> *found, NameTable<BodyParams00726d00, 16> *byName)
{
    if (!self->ImpactRigidBodyParams.get())
        return;

    Array01343a80<Object016b9108 *> gathered;
    for (unsigned i = 0; i < self->ImpactRigidBodyParams.get()->record28.size(); ++i) {
        Object016b9108 *object = self->ImpactRigidBodyParams.get()->record28.at(i).get();
        Object016cba00 *items = Object016cba00::cast(object);
        Object016cb958 *single = Object016cb958::cast(object);
        Object016cb9c8 *list = Object016cb9c8::cast(object);
        if (items) {
            if (items->name24 == clip->animName) {
                for (unsigned j = 0;
                     j < static_cast<Object016cb9c8 *>(items->held28.get())->record28.size(); ++j)
                    gathered.push(
                        static_cast<Object016cb9c8 *>(items->held28.get())->record28.at(j).get());
            }
        } else if (single) {
            gathered.push(single);
        } else if (list) {
            gathered.push(list);
        }
    }

    if (gathered.size()) {
        if (const MarkerEntry00719c40 *entry =
                self->markersByName.find(self->impactParameters.index)) {
            const RefArray0134f620<Object016b7c98> *markers = entry->value;
            for (unsigned i = 0; i < markers->size(); ++i) {
                const Object016b7c98 *marker = markers->at(i);
                for (unsigned j = 0; j < gathered.size(); ++j) {
                    Object016b9108 *object = gathered.at(j);
                    Object016cb958 *single = Object016cb958::cast(object);
                    Object016cb9c8 *list = Object016cb9c8::cast(object);
                    if (single) {
                        if (single->name74 == marker->eventArg) {
                            found->push(single);
                            break;
                        }
                    } else if (list) {
                        if (list->name24 == marker->eventArg) {
                            for (unsigned k = 0; k < list->record28.size(); ++k) {
                                Object016cb958 *item =
                                    static_cast<Object016cb958 *>(list->record28.at(k).get());
                                byName->set(item->name74, item->name74.index, item);
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
}
