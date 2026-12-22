/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_008785d0.cpp, leaf_008787d0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_008785d0(void *, const Name &name);
void FUN_008787d0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Curve */
extern Type00503fb0 *D_581e3e8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581e3f8 (guard 0x581e3f0), 0x581e408 (guard 0x581e400)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &pointName() /* derived name */
{
    static Name D_581e3f8("Point", false);
    return D_581e3f8;
}

inline const Name &curveName() /* derived name */
{
    static Name D_581e408("Curve", false);
    return D_581e408;
}

/* derived names: the registration of the class "Curve" under "Object", the first of the names at 0x5949950 (0xa0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "values" at +0x28 (kind 0x7, flags 0x10000); "tangents" at +0x40 (kind 0x7, flags 0x10000); "points" at +0x58 (kind 0xc, flags 0x10000); then the registry's entry (0x878ecf) */
// NONMATCHING: module only: 421/474 in the wide mini: the family's post-RA residual (leaf_007b1760.cpp),
// and the record's old name index read again after the reference raise for the release (`mov edi,
// [rbp-0xac]; test rdi, rdi`) at the first two of the three set() calls (0x878a16, 0x878a72, 0x878b95, 0x878bea), where the third
// (0x878d2b, 0x878d7b) and the build's three read it once before the compare. The unit's stage 1
// keeps both loads at all three; the link stage drops the second: a position-dependent link-stage
// effect over one source text, not a source form (round 1852F)
void FUN_008787e0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e3e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x10000, Name("values", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x7, 0x10000, Name("tangents", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x10000, Name("points", false), pointName(), 0x58);
        fields.push(field);
        fields.lock.unlock();
        D_581e3e8 =
            FUN_00cbb0e0(D_5945a38, curveName(), D_5949950[0].index, 0xa0, &fields, flags,
                         create ? create : FUN_008785d0, destroy ? destroy : FUN_008787d0, 0, 0);
    }
    D_16dc090 = saved;
}
