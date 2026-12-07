/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: the record of Object016cd3f8's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived name: the names of the four kinds of hang target, what follows
 * "HangTarget" in an object's name. The base reaches it with a `lea`
 * (0xf8c7d0): it is this file's own (D17), four string pointers to be
 * generated (D18: `D_16c2ae0 char* 4` in config/data_schema.base.txt and its
 * row in config/data.base.txt, then `static const char *D_16c2ae0[4]` over
 * gen/D_16c2ae0.inc). Declared here, not yet defined: the extern compile's
 * GOT load relaxes to the base's `lea` (D10), so no data row rides on it. */
extern const char *D_16c2ae0[4];

/* derived name: an object of the type at 0x58222f8 made under a name
 * (mode 0) into a reference, the object returned as made (the base keeps
 * the call's result, it does not read the reference back); the type is
 * read after the name is made */
static inline Object016cd3f8 *makeTarget(Ref00503fb0<Object016cd3f8> *reference,
                                         Object05945a38 *objects, const Name &name)
{
    Object016cd3f8 *target =
        static_cast<Object016cd3f8 *>(FUN_00cbc5a0(objects, D_58222f8, name, 0));
    new (reference) Ref00503fb0<Object016cd3f8>(target);
    return target;
}

/* derived name: a reference to a new object of the type at 0x58222f8,
 * named "HangTarget" and its kind's name (no name past the four kinds),
 * with the fields its kind gives: kinds 2 and 3 set enableLimit,
 * the others give wristModifyAxis 3. The table of objects is read
 * before the name is formatted. */
void FUN_00f8c790(Ref00503fb0<Object016cd3f8> *reference, int kind) /* derived name */
{
    Object05945a38 *objects = D_5945a38;
    String01331840 text;
    FUN_01331840(&text, "HangTarget%s", (unsigned)kind < 4 ? D_16c2ae0[kind] : 0);
    Object016cd3f8 *target = makeTarget(reference, objects, Name(text));
    target->allowPAOverwrite = 1;
    target->isWristPos = 0;
    if (kind == 2 || kind == 3)
        target->enableLimit = 1;
    else
        target->wristModifyAxis = 3;
    target->enableDistanceCheck = 0;
}
