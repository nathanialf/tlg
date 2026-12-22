/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b7dea0.cpp, leaf_00b7e060.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b7dea0(void *, const Name &name);
void FUN_00b7e060(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PseudoConstraint */
extern Type00503fb0 *D_5835c40;

/* derived names: guarded name statics (0x57ca868 (guard 0x57ca860), 0x57c9dc8 (guard 0x57c9dc0), 0x5835d90 (guard 0x5835d88), 0x57ca3b8 (guard 0x57ca3b0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &pseudoConstraintName() /* derived name */
{
    static Name D_5835d90("PseudoConstraint", false);
    return D_5835d90;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "flag": guarded static tables (0x5835c68, guard 0x5835c60, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagNames05835c68() /* derived name */
{
    static Object016c7020 D_5835c68;
    return D_5835c68;
}

/* derived names: the registration of the class "PseudoConstraint" under "EntityExt" (0xc0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flag" at +0x34 (kind 0x1, flags 0x0, on the table flagNames); "srcEntity" at +0x50 (kind 0xc, flags 0x4); "srcPinOffset" at +0x70 (kind 0x7, flags 0x0); "srcPinRotation" at +0x60 (kind 0x7, flags 0x20); "dstPinOffset" at +0x80 (kind 0x4, flags 0x0); "dstAxisRotation" at +0x90 (kind 0x7, flags 0x20); "linearVelocity" at +0xa0 (kind 0x7, flags 0x3); "mass" at +0xb0 (kind 0x4, flags 0x0); "gravityFactor" at +0xb4 (kind 0x4, flags 0x0); "damping" at +0xb8 (kind 0x4, flags 0x0); then the registry's entry (0xb7f442) */
void FUN_00b7e070(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5835c40) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagTable = flagNames05835c68();
        if (flagTable.size() == 0) {
            flagTable.set(Name("Started"), 0, 3, 0);
            flagTable.set(Name("Disable"), 1, 0, 0);
            flagTable.set(Name("NoFeedback"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagTable, Name("flag", false), 0x34);
        fields.push(field);
        field.set(0xc, 0x4, Name("srcEntity", false), entityName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("srcPinOffset", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x7, 0x20, Name("srcPinRotation", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("dstPinOffset", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x20, Name("dstAxisRotation", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x7, 0x3, Name("linearVelocity", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("mass", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("gravityFactor", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("damping", false), noTypeName(), 0xb8);
        fields.push(field);
        fields.lock.unlock();
        D_5835c40 = FUN_00cbb0e0(D_5945a38, pseudoConstraintName(), entityExtName().index, 0xc0,
                                 &fields, flags, create ? create : FUN_00b7dea0,
                                 destroy ? destroy : FUN_00b7e060, 0, 0);
    }
    D_16dc090 = saved;
}
