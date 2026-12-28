/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ce0b0.h"

extern Type00503fb0 *D_581b510; /* derived name: the components' type */
extern Type00503fb0 *D_5826740; /* derived name: Object016ce0b0's type (leaf_00a04b00.cpp) */

/* derived name: the next attribute of a type (or of a type derived from it) that an active component
 * (as findObject's) named `name` of the node holds, the components counted by `next`, which goes on
 * where the last call left off; false when there is none left. Two sites: FUN_0075ec90 asks until it
 * says no (the search stands three times: 0x75ecba, behind a miss at 0x75ed90, behind a hit at
 * 0x75ee05), FUN_0075eae0 has the first answer (0x75eb04, 0x75ebe0). The type is read behind the
 * count's test (0x75ed52, 0x75eba2) */
static inline bool nextAttribute(Object016b85e0 *node, const Name &name, Type00503fb0 *const &type,
                                 unsigned &next, Object016b9108 *&found)
{
    for (GameObjectExt *component =
             static_cast<GameObjectExt *>(node->nextComponent(D_581b510, next));
         component;
         component = static_cast<GameObjectExt *>(node->nextComponent(D_581b510, next))) {
        if ((component->flags5c & 1) || component->unknown30 == 0 || !(component->name == name))
            continue;
        for (unsigned i = 0; i < component->attributes.size(); ++i) {
            Object016b9108 *attribute = component->attributes.at(i);
            if (::isKindOf(attribute->type, type)) {
                found = attribute;
                return true;
            }
        }
    }
    return false;
}

/* derived name: the first Object016ce0b0 (or an object of a class derived
 * from it) held by an active component of the node (bit 1 of its flags
 * clear, its int at +0x30 non-zero: leaf_01003640.cpp's test) named
 * `name`; null when none is or there is no node. The components are
 * scanned under the node's reader count (nextComponent: the first drop's
 * address folded, `lock dec dword [r13+0x30]`, the second's the call's,
 * `lock dec dword [r12]`). The scan stands inside the node's test, as
 * FUN_0075d2f0's does: no node and the scan's end share one `return 0`
 * (one null store, 0x75ec53, reached from 0x75eafb, 0x75eb6d and 0x75ec4d) */
static inline Object016b9108 *findObject(Object016b85e0 *node, const Name &name) /* derived name */
{
    if (node) {
        unsigned next = 0;
        Object016b9108 *found;
        if (nextAttribute(node, name, D_5826740, next, found))
            return found;
    }
    return 0;
}

/* derived names: a reference made from that search: FUN_0075eae0 is its
 * constructor (the object written through rdi and no `mov rax, rdi`: not
 * a value returned through the hidden pointer, cookbook 17020; the slot
 * is stored once, the pointer then its count raised, or 0). Its two
 * callers (FUN_0073be10, FUN_007684b0) pass the node and a Name at +0x269c
 * of their object. */
// NONMATCHING: 112/126, 419 bytes of 419 (rounds 2356C, 2880F): every instruction is the base's; in the
// attributes' search (0x75eba2 to 0x75ebd3, 0x75ec69 to 0x75ec7e) the base holds the attribute in rdx,
// the type in rsi and the counter in edi, the build the type in rdx, the counter in esi and the
// attribute in rdi
struct ObjectRef0075eae0 : Ref00503fb0<Object016b9108> { /* derived name */
    ObjectRef0075eae0(Object016b85e0 *node, const Name &name);
};

ObjectRef0075eae0::ObjectRef0075eae0(Object016b85e0 *node, const Name &name)
    : Ref00503fb0<Object016b9108>(findObject(node, name))
{
}

/* derived names: FUN_0075e950 and FUN_0075ec90 search the node's active
 * records (GameObjectExt, as findObject) named `name` for an attribute of
 * a type: FUN_0075e950 the first record's first attribute of the type
 * D_5826740 points to ("PhysicsExtraAttr"), null when that record has none;
 * FUN_0075ec90 every record's first of the type D_58143c8 points to
 * ("CharacterAttachedWork"), the last one found kept. The attributes are
 * counted unsigned and read through Array05943280::at (`movsxd` in the loop,
 * `jb` at its end); FUN_0075e950's object is kept and cleared at each miss
 * (`mov r12d, 0` in the latch), so a hit is returned without a test */
extern Type00503fb0 *D_58143c8; /* derived name */

Object016ce0b0 *FUN_0075e950(Object016b85e0 *node, const Name &name) /* derived name */
{
    if (!node)
        return 0;
    unsigned next = 0;
    for (Object01343880 *found = node->nextComponent(D_581b510, next); found;
         found = node->nextComponent(D_581b510, next)) {
        GameObjectExt *component = static_cast<GameObjectExt *>(found);
        if ((component->flags5c & 1) || component->unknown30 == 0 || !(component->name == name))
            continue;
        Object016b9108 *attribute = 0;
        for (unsigned i = 0; i < component->attributes.size(); ++i) {
            attribute = component->attributes.at(i);
            if (::isKindOf(attribute->type, D_5826740))
                break;
            attribute = 0;
        }
        return static_cast<Object016ce0b0 *>(attribute);
    }
    return 0;
}

// NONMATCHING: 543 bytes for 502, 147 of 151 instructions in the base's order (round 2880F, in a
// mini). The three copies of the search are the base's. Left: the base holds the attribute found in
// r14 and the components' type in rbx (0x75ecba, 0x75ed90, 0x75ee05) and reads the name from its slot
// at each use (0x75ed3c); the build holds the attribute in rbx and the name in r14, and stores the
// attribute kept at the loop's head, not behind the third search (0x75ee61)
Object016b9108 *FUN_0075ec90(Object016b85e0 *node, const Name &name) /* derived name */
{
    if (!node)
        return 0;
    Object016b9108 *work = 0;
    Object016b9108 *found;
    unsigned next = 0;
    while (nextAttribute(node, name, D_58143c8, next, found))
        work = found;
    return work;
}
