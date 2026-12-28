/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016d1c38.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cd5ae0.cpp, leaf_00cd5c90.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cd5ae0(void *, const Name &name);
void FUN_00cd5c90(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived name: the object handed to the registry beside the class's functions (0xcd6352); not traced */
struct Object017ac7f8;
extern Object017ac7f8 D_17ac7f8;

/* the registered type of LedgeDataBuffer */
extern Type00503fb0 *D_5945e08; /* derived name */

/* derived names: a guarded name static (0x5945e70, guard 0x5945e68), registered with Name's destructor 0x1331800 */
inline const Name &ledgeDataBufferName() /* derived name */
{
    static Name D_5945e70("LedgeDataBuffer", false);
    return D_5945e70;
}

/* derived names: the members of a record of "ledges": a guarded static table (0x5945e20, guard 0x5945e18,
 * vtable 0x16d1c38; registered with its destructor 0x13af250 through __cxa_atexit) */
inline Object016d1c38 &ledgeMembers05945e20() /* derived name */
{
    static Object016d1c38 D_5945e20;
    return D_5945e20;
}

/* derived names: the registration of the class "LedgeDataBuffer" under "Object", the first of the names at
 * 0x5949950 (0x58 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its one field, set on a record and appended to a locked local array under
 * the array's lock: "ledges" at +0x28 (kind 0xe, flags 0x10000, the table of a record's members, filled
 * first when it is empty, 0xcd5eb2: three points of 12 bytes and a word); then the registry's entry (0xcd639d) */
void FUN_00cd5ca0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945e08) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016d1c38 &members = ledgeMembers05945e20();
        if (members.size() == 0) {
            members.add(Name("start", false), 0xa, 1, 12, 0);
            members.add(Name("end", false), 0xa, 1, 12, 12);
            members.add(Name("normal", false), 0xa, 1, 12, 24);
            members.add(Name("attribute", false), 4, 1, 4, 36);
        }
        field.setNamed(0xe, 0x10000, &members, Name("ledges", false), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5945e08 = FUN_00cbb0e0(D_5945a38, ledgeDataBufferName(), D_5949950[0].index, 0x58,
                                 &fields, flags, create ? create : FUN_00cd5ae0,
                                 destroy ? destroy : FUN_00cd5c90, &D_17ac7f8, 2);
    }
    D_16dc090 = saved;
}
