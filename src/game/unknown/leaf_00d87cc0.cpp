/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bad98.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_598a060; /* derived name (leaf_00d7b980.cpp) */
extern Type00503fb0 *D_598a5f8; /* derived name (leaf_00e10cd0.cpp) */

/* a free name for a new object made from a path (leaf_00d87fd0.cpp) */
void FUN_00d87fd0(char *name, const char *path, const char *suffix); /* derived name */

/* derived names: slot 5 of the vtable at 0x16bad98: the two grass types of
 * the object made under free names of the source's path, "_swgtyp" and
 * "_grstyp" behind it (both names first), and held at +0xd8 and +0xe0; a
 * reference keeps what it holds where no object was made (0xd87d8e,
 * 0xd87ec8). The registry is read ahead of each name (0xd87d2b, 0xd87e65)
 * and each name dropped behind its reference's exchange, the first before
 * the second is made (0xd87e36, 0xd87f74): the ends of the two scopes */
// NONMATCHING: 779 of 779 B, 195 of 198 instructions (d1064): the base gives the second name a stack slot of its own
// (rbp-0x840 at 0xd87eaa, 0xd87eb6 and 0xd87f99), here both names take rbp-0x838
void FUN_00d87cc0(Object00d86010 *self, Object00d87cc0 *source) /* derived name */
{
    char swayName[0x400];
    FUN_00d87fd0(swayName, source->name50.string(), "_swgtyp");
    char grassName[0x400];
    FUN_00d87fd0(grassName, source->name50.string(), "_grstyp");
    {
        Object05945a38 *registry = D_5945a38;
        const Name name(Name::intern(swayName));
        if (Object016b9108 *type = registry->object(name, D_598a060))
            self->swayType.set(type);
    }
    {
        Object05945a38 *registry = D_5945a38;
        const Name name(Name::intern(grassName));
        if (Object016b9108 *type = registry->object(name, D_598a5f8))
            self->grassType.set(type);
    }
}
