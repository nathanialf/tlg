/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a node to be attached to a joint: the name of the model's
 * owner it belongs to at +0x588 and the joint's name at +0x58c */
class Attachment0063dae0 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x350];
    Name owner588; /* +0x588 */
    Name joint58c; /* +0x58c */
};

/* derived names: the attachments, an array at +0x28 */
struct Attachments0063dae0 { /* derived name */
    u8 unknown0[0x28];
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
    Attachments0063dae0 *attachments2188; /* +0x2188 */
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
    Attachments0063dae0 *attachments = self->attachments2188;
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
