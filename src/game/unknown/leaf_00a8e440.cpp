/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9ba8.h"

/* derived names: an instance of a behaviour node: cleared at +0x24 when its
 * node stops being the current one; not traced further */
struct Instance00a8e440 { /* derived name */
    u8 unknown0[0x24];
    int unknown24; /* +0x24 */
};

/* derived names: one entry of the instance set's table of 256 buckets (the
 * name's index the key, its low byte the bucket): the instance's place in
 * the array at +0x28, -1 for none */
struct Entry00a8e440 { /* derived name */
    unsigned key;      /* +0x0 */
    u8 unknown4[0x4];
    int index;           /* +0x8 */
    Entry00a8e440 *next; /* +0x10 */
};

/* derived names: the object at +0x140 ("BhvNodeInstanceSet"): the
 * instances at +0x28, found by the node's name through the buckets at +0x40 */
class InstanceSet00a8e440 : public Object016b9108 /* derived name */
{
  public:
    Instance00a8e440 *find(const Name &name) const /* derived name */
    {
        for (const Entry00a8e440 *entry = buckets[name.index & 0xff]; entry; entry = entry->next) {
            if (entry->key == name.index)
                return entry->index >= 0 ? instances[entry->index] : 0;
        }
        return 0;
    }

    u8 unknown24[0x4];
    Instance00a8e440 **instances; /* +0x28 */
    u8 unknown30[0x10];
    Entry00a8e440 *buckets[256]; /* +0x40 */
};

/* derived names: when the behaviour node at +0x150 is not the one at
 * +0x148: the old node's instance (found in the instance set at +0x140 by
 * its name) cleared, the instance set made again (FUN_00a8d7c0) and slot 22
 * run, when there was an old node; then +0x150 set to the node at +0x148 */
void FUN_00a8e440(Object016a9ba8 *self)
{
    if (self->bhvNode150.get() == self->bhvNode148.get())
        return;
    if (Object016b9108 *node = self->bhvNode150.get()) {
        const InstanceSet00a8e440 *set =
            static_cast<const InstanceSet00a8e440 *>(self->bhvNodeInstanceSet.get());
        if (Instance00a8e440 *instance = set->find(node->name))
            instance->unknown24 = 0;
        FUN_00a8d7c0(self);
        self->slot22();
    }
    self->bhvNode150.set(self->bhvNode148.get());
}
