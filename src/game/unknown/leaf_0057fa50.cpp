/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_machine005888f0.h"
#include "tlg_game_nametable.h"

/* derived names: a value kept for a node's name, unless it has one: in the
 * table of the group the name belongs to, made with the first value it is
 * given, or in the machine's own without a group. FUN_005269a0 takes its
 * address (0x527ae1, 0x52838d) */
// NONMATCHING: 781 bytes for 785, 97 of 191 instructions equal in place (linked mini, round 2948D, r704). The name stands in
// rbx and the value in r12d in the base (0x57f6c8, 0x57f6ce), here in r13 and ebx; the rest follows from it.
void FUN_0057f6b0(FrameOwner583950 *self, const Node583950 *node, u32 value,
                  const Node583950 *group)
{
    Machine005888f0 *machine = self->unknown1b0;
    const Name &name = node->name;
    if (group) {
        if (Entry0057f6b0 *entry = machine->groups.find(group->name.index)) {
            if (!entry->value->find(name.index))
                entry->value->set(name, name.index, value);
        } else {
            NameTable<Entry0057fa50, 32> *values = new NameTable<Entry0057fa50, 32>;
            values->set(name, name.index, value);
            machine->groups.set(group->name, group->name.index, values);
        }
    } else if (!machine->values.find(name.index)) {
        machine->values.set(name, name.index, value);
    }
}

/* FUN_0057fa50 */
template void NameTable<Entry0057fa50, 32>::set<u32>(const Name &name, unsigned hash, u32 value);
