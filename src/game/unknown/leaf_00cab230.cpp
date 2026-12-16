/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cab0b0.cpp, leaf_00cab220.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cab0b0(void *, const Name &name);
void FUN_00cab220(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of VertexClusterSimFade */
extern Type00503fb0 *D_5945598; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x59455c8 (guard 0x59455c0),
 * 0x5945700 (guard 0x59456f8), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's
 * destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &vertexClusterParamName() /* derived name */
{
    static Name D_59455c8("VertexClusterParam", false);
    return D_59455c8;
}

inline const Name &vertexClusterSimFadeName() /* derived name */
{
    static Name D_5945700("VertexClusterSimFade", false);
    return D_5945700;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "useFlags": a guarded static slot table (0x59455d8, guard
 * 0x59455d0, vtable 0x16c7020; its destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &useFlagsNames059455d8() /* derived name */
{
    static Object016c7020 D_59455d8;
    return D_59455d8;
}

/* derived names: the registration of the class "VertexClusterSimFade" under "EntityExt" (0x48
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "useFlags" at +0x34 (kind 1, the table filled first when it is empty:
 * "UseSimFadeLength" bit 0, "UseParam" bit 1, 0xcab4d7 and 0xcab551); "simFadeLength" at +0x38
 * and "simFadeDemoLength" at +0x3c (kind 4, third word 1); "param" at +0x40 (kind 0xc, third word
 * 1, of "VertexClusterParam"); then the registry's entry (0xcabc91) */
// NONMATCHING: module only: 642/645 in the wide mini with leaf_00d0c810.cpp, 3074 bytes as the
// base: the family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00cab230(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5945598) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &useNames = useFlagsNames059455d8();
        if (useNames.size() == 0) {
            useNames.set(Name("UseSimFadeLength"), 0, 0, 0);
            useNames.set(Name("UseParam"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &useNames, Name("useFlags", false), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("simFadeLength", false), noTypeName(), 0x38, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("simFadeDemoLength", false), noTypeName(), 0x3c, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("param", false), vertexClusterParamName(), 0x40, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5945598 = FUN_00cbb0e0(D_5945a38, vertexClusterSimFadeName(), entityExtName().index, 0x48,
                                 &fields, flags, create ? create : FUN_00cab0b0,
                                 destroy ? destroy : FUN_00cab220, 0, 0);
    }
    D_16dc090 = saved;
}
