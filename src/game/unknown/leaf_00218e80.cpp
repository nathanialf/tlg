/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_002188b0.cpp, leaf_00218a10.cpp, leaf_00218cf0.cpp, leaf_00218e70.cpp, leaf_00218b90.cpp,
 * leaf_00218ce0.cpp, leaf_00218a20.cpp, leaf_00218b80.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_002188b0(void *, const Name &name);
void FUN_00218a10(Object00cb65f0 *object);
Object016b9108 *FUN_00218cf0(void *, const Name &name);
void FUN_00218e70(Object00cb65f0 *object);
Object016b9108 *FUN_00218b90(void *, const Name &name);
void FUN_00218ce0(Object00cb65f0 *object);
Object016b9108 *FUN_00218a20(void *, const Name &name);
void FUN_00218b80(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of AttributeExt, AttributeLib, AttributeConfig, AttributeColor */
extern Type00503fb0 *D_57ca3d0; /* derived name */
extern Type00503fb0 *D_57ca3e8; /* derived name */
extern Type00503fb0 *D_57ca3e0; /* derived name */
extern Type00503fb0 *D_57ca3d8; /* derived name */

/* derived names: guarded name statics (0x57ca528 (guard 0x57ca520), 0x57ca538 (guard 0x57ca530),
 * 0x57ca3b8 (guard 0x57ca3b0), 0x57ca558 (guard 0x57ca550), 0x57ca568 (guard 0x57ca560), 0x57c9dc8
 * (guard 0x57c9dc0), 0x57ca548 (guard 0x57ca540)), each registered with Name's destructor 0x1331800
 * */
inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

inline const Name &attributeExtName() /* derived name */
{
    static Name D_57ca538("AttributeExt", false);
    return D_57ca538;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &attributeConfigName() /* derived name */
{
    static Name D_57ca558("AttributeConfig", false);
    return D_57ca558;
}

inline const Name &attributeLibName() /* derived name */
{
    static Name D_57ca568("AttributeLib", false);
    return D_57ca568;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &attributeColorName() /* derived name */
{
    static Name D_57ca548("AttributeColor", false);
    return D_57ca548;
}

/* derived names: the registration of the class "AttributeExt" under "EntityExt" (0x40 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "AttributeBuf" at +0x38 (kind 0xc, flags 0x51); then the registry's entry
 * (0x2192a5) */
inline void registerAttributeExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ca3d0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x51, Name("AttributeBuf", false), streamBufferName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_57ca3d0 = FUN_00cbb0e0(D_5945a38, attributeExtName(), entityExtName().index, 0x40,
                                 &fields, 0x100, FUN_002188b0, FUN_00218a10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AttributeLib" under "Object" (0x40 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "configs" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0x21979f)
 * */
inline void registerAttributeLib()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ca3e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("configs", false), attributeConfigName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_57ca3e8 = FUN_00cbb0e0(D_5945a38, attributeLibName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_00218cf0, FUN_00218e70, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AttributeConfig" under "Object" (0x280 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "mesh_keys" at +0x28 (kind 0xa, flags 0x10000); "aux_key" at +0x40 (kind 0xa);
 * "start" at +0x44 (kind 0x1); "width" at +0x48 (kind 0x1); "colors" at +0x50 (kind 0xc, flags
 * 0x10000); then the registry's entry (0x21a2a7) */
inline void registerAttributeConfig()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ca3e0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x10000, Name("mesh_keys", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("aux_key", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x1, 0x0, Name("start", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x1, 0x0, Name("width", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x10000, Name("colors", false), attributeColorName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_57ca3e0 = FUN_00cbb0e0(D_5945a38, attributeConfigName(), D_5949950[0].index, 0x280,
                                 &fields, 0x100, FUN_00218b90, FUN_00218ce0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AttributeColor" under "Object" (0x38 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "r" at +0x24 (kind 0x1); "g" at +0x28 (kind 0x1); "b" at +0x2c (kind 0x1);
 * "attribute" at +0x30 (kind 0x1); "attributeName" at +0x34 (kind 0xa); then the registry's entry
 * (0x21ad8b) */
inline void registerAttributeColor()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ca3d8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x0, Name("r", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x1, 0x0, Name("g", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0x0, Name("b", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x1, 0x0, Name("attribute", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("attributeName", false), noTypeName(), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_57ca3d8 = FUN_00cbb0e0(D_5945a38, attributeColorName(), D_5949950[0].index, 0x38, &fields,
                                 0x100, FUN_00218a20, FUN_00218b80, 0, 2);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 1744/2700 in the wide mini (r80/run80.sh): the base's function goes on after the
// four registrations (0x21ad90 to the end): a lookup FUN_00cbc5a0 by an 18-character name kept in a
// counted reference with a compare-exchange, then a loop of name indices appended to an array of
// words grown through its allocator's virtual slots (+0x28, +0x20): not written yet.
/* derived name: the registrations of "AttributeExt" and "AttributeLib" and "AttributeConfig" and "AttributeColor", in this order */
void FUN_00218e80()
{
    registerAttributeExt();
    registerAttributeLib();
    registerAttributeConfig();
    registerAttributeColor();
}
