/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_type.h"

extern Type00503fb0 *D_598c670; /* derived name: the type of the conditions */
extern Type00503fb0 *D_598c818; /* derived name: the type of the groups */

/* derived names: an owner whose conditions are run: at +0x180 a function
 * told each child's answer (null for none) */
struct Owner00c0f8b0 : Owner583950 { /* derived name */
    u8 unknownf0[0x90];
    void (*report)(Owner583950 *self, Object016b9108 *child, int answer,
                   void *context); /* +0x180 */
};

/* derived names: a group of conditions: its children and their count, the
 * mode they are joined in (0 all, 1 any) and the bit that turns the answer
 * round */
struct Group00c0f8b0 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Object016b9108 **children; /* +0x28 */
    unsigned count;            /* +0x30 */
    u8 unknown34[0xc];
    int mode;   /* +0x40 */
    int invert; /* +0x44 */
};

/* derived name: a condition's answer, 0 or 1 */
int FUN_00c0f040(Owner583950 *self, Object016b9108 *condition);

/* derived name: the children's answers joined: in mode 0 all must answer,
 * in mode 1 one is enough, the walk ending as soon as the answer is known;
 * a child that is neither a condition nor a group answers 0 and is not
 * reported. No children answer 1. Bit 0 of `invert` turns the answer round */
// NONMATCHING: the loop is unswitched on the mode as in the base, but in the mode-0 copy the base
// still tests `mode == 1` after each answer (`mov eax, [rbp-0x2c]; cmp eax, 1; je` at 0xc0fae7) where
// this build has folded it, and the base keeps the owner, the context and `invert` in the frame from
// the entry (0x28 bytes, the owner reloaded before each call) where this build holds the owner in
// a register in each copy (0x18 bytes); the entry's select and the mode-1 copy equal (round 612C)
int FUN_00c0f8b0(Owner583950 *self, Object016b9108 **children, unsigned count, int mode, int invert,
                 void *context)
{
    int result = count ? mode == 0 : 1;
    for (Object016b9108 **it = children; it != children + count; ++it) {
        Object016b9108 *child = *it;
        int answer = 0;
        if (child->isKindOf(D_598c670)) {
            answer = FUN_00c0f040(self, child);
            if (static_cast<Owner00c0f8b0 *>(self)->report)
                static_cast<Owner00c0f8b0 *>(self)->report(self, child, answer, context);
        } else if (child->isKindOf(D_598c818)) {
            Group00c0f8b0 *group = static_cast<Group00c0f8b0 *>(child);
            answer = FUN_00c0f8b0(self, group->children, group->count, group->mode, group->invert,
                                  context);
            if (static_cast<Owner00c0f8b0 *>(self)->report)
                static_cast<Owner00c0f8b0 *>(self)->report(self, child, answer, context);
        }
        if (mode == 0)
            result &= answer;
        else if (mode == 1)
            result |= answer;
        if (mode == 0 && !result)
            break;
        if (mode == 1 && result)
            break;
    }
    if (invert & 1)
        result = !result;
    return result;
}
