/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
// NONMATCHING: 460/496 in its wide mini (round 1874F), 2274 bytes for 2290: the three-set reload class (the base re-reads the record's name indices after the lock inc; stage 2's GVN drops them here: scratch reload.md)
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bea370.cpp, leaf_00bea500.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bea370(void *, const Name &name);
void FUN_00bea500(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationInput */
extern Type00503fb0 *D_58b65e0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57fc058 (guard 0x57fc050), 0x58b65d8 (guard 0x58b65d0), 0x57fbff0 (guard 0x57fbfe8)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &flowPlugName() /* derived name */
{
    static Name D_57fc058("FlowPlug", false);
    return D_57fc058;
}

inline const Name &animationInputName() /* derived name */
{
    static Name D_58b65d8("AnimationInput", false);
    return D_58b65d8;
}

inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

/* derived names: the registration of the class "AnimationInput" under "BhvNode" (0x48 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "source" at +0x28 (kind 0xa); "priority" at +0x2c (kind 0x1); "plugs" at +0x30 (kind 0xc, flags
 * 0x10000); then the registry's entry (0xbeac65) */
void FUN_00bea510(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b65e0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("source", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x0, Name("priority", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xc, 0x10000, Name("plugs", false), flowPlugName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_58b65e0 =
            FUN_00cbb0e0(D_5945a38, animationInputName(), bhvNodeName().index, 0x48, &fields, flags,
                         create ? create : FUN_00bea370, destroy ? destroy : FUN_00bea500, 0, 0);
    }
    D_16dc090 = saved;
}
