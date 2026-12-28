/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cd7490.cpp, leaf_00cd7670.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cd7490(void *, const Name &name);
void FUN_00cd7670(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived name: the class's object handed to the registry beside its functions (0xcd7cdf;
 * leaf_00cd7ed0.cpp has its slot 1) */
struct Object00cd7ed0;
extern Object00cd7ed0 D_17ac800;

/* the registered type of OverlapSensorExt */
extern Type00503fb0 *D_5945fa0; /* derived name */

/* derived names: guarded name statics (0x5815780 (guard 0x5815778), 0x5945c10 (guard 0x5945c08)), each registered with Name's destructor 0x1331800 */
inline const Name &overlapSensorExtName() /* derived name */
{
    static Name D_5815780("OverlapSensorExt", false);
    return D_5815780;
}

inline const Name &volumeExtName() /* derived name */
{
    static Name D_5945c10("VolumeExt", false);
    return D_5945c10;
}

/* derived names: the named bits of "sensorFlags": a guarded static table
 * (0x5945fb0, guard 0x5945fa8, vtable 0x16c7020; registered with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames05945fb0() /* derived name */
{
    static Object016c7020 D_5945fb0;
    return D_5945fb0;
}

/* derived names: the registration of the class "OverlapSensorExt" under "VolumeExt" (0xb0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "sensorFlags" at +0xac (kind 1, the table, filled first when it is empty, 0xcd78da); then the registry's entry (0xcd7d2a) */
// NONMATCHING: 2114 bytes for 2114 (round 2936F, a mini): the creator is kept on the stack and the deleter's
// store ordered the other way at the entry, as in the rows FUN_00cd2de0 and FUN_00ced910 in the same mini;
// not compared in the whole module
void FUN_00cd7680(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945fa0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagNames = flagsNames05945fb0();
        if (flagNames.size() == 0) {
            flagNames.set(Name("FilterStatics"), 0, 0, 4);
            flagNames.set(Name("PostOnEnterEvt"), 1, 0, 0);
            flagNames.set(Name("PostOnExitEvt"), 2, 0, 0);
            flagNames.set(Name("IsStatic"), 3, 0, 2);
        }
        field.setNamed(0x1, 0x0, &flagNames, Name("sensorFlags", false), 0xac);
        fields.push(field);
        fields.lock.unlock();
        D_5945fa0 = FUN_00cbb0e0(D_5945a38, overlapSensorExtName(), volumeExtName().index, 0xb0,
                                 &fields, flags, create ? create : FUN_00cd7490,
                                 destroy ? destroy : FUN_00cd7670, &D_17ac800, 0);
    }
    D_16dc090 = saved;
}
