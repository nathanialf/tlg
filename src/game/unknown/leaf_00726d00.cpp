/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_nametable.h"
#include "tlg_game_object016cb958.h"
#include "tlg_game_object016cb9c8.h"
#include "tlg_game_object016cba00.h"

/* derived names: what the group is picked by, a Name at +0x28; its class is
 * not traced */
struct Named00726d00 { /* derived name */
    u8 unknown0[0x28];
    Name name28; /* +0x28 */
};

/* derived names: an element of a parameter's value, known by its text (the
 * record func_00b0bd60.cpp reads through the same table) */
struct Text00726d00 { /* derived name */
    u8 unknown0[0x38];
    Name text; /* +0x38 */
};

struct Parameter00726d00 {                /* derived name */
    u32 hash;                             /* +0x0 */
    Name name;                            /* +0x4 */
    Array05943280<Text00726d00 *> *value; /* +0x8 */
    Parameter00726d00 *next;              /* +0x10 */
};

/* derived names: an entry of the caller's table: a rigid body's parameters
 * under its name */
struct BodyParams00726d00 {   /* derived name */
    u32 hash;                 /* +0x0 */
    Name name;                /* +0x4 */
    Object016cb958 *value;    /* +0x8 */
    BodyParams00726d00 *next; /* +0x10 */
};

/* derived names: the object's list "ImpactRigidBodyParams" at +0x1c78
 * (leaf_006e1f00.cpp registers the field), whose array holds parameters,
 * lists of them and groups, the name at +0xe88 and the parameters at +0x1ed8 */
struct Object00726d00 { /* derived name */
    u8 unknown0[0xe88];
    Name namee88; /* +0xe88 */
    u8 unknowne8c[0xdec];
    Object016cb9c8 *list1c78; /* +0x1c78 */
    u8 unknown1c80[0x258];
    NameTable<Parameter00726d00, 32> parameters; /* +0x1ed8 */
};

/* derived name: the rigid-body parameters the object's current parameter
 * names. What the object's list holds for `group` is gathered first: every
 * item of the groups of its name, and the parameters and lists that stand in
 * no group. Then for each text of the parameter named by +0xe88 the first
 * one gathered with that name is taken: single parameters are appended to
 * `found`, a list's go into `byName` under their own names. Its caller is
 * FUN_00719c40 (0x71e5b5). */
// NONMATCHING: 2240 bytes for 2243, .853 aligned; every instruction of the first half is the base's and
// the second half has the base's blocks. Left: from 0x727133 the base holds the table in r13 and the
// null of the conversions in r12 and copies the table to rsi for each item of a list (`mov rsi, r13`,
// 0x727327); this build holds them in r12 and r13 and copies nothing. Refuted: isKindOf or isA in the
// conversions (.538, .572: the own type's match is not sent on alone); set() in line in the unit (the
// same registers).
void FUN_00726d00(Object00726d00 *self, const Named00726d00 *group,
                  Array01343a80<Object016cb958 *> *found, NameTable<BodyParams00726d00, 16> *byName)
{
    if (!self->list1c78)
        return;

    Array01343a80<Object016b9108 *> gathered;
    for (unsigned i = 0; i < self->list1c78->record28.size(); ++i) {
        Object016b9108 *object = self->list1c78->record28.at(i).get();
        Object016cba00 *items = Object016cba00::cast(object);
        Object016cb958 *single = Object016cb958::cast(object);
        Object016cb9c8 *list = Object016cb9c8::cast(object);
        if (items) {
            if (items->name24 == group->name28) {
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
        if (const Parameter00726d00 *parameter = self->parameters.find(self->namee88.index)) {
            const Array05943280<Text00726d00 *> *texts = parameter->value;
            for (unsigned i = 0; i < texts->size(); ++i) {
                const Text00726d00 *text = texts->at(i);
                for (unsigned j = 0; j < gathered.size(); ++j) {
                    Object016b9108 *object = gathered.at(j);
                    Object016cb958 *single = Object016cb958::cast(object);
                    Object016cb9c8 *list = Object016cb9c8::cast(object);
                    if (single) {
                        if (single->name74 == text->text) {
                            found->push(single);
                            break;
                        }
                    } else if (list) {
                        if (list->name24 == text->text) {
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
