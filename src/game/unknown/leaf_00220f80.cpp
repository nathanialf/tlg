/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b9108.h"

/* derived names: an object of the holder's class (D_5829020's type), as
 * the owner's lists keep it (leaf_00228880.cpp's element) */
struct Object00228880 : Object016b9108 { /* derived name */
};

extern template void Array05943280<Object00228880 *>::addUnique(Object00228880 *const &);

/* derived names: the owner of three lists of holders by their exact type
 * (the game's record at +0x38, func_00640dc0.cpp's List00640dc0: the
 * first list's objects at +0x858) */
struct Owner00220f80 { /* derived name */
    u8 unknown0[0x858];
    Array05943280<Object00228880 *> first;  /* +0x858: of the type D_57d35a8 points to */
    Array05943280<Object00228880 *> second; /* +0x870: of the condor's type, D_57cc6c8 */
    Array05943280<Object00228880 *> third;  /* +0x888: of the type D_57d5980 points to */
};

extern Type00503fb0 *D_57d35a8; /* derived name */
extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */
extern Type00503fb0 *D_57d5980; /* derived name */

/* the object as a holder when its type derives from the holder's, else
 * null */
static inline Object00228880 *asHolder(Object016b9108 *object) /* derived name */
{
    return object->isKindOf(D_5829020) ? static_cast<Object00228880 *>(object) : 0;
}

/* derived names: adds the object (as a holder, null when it is not one) to
 * the owner's list for its exact type, once; an object of any other type
 * is left out */
void FUN_00220f80(Owner00220f80 *owner, Object016b9108 *object) /* derived name */
{
    const Type00503fb0 *type = object->type;
    if (type == D_57d35a8)
        owner->first.addUnique(asHolder(object));
    else if (type == D_57cc6c8)
        owner->second.addUnique(asHolder(object));
    else if (type == D_57d5980)
        owner->third.addUnique(asHolder(object));
}
