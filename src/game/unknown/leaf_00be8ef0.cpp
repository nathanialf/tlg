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
 * registry when its caller gives none (leaf_00be8ca0.cpp, leaf_00be8ee0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00be8ca0(void *, const Name &name);
void FUN_00be8ee0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationGraph */
extern Type00503fb0 *D_58b65c8; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x58b65d8 (guard 0x58b65d0), 0x57fc058 (guard 0x57fc050), 0x57c9dc8 (guard 0x57c9dc0), 0x58b6440 (guard 0x58b6438), 0x580e628 (guard 0x580e620)), each registered with Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &animationInputName() /* derived name */
{
    static Name D_58b65d8("AnimationInput", false);
    return D_58b65d8;
}

inline const Name &flowPlugName() /* derived name */
{
    static Name D_57fc058("FlowPlug", false);
    return D_57fc058;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &multipleAnimationDataBindName() /* derived name */
{
    static Name D_58b6440("MultipleAnimationDataBind", false);
    return D_58b6440;
}

inline const Name &animationGraphName() /* derived name */
{
    static Name D_580e628("AnimationGraph", false);
    return D_580e628;
}

/* derived names: the registration of the class "AnimationGraph" under "BhvNode" (0xa8 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "refAssociationDatas" at +0x98 (kind 0xc, flags 0x4); "nodes" at +0x48 (kind 0xc, flags 0x10000);
 * "input" at +0x28 (kind 0xc); "inputs" at +0x30 (kind 0xc, flags 0x10000); "plugs" at +0x60 (kind
 * 0xc, flags 0x10000); "editingVer" at +0x90 (kind 0x1, flags 0x12); "multipleAnimDataBind" at
 * +0xa0 (kind 0xc, flags 0x10); then the registry's entry (0xbe9c7f) */
void FUN_00be8ef0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b65c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x4, Name("refAssociationDatas", false), D_5949950[0], 0x98);
        fields.push(field);
        field.set(0xc, 0x10000, Name("nodes", false), bhvNodeName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("input", false), bhvNodeName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("inputs", false), animationInputName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x10000, Name("plugs", false), flowPlugName(), 0x60);
        fields.push(field);
        field.set(0x1, 0x12, Name("editingVer", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0xc, 0x10, Name("multipleAnimDataBind", false), multipleAnimationDataBindName(),
                  0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_58b65c8 =
            FUN_00cbb0e0(D_5945a38, animationGraphName(), bhvNodeName().index, 0xa8, &fields, flags,
                         create ? create : FUN_00be8ca0, destroy ? destroy : FUN_00be8ee0, 0, 0);
    }
    D_16dc090 = saved;
}
