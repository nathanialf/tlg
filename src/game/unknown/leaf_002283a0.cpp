/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record00228980.h"

/* derived names: the game object at 0x5938c40 as this function reads it
 * (as tlg_game_command003e4440.h's Game003e4440): bit 3 at +0x6c of the
 * object at +0xe8 and the int at +0x1f4 let the components update, with
 * the time at +0x19c */
struct State002283a0 { /* derived name */
    u8 unknown0[0x6c];
    u8 flags6c; /* +0x6c */
};

struct Game002283a0 { /* derived name */
    u8 unknown0[0xe8];
    State002283a0 *unknowne8; /* +0xe8 */
    u8 unknownf0[0xac];
    float time19c; /* +0x19c */
    u8 unknown1a0[0x54];
    int unknown1f4; /* +0x1f4 */
};

extern Game002283a0 *D_5938c40;

/* derived names: called by FUN_01342d40 with the record at +0x38 of the
 * object at 0x57c9390: when the game lets them, each component's part at
 * +0x108 gets 16 at +0x48, 15 with bit 1 of its flags set; then each
 * component that takes part gets slot 18 with the game's time */
void FUN_002283a0(Record00228980 *record) /* derived name */
{
    if (!D_5938c40->unknown1f4 || !(D_5938c40->unknowne8->flags6c & 8))
        return;
    const unsigned count = record->components.size();
    if (!count)
        return;
    const float time = D_5938c40->time19c;
    for (unsigned i = 0; i < count; ++i) {
        if (Part00228980_108 *part = record->components.at(i)->part108)
            part->unknown48 = (part->flags100 & 2) ? 15 : 16;
    }
    const unsigned total = record->components.size();
    for (unsigned i = 0; i < total; ++i) {
        Component00228980 *component = record->components.at(i);
        const Object016b85e0 *node = component->node;
        if (component->unknown30 && !(node->unknown24 & 0x80) &&
            (!(node->unknown24 & 0x40) || node->children.size()))
            component->slot18(time);
    }
}
