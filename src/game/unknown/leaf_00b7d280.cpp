/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b7d020.cpp, leaf_00b7d270.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b7d020(void *, const Name &name);
void FUN_00b7d270(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsWindProbe */
extern Type00503fb0 *D_5835c28; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5835c38 (guard 0x5835c30), 0x58343c8 (guard 0x58343c0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &physicsWindProbeName() /* derived name */
{
    static Name D_5835c38("PhysicsWindProbe", false);
    return D_5835c38;
}

inline const Name &windRecvExtName() /* derived name */
{
    static Name D_58343c8("WindRecvExt", false);
    return D_58343c8;
}

/* derived names: the registration of the class "PhysicsWindProbe" under "WindRecvExt" (0x120 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "Scale" at +0xf0 (kind 0x4); "CutOff" at +0xf4 (kind 0x4); "Offset" at +0x100 (kind 0x7);
 * "Result" at +0xf8 (kind 0x4, flags 0x3); then the registry's entry (0xb7db53) */
void FUN_00b7d280(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5835c28) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("Scale", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x4, 0x0, Name("CutOff", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x7, 0x0, Name("Offset", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x3, Name("Result", false), noTypeName(), 0xf8);
        fields.push(field);
        fields.lock.unlock();
        D_5835c28 = FUN_00cbb0e0(D_5945a38, physicsWindProbeName(), windRecvExtName().index, 0x120,
                                 &fields, flags, create ? create : FUN_00b7d020,
                                 destroy ? destroy : FUN_00b7d270, 0, 0);
    }
    D_16dc090 = saved;
}
