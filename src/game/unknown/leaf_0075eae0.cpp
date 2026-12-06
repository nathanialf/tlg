/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016ce0b0.h"

extern Type00503fb0 *D_581b510; /* derived name: the components' type */
extern Type00503fb0 *D_5826740; /* derived name: Object016ce0b0's type (leaf_00a04b00.cpp) */

/* derived names: a component of the type D_581b510 points to with its own
 * array of objects at +0x68 (count +0x70); not traced otherwise.
 * PROVISIONAL: the two fields lie inside Component00503fb0's unknown5d
 * (tlg_game_node.h) and belong there; written here they fall after the
 * base's 0x8c bytes (+0x98 in the build), until the header gains them */
struct Component0075eae0 : Component00503fb0 { /* derived name */
    Object016b9108 **objects;                  /* +0x68 in the base */
    unsigned objectCount;                      /* +0x70 in the base */

    Object016b9108 *objectAt(int index) const /* derived name */
    {
        return objects[index];
    }
};

/* derived name: the first Object016ce0b0 (or an object of a class derived
 * from it) held by an active component of the node (bit 1 of its flags
 * clear, its int at +0x30 non-zero: leaf_01003640.cpp's test) named
 * `name`; null when none is or there is no node. The components are
 * scanned under the node's reader count (nextComponent: the first drop's
 * address folded, `lock dec dword [r13+0x30]`, the second's the call's,
 * `lock dec dword [r12]`) */
static inline Object016b9108 *findObject(Object016b85e0 *node, const Name &name) /* derived name */
{
    if (!node)
        return 0;
    unsigned next = 0;
    for (Component00503fb0 *found = node->nextComponent(D_581b510, next); found;
         found = node->nextComponent(D_581b510, next)) {
        if ((found->flags5c & 1) || found->unknown30 == 0 || !(found->name == name))
            continue;
        Component0075eae0 *component = static_cast<Component0075eae0 *>(found);
        for (unsigned i = 0; i < component->objectCount; ++i)
            if (::isKindOf(component->objectAt(i)->type, D_5826740))
                return component->objectAt(i);
    }
    return 0;
}

/* derived names: a reference made from that search: FUN_0075eae0 is its
 * constructor (the object written through rdi and no `mov rax, rdi`: not
 * a value returned through the hidden pointer, cookbook 17020; the slot
 * is stored once, the pointer then its count raised, or 0). Its two
 * callers (FUN_0073be10, FUN_007684b0) pass the node and a Name at +0x269c
 * of their object. */
// NONMATCHING: the objects' array offsets wait for tlg_game_node.h (Component0075eae0's note).
// Module-only otherwise (single-unit, isKindOf is a call): in a module probe with
// func_00503fb0.cpp, offsets aside, one register pair is left: in the objects' search the base counts in edi
// and finds into rdx, the build counts in edx and finds into rdi (a helper with a found
// variable and a break, as componentLocked, moves the node to r12 and loses the folded drop)
struct ObjectRef0075eae0 : Ref00503fb0<Object016b9108> { /* derived name */
    ObjectRef0075eae0(Object016b85e0 *node, const Name &name);
};

ObjectRef0075eae0::ObjectRef0075eae0(Object016b85e0 *node, const Name &name)
    : Ref00503fb0<Object016b9108>(findObject(node, name))
{
}
