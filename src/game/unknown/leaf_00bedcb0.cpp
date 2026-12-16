/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bedb40.cpp, leaf_00bedca0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bedb40(void *, const Name &name);
void FUN_00bedca0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationMarker */
extern Type00503fb0 *D_58b6720; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58b6430 (guard 0x58b6428)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationMarkerName() /* derived name */
{
    static Name D_58b6430("AnimationMarker", false);
    return D_58b6430;
}

/* derived names: the named bits of "flags": guarded static slot tables (0x58b6730, guard 0x58b6728; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &flagsNames058b6730() /* derived name */
{
    static Object016c7020 D_58b6730;
    return D_58b6730;
}

/* derived names: the registration of the class "AnimationMarker" under "Object" (the first of the names at 0x5949950; 0x40 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flags" at +0x24 (kind 0x1, its table filled first when it is empty: "PostEvent" bit 0,
 * "SelectedClipOnly" bit 1, "PredictPost" bit 2, "LayerMarker" bit 3); "time" at +0x28 (kind 0x4);
 * "startFrame" at +0x2c (kind 0x1); "endFrame" at +0x30 (kind 0x1); "marker" at +0x34 (kind 0xa);
 * "eventArg" at +0x38 (kind 0xa); then the registry's entry (0xbeea7f) */
// NONMATCHING: module only: 824/827 in the wide mini with leaf_00d0c810.cpp, 3954 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00bedcb0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_58b6720) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &names = flagsNames058b6730();
        if (names.size() == 0) {
            names.set(Name("PostEvent"), 0, 0, 0);
            names.set(Name("SelectedClipOnly"), 1, 0, 0);
            names.set(Name("PredictPost"), 2, 0, 0);
            names.set(Name("LayerMarker"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &names, Name("flags", false), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("time", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x0, Name("startFrame", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x1, 0x0, Name("endFrame", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("marker", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("eventArg", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_58b6720 =
            FUN_00cbb0e0(D_5945a38, animationMarkerName(), D_5949950[0].index, 0x40, &fields, flags,
                         create ? create : FUN_00bedb40, destroy ? destroy : FUN_00bedca0, 0, 24);
    }
    D_16dc090 = saved;
}
