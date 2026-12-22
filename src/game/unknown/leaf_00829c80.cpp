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
 * registry when its caller gives none (leaf_00829a40.cpp, leaf_00829c70.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00829a40(void *, const Name &name);
void FUN_00829c70(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Permanents */
extern Type00503fb0 *D_581bce8; /* derived name */

/* derived names: guarded name statics (0x57ca858 (guard 0x57ca850), 0x57ca868 (guard 0x57ca860), 0x57c9dc8 (guard 0x57c9dc0), 0x581bcf8 (guard 0x581bcf0)), each registered with Name's destructor 0x1331800 */
inline const Name &sceneRootName() /* derived name */
{
    static Name D_57ca858("SceneRoot", false);
    return D_57ca858;
}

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

inline const Name &permanentsName() /* derived name */
{
    static Name D_581bcf8("Permanents", false);
    return D_581bcf8;
}

/* derived names: the registration of the class "Permanents" under "Object" (0x90 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "trigger" at +0x28 (kind 0xc); "watchEntities" at +0x30 (kind 0xc, flags 0x10001); "watchTypes"
 * at +0x48 (kind 0xa, flags 0x10001); "watchSubTypes" at +0x60 (kind 0xa, flags 0x10001); "objects"
 * at +0x78 (kind 0xc, flags 0x10001); then the registry's entry (0x82a659) */
void FUN_00829c80(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581bce8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("trigger", false), sceneRootName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x10001, Name("watchEntities", false), entityName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x10001, Name("watchTypes", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0xa, 0x10001, Name("watchSubTypes", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x10001, Name("objects", false), D_5949950[0], 0x78);
        fields.push(field);
        fields.lock.unlock();
        D_581bce8 =
            FUN_00cbb0e0(D_5945a38, permanentsName(), D_5949950[0].index, 0x90, &fields, flags,
                         create ? create : FUN_00829a40, destroy ? destroy : FUN_00829c70, 0, 0);
    }
    D_16dc090 = saved;
}
