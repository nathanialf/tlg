/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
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
 * or cleared, up to the first object whose property names it: the return
 * leaves through the property's cleanup (`mov ebx, 2`, then `test ebx,
 * ebx; jne` after the names' releases). The loop is unswitched on `set` at
 * the unit stage, where the search is a call; the link inlines it in both */
// NONMATCHING: 874 bytes for 842 in a mini with enumeration00e78f90.cpp (5 compiles, round 1390B):
// the loop is unswitched on `set` as in the base and the search is inlined in both copies, but
// (1) the search's -1 stays tested (`test ecx, ecx; js`): next, a search that answers found with
// the index through a reference (the found arm then a constant); (2) the base reads the property's
// offset before the search (`mov eax, [rbp-0x48]` first): the flags' address worked out before the
// search; (3) the base's cleanup destination is 2, this return's 1: `break` out of the loop (the
// for's exit is the function's second jump destination, after the return block)
void FUN_00726360(const NamedObject00726360 *entries, unsigned count, const int &value, int set)
{
    for (const NamedObject00726360 *entry = entries, *end = entries + count; entry != end;
         ++entry) {
        Object016b9108 *object = entry->object;
        const char *name = entry->name;
        Property00e78f90 property;
        if (FUN_00cb7d00(object->type, Name(Name::intern(name)).index, &property)) {
            const Enumeration00e78f90 *enumeration = property.enumeration;
            if (enumeration && enumeration->kind == 1) {
                const int bit = enumeration->indexOf(value);
                if (bit >= 0) {
                    unsigned *flags = reinterpret_cast<unsigned *>(
                        reinterpret_cast<char *>(object) + property.offset);
                    if (set)
                        *flags |= 1u << bit;
                    else
                        *flags &= ~(1u << bit);
                    return;
                }
            }
        }
    }
}
