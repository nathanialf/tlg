/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cd6540.cpp, leaf_00cd66c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cd6540(void *, const Name &name);
void FUN_00cd66c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of LedgeDataExt */
extern Type00503fb0 *D_5945e10; /* derived name */

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;

/* derived names: the ledge attributes' names, an empty guarded static table (0x5945e80, guard
 * 0x5945e78, vtable 0x16c7020, built 0xcd6a12 to 0xcd6ad1, registered with its destructor through
 * __cxa_atexit; nothing here fills it), its address stored to D_5945e00 on every run (0xcd6ae7),
 * which FUN_00ad9d20, FUN_00c15920 and others read */
inline Object016c7020 &ledgeAttributeNames05945e80() /* derived name */
{
    static Object016c7020 D_5945e80;
    return D_5945e80;
}

extern Object016c7020 *D_5945e00; /* derived name */

/* derived names: guarded name statics (0x5945e70 (guard 0x5945e68), 0x5814c68 (guard 0x5814c60), 0x5945c50 (guard 0x5945c48)), each registered with Name's destructor 0x1331800 */
inline const Name &ledgeDataBufferName() /* derived name */
{
    static Name D_5945e70("LedgeDataBuffer", false);
    return D_5945e70;
}

inline const Name &ledgeDataExtName() /* derived name */
{
    static Name D_5814c68("LedgeDataExt", false);
    return D_5814c68;
}

inline const Name &physicsExtName() /* derived name */
{
    static Name D_5945c50("PhysicsExt", false);
    return D_5945c50;
}

/* derived names: the registration of the class "LedgeDataExt" under "PhysicsExt" (0x70 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "selfFilter" at +0x5c (kind 0x1, third word 4, on the table D_59460d0); "targetFilter" at +0x60
 * (kind 0x1, third word 4, on the table D_59460d0); "data" at +0x68 (kind 0xc, flags 0x41); then
 * the registry's entry (0xcd6dac) */
void FUN_00cd66d0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945e10) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x1, 0x0, &D_59460d0, Name("selfFilter", false), 0x5c, 4);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("targetFilter", false), 0x60, 4);
        fields.push(field);
        D_5945e00 = &ledgeAttributeNames05945e80();
        field.set(0xc, 0x41, Name("data", false), ledgeDataBufferName(), 0x68);
        fields.push(field);
        fields.lock.unlock();
        D_5945e10 = FUN_00cbb0e0(D_5945a38, ledgeDataExtName(), physicsExtName().index, 0x70,
                                 &fields, flags, create ? create : FUN_00cd6540,
                                 destroy ? destroy : FUN_00cd66c0, 0, 0);
    }
    D_16dc090 = saved;
}
