/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_property00e78f90.h"

/* the property of a name's index in a type's own table (leaf_00cb7d00.cpp) */
int FUN_00cb7d00(const Type00503fb0 *type, unsigned key, Property00e78f90 *property);

/* derived names: an object with the name of the property to change in it,
 * 0x10 bytes (FUN_007204d0's two calls pass an array of them) */
struct NamedObject00726360 { /* derived name */
    const char *name;        /* +0x0 */
    Object016b9108 *object;  /* +0x8 */
};

/* derived names: FUN_00726360: the flag that `value` names in each
 * object's property of the flags kind (an enumeration of the kind 1) set
 * or cleared, up to the first object whose property names it: the break
 * leaves through the property's cleanup (`mov ebx, 2`, then `test ebx,
 * ebx; jne` after the names' releases). The loop is unswitched on `set` at
 * the unit stage, where the search is a call; the link inlines it in both */
// NONMATCHING: 874 bytes for 842 in a mini with enumeration00e78f90.cpp (7 compiles, rounds 1390B
// and 1397B): with the flags' address worked out before the kind test and a `break` out of the
// loop, the streams are equal but for the search's -1, still tested after the inlined search
// (`test ecx, ecx; js`, twice, one per unswitched copy) and the alignment nop after it: next, a
// search whose found arm is control flow (the base leaves the inlined loop straight into the store)
void FUN_00726360(const NamedObject00726360 *entries, unsigned count, const int &value, int set)
{
    for (const NamedObject00726360 *entry = entries, *end = entries + count; entry != end;
         ++entry) {
        Object016b9108 *object = entry->object;
        const char *name = entry->name;
        Property00e78f90 property;
        if (FUN_00cb7d00(object->type, Name(Name::intern(name)).index, &property)) {
            unsigned *flags =
                reinterpret_cast<unsigned *>(reinterpret_cast<char *>(object) + property.offset);
            const Enumeration00e78f90 *enumeration = property.enumeration;
            if (enumeration && enumeration->kind == 1) {
                const int bit = static_cast<const Object016c7020 *>(enumeration)->indexOf(value);
                if (bit >= 0) {
                    if (set)
                        *flags |= 1u << bit;
                    else
                        *flags &= ~(1u << bit);
                    break;
                }
            }
        }
    }
}
