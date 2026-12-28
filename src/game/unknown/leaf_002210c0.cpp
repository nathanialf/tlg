/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016b2930.h"

/* derived names: the world keeps three lists of components by their exact
 * type (D_57d35a8, D_57cc6c8 the condor's, D_57d5980), each entry an object
 * of the class whose type D_5829020 points to; FUN_002210c0 takes an object
 * out of the list its type selects. */
extern Type00503fb0 *D_57d35a8;
extern Type00503fb0 *D_57cc6c8; /* the condor's type (leaf_003cbaf0.cpp) */
extern Type00503fb0 *D_57d5980;
extern Type00503fb0 *D_5829020; /* derived name: the entries' class's type */

/* derived name: the component as an AI, null where it is none */
static Object016b2930 *asAi(Object016b9108 *object)
{
    return object->isKindOf(D_5829020) ? static_cast<Object016b2930 *>(object) : 0;
}

static void remove(Array05943280<Object016b2930 *> &entries,
                   Object016b2930 *entry) /* derived name */
{
    const int index = entries.indexOf(entry);
    if (index >= 0)
        entries.removeAt(index);
}

// The walk's end flagged and null selected on it (`mov sil, 1` in the loop, `xor` on each match, `cmovne`
// to null) is selnull-01's (tools/patches/llvm-3.7.1-selnull-01-bool-phi-select-null-first.patch, D98).
/* derived name: takes the object out of the list its own type selects */
void FUN_002210c0(World057c9390 *world, Object016b9108 *object)
{
    const Type00503fb0 *type = object->type;
    if (type == D_57d35a8)
        remove(world->entries858, asAi(object));
    else if (type == D_57cc6c8)
        remove(world->entries870, asAi(object));
    else if (type == D_57d5980)
        remove(world->entries888, asAi(object));
}
