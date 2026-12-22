/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
// NONMATCHING: 476/512 in its wide mini (round 1874F), 2322 bytes for 2338 bytes: the three-set reload class (the base re-reads the record's name indices after the lock inc; stage 2's GVN drops them here: scratch reload.md)
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00dfd980.cpp, leaf_00dfdae0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00dfd980(void *, const Name &name);
void FUN_00dfdae0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationAdd2 */
extern Type00503fb0 *D_598c610; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x598c620 (guard 0x598c618)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &animationAdd2Name() /* derived name */
{
    static Name D_598c620("AnimationAdd2", false);
    return D_598c620;
}

/* derived names: the registration of the class "AnimationAdd2" under "BhvNode" (0x40 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "in0" at +0x28 (kind 0xc); "in1" at +0x30 (kind 0xc); "base" at +0x38 (kind 0xc); then the
 * registry's entry (0xdfe27d) */
void FUN_00dfdaf0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c610) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("in0", false), bhvNodeName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x0, Name("in1", false), bhvNodeName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x0, Name("base", false), bhvNodeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_598c610 =
            FUN_00cbb0e0(D_5945a38, animationAdd2Name(), bhvNodeName().index, 0x40, &fields, flags,
                         create ? create : FUN_00dfd980, destroy ? destroy : FUN_00dfdae0, 0, 0);
    }
    D_16dc090 = saved;
}
