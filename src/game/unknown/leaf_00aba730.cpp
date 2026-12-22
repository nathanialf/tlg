/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b1c18.h"

/* the names func_00abc0a0.cpp's static initializer makes ("Helmet" and
 * "B_bhv_SD_2F") */
extern Name D_582ab94;
extern Name D_582ab98;

extern const Type00503fb0 *D_5814678;

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

/* the found component's view (the type registered "CharacterSensorExt"): two
 * arrays, the names at +0x14e0 indexing the one at +0x14c8 */
struct Component00aba730 : Object01343880 { /* derived name */

    /* whether the name is one of the names, at an index the other array
     * reaches (0xaba7f2; the same test at 0xaba3d6 and 0xabab1e) */
    bool holds(const Name &name) const /* derived name */
    {
        const int index = names.indexOf(name);
        return index >= 0 && unknown14c8.size() > unsigned(index);
    }

    u8 unknown34[0x1490];
    Array05943280<int> unknown14c8; /* +0x14c8 */
    Array05943280<Name> names;      /* +0x14e0 */
};

struct Described00aba730 { /* derived name: the argument's record at +0x30 */
    u8 unknown0[0x58];
    Name name; /* +0x58 */
};

struct Argument00aba730 { /* derived name */
    u8 unknown0[0x30];
    Described00aba730 *described; /* +0x30 */
};

struct Object00aba730 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node; /* +0x28 */
    u8 unknown30[0x154];
    int unknown184; /* +0x184 */
    u8 unknown188[0x30];
    int unknown1b8; /* +0x1b8 */
};

/* derived names: true when the argument's name is "Helmet", the ints at
 * +0x184 and +0x1b8 are set, the int at +0x2d4 of the shared record is
 * clear, and the node's component of the type at 0x5814678 holds the name
 * "B_bhv_SD_2F" at an index its other array reaches */
int FUN_00aba730(Object00aba730 *self, Argument00aba730 *argument) /* derived name */
{
    const Component00aba730 *component;
    if (argument->described->name == D_582ab94 && self->unknown184 &&
        !D_57c9390->unknown108->GameProgress.get()->HaveColorSpray && self->unknown1b8 &&
        self->node &&
        (component = static_cast<const Component00aba730 *>(self->node->component(D_5814678))) &&
        component->holds(D_582ab98))
        return 1;
    return 0;
}
