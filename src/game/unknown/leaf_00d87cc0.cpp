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
 * "_grstyp" behind it (both names first), and held at +0xd8 and +0xe0. The
 * name an object is asked under is dropped behind the exchange (0xd87e36,
 * 0xd87f74): it is a value of the whole statement */
void FUN_00d87cc0(Object00d86010 *self, Object00d87cc0 *source) /* derived name */
{
    char swayName[0x400];
    FUN_00d87fd0(swayName, source->name50.string(), "_swgtyp");
    char grassName[0x400];
    FUN_00d87fd0(grassName, source->name50.string(), "_grstyp");
    self->swayType.setIfAny(D_5945a38->object(Name(Name::intern(swayName)), D_598a060));
    self->grassType.setIfAny(D_5945a38->object(Name(Name::intern(grassName)), D_598a5f8));
}
