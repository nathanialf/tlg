/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_array.h"
#include "tlg_game_machine005888f0.h"
#include "tlg_game_name.h"

/* derived names: a node of the kind FUN_00599be0 is given: its flags at
 * +0x28 (bit 0 keeps the state from the owner), the mode and the children
 * FUN_00c0f8b0 runs, and the Name at +0x48 added to the machine's names when
 * they answer */
struct NameNode599be0 { /* derived name */
    u8 unknown0[0x28];
    u8 flags; /* +0x28 */
    u8 unknown29[3];
    int mode;                  /* +0x2c */
    Object016b9108 **children; /* +0x30 */
    unsigned count;            /* +0x38 */
    u8 unknown3c[0xc];
    Name name; /* +0x48 */
};

/* derived names: a handler whose address FUN_00525530 takes: the node made
 * the current one and its state byte read (no check for a node not in the
 * list); a state of 0 becomes 1, and in either state, unless bit 0 of the
 * node's flags is set, FUN_00c0f8b0 is run with the node's values, the
 * node's Name (when it has one) added once to the machine's names when they
 * answer, and the state left at +0xd8. Returns 0. The Name is looked
 * for first and then appended (contains, append): the count is read once for
 * both (`mov r13d, [r15+0x488]; test r13, r13`, `lea eax, [r13+1]`), where
 * addUnique's own loop reads it again after the search. Handler unknown. */
int FUN_00599be0(FrameOwner583950 *self, NameNode599be0 *node) /* derived name */
{
    Machine005888f0 *machine = self->unknown1b0;
    u8 *state = self->selectState(node);
    switch (*state) {
    case 0:
        *state = 1;
    case 1:
        if (!(node->flags & 1)) {
            if (self->runChildren(node->mode, node->children, node->count) && node->name.index) {
                if (!machine->names.contains(node->name))
                    new (machine->names.append()) Name(node->name);
            }
            self->unknownd8 = *state;
        }
        break;
    }
    return 0;
}
