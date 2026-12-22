/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ced790.cpp, leaf_00ced900.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ced790(void *, const Name &name);
void FUN_00ced900(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsMaterial */
extern Type00503fb0 *D_59468c8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x59465d0 (guard 0x59465c8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &physicsMaterialName() /* derived name */
{
    static Name D_59465d0("PhysicsMaterial", false);
    return D_59465d0;
}

/* derived names: the registration of the class "PhysicsMaterial" under "Object", the first of the names at 0x5949950 (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "dynamicFriction" at +0x40 (kind 0x4, flags 0x1); "staticFriction" at +0x44 (kind 0x4, flags 0x1); "restitution" at +0x48 (kind 0x4, flags 0x1); then the registry's entry (0xcedfe3) */
// NONMATCHING: module only: 413/466 in the wide mini: the family's post-RA residual (leaf_007b1760.cpp),
// and the record's old name index read again after the reference raise for the release (`mov edi,
// [rbp-0xac]; test rdi, rdi`) at the first two of the three set() calls (0xcedb46, 0xcedba2, 0xcedcc5, 0xcedd1a), where the third
// (0xcede3f, 0xcede8f) and the build's three read it once before the compare. The unit's stage 1
// keeps both loads at all three; the link stage drops the second: a position-dependent link-stage
// effect over one source text, not a source form (round 1852F)
void FUN_00ced910(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59468c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x1, Name("dynamicFriction", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x1, Name("staticFriction", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x1, Name("restitution", false), noTypeName(), 0x48);
        fields.push(field);
        fields.lock.unlock();
        D_59468c8 =
            FUN_00cbb0e0(D_5945a38, physicsMaterialName(), D_5949950[0].index, 0x50, &fields, flags,
                         create ? create : FUN_00ced790, destroy ? destroy : FUN_00ced900, 0, 2);
    }
    D_16dc090 = saved;
}
