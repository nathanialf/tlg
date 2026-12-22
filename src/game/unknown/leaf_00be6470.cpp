/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b7b10.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00be6450.cpp, leaf_00be6460.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00be6450(void *, const Name &name);
void FUN_00be6460(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationExt */
extern Type00503fb0 *D_58b65c0;

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x57c9dc8 (guard 0x57c9dc0),
 * 0x57db1f8 (guard 0x57db1f0), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's
 * destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationExtName() /* derived name */
{
    static Name D_57db1f8("AnimationExt", false);
    return D_57db1f8;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the registration of the class "AnimationExt" under "EntityExt" (0x3aa0 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line,
 * as FUN_00d457d0): its fields, each set on one record and appended to a locked local array under
 * the array's lock: "bhvRoot" at +0x60 (kind 0xc, flags 0x14); "activeBhvRoot" at +0x68 (kind 0xc,
 * flags 0x13); "userdata" at +0x88 (kind 0xa, flags 0); then the registry's entry (0xbe6be4), handed
 * D_17ac758 (lea at 0xbe6b99) */
// NONMATCHING: module only: 452/505 in the wide mini, 2306 bytes for the base's 2322: the family's
// post-RA residual and the three-set() reload of leaf_00ced910.cpp
void FUN_00be6470(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b65c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x14, Name("bhvRoot", false), bhvNodeName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x13, Name("activeBhvRoot", false), bhvNodeName(), 0x68);
        fields.push(field);
        field.set(0xa, 0, Name("userdata", false), noTypeName(), 0x88);
        fields.push(field);
        fields.lock.unlock();
        D_58b65c0 = FUN_00cbb0e0(D_5945a38, animationExtName(), entityExtName().index, 0x3aa0,
                                 &fields, flags, create ? create : FUN_00be6450,
                                 destroy ? destroy : FUN_00be6460, &D_17ac758, 0);
    }
    D_16dc090 = saved;
}
