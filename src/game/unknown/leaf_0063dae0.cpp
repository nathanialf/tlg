/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: a node to be attached to a joint: the name of the model's
 * owner it belongs to at +0x588 and the joint's name at +0x58c */
class Attachment0063dae0 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x350];
    Name owner588; /* +0x588 */
    Name joint58c; /* +0x58c */
};

/* derived names: the attachments, a counted object (the registration's
 * "ObjectArray", 0x59459e8: "objects" at +0x28) */
class Attachments0063dae0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Array05943280<Attachment0063dae0 *> items; /* +0x28 */
};

/* derived names: the model's parent: bit 0 of +0x24 set when it has a
 * model (as Object059453d8's flags, leaf_00613440.cpp), its name at +0x260 */
class Owner0063dae0 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x28];
    Name name260; /* +0x260 */
};

/* derived names: the object at +0x1a0 of Object016abd48 (FUN_0060dae0, the
 * one caller), the attachments at +0x2188 */
struct Self0063dae0 { /* derived name */
    u8 unknown0[0x2188];
    Ref00503fb0<Attachments0063dae0> attachments2188; /* +0x2188 */
};

/* derived names: each attachment that belongs to the object's model's owner
 * made a child of the model's joint it names, 1; 0 when the object has no
 * model, the model no owner with one, or there are no attachments */
int FUN_0063dae0(Self0063dae0 *self, Object016b9108 *object) /* derived name */
{
    Model0148a5e0 *model = FUN_00ca2f80(object);
    if (!model)
        return 0;
    Owner0063dae0 *owner = static_cast<Owner0063dae0 *>(model->parent);
    if (!owner || !(owner->unknown24 & 1))
        return 0;
    Attachments0063dae0 *attachments = self->attachments2188.get();
    if (!attachments)
        return 0;
    const Skeleton0148a5e0 skeleton = {model};
    for (unsigned i = 0; i < attachments->items.size(); ++i) {
        Attachment0063dae0 *item = attachments->items.at(i);
        if (Name(item->owner588) == owner->name260) {
            const s16 index = skeleton.jointIndex(Name(item->joint58c));
            if (index != -1)
                FUN_00c55dd0(item, model->joints.at(index), 0);
        }
    }
    return 1;
}

/* derived name: the type the models register as ("Skeleton"); its table
 * lists every model made */
extern Type00503fb0 *D_5948ec8;

/* derived names: the attachments held at +0x2188 replaced; then each
 * attachment made a child of the joint it names in the first model whose
 * owner has the attachment's owner name (FUN_0063dae0 for every model at
 * once). Called by FUN_00618dc0 (0x618f96). */
// NONMATCHING: 891 bytes vs 860 in a mini with joints.cpp, leaf_00cb8240.cpp, func_00c14bc0.cpp,
// leaf_00ebf3f0.cpp and leaf_0139e0d0.cpp (4 compiles). Left: the base loads the models' data and
// count once before the attachments' loop (`mov r13d, [rbp-0x48]; mov r8, [rbp-0x50]`, kept in
// registers and spilled), here the count once (GVN load PRE of the inner loop guard's load) and
// the data in each inner preheader (LICM; the loop's atomics keep it there); the stack guard's
// address held in r15 across the function
void FUN_0063d780(Self0063dae0 *self, Attachments0063dae0 *attachments) /* derived name */
{
    self->attachments2188.set(attachments);
    Array01343a80<Object016b9108 *> models;
    FUN_00cb8240(Registry00cb8240::of(D_5948ec8), &models);
    for (unsigned i = 0; i < attachments->items.size(); ++i) {
        Attachment0063dae0 *item = attachments->items.at(i);
        for (unsigned j = 0; j < models.size(); ++j) {
            Model0148a5e0 *model = static_cast<Model0148a5e0 *>(models.at(j));
            Owner0063dae0 *owner = static_cast<Owner0063dae0 *>(model->parent);
            if (!owner || !(owner->unknown24 & 1))
                continue;
            if (Name(item->owner588) == owner->name260) {
                const Skeleton0148a5e0 skeleton = {model};
                const s16 index = skeleton.jointIndex(Name(item->joint58c));
                if (index != -1)
                    FUN_00c55dd0(item, model->joints.at(index), 0);
                break;
            }
        }
    }
}
