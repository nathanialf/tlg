/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae1c0.h"

extern Type00503fb0 *D_57db090; /* derived name: the component's type (leaf_0045e3a0.cpp) */

/* derived names: what the references of the array at +0x348 point to, as
 * far as FUN_008043f0 reads them: the name of the slot it goes with */
struct Reference008043f0 : public Object016b9108 { /* derived name */
    Name slotName;                                 /* +0x24 */
};

/* derived names: the component of the type D_57db090 points to, as far as
 * FUN_008043f0 writes it (bit 2 of the byte at +0x4d) */
struct Component008043f0 : public Object016b9108 { /* derived name */
    u8 unknown24[0x29];
    u8 flags4d; /* +0x4d */
    u8 unknown4e[0x3a];
    Name name88; /* +0x88: emptied by FUN_007f4cd0 */
};

extern const Type00503fb0 *D_58143e0; /* derived name: a second component type */

/* derived names: the component of the type D_58143e0 points to, as far as
 * FUN_007f4cd0 writes it */
struct Component007f4cd0 : public Object016b9108 { /* derived name */
    u8 unknown24[0x84];
    Name namea8; /* +0xa8 */
};

/* derived names: an entry of 24 bytes of the table's list at +0x550,
 * found by its component */
struct Entry008043f0 { /* derived name */

    bool operator==(const Component008043f0 *other) const
    {
        return component == other;
    }

    Component008043f0 *component; /* +0x0 */
    u8 unknown8[0x10];
};

struct Table016ae1c0 { /* derived name */
    u8 unknown0[0xd8];
    Array05943280<Ref00503fb0<Object016b9108>> slotsd8; /* +0xd8 */
    u8 unknownf0[0x460];
    Array05943280<Entry008043f0> entries550; /* +0x550 */
};

/* derived name: whether a slot of `slots` is named `name`; the first such
 * slot is left in `slot` */
static inline bool findSlot(const Array05943280<Ref00503fb0<Object016b9108>> &slots,
                            const Name &name, Object016b9108 *&slot) /* derived name */
{
    for (unsigned i = 0; i < slots.size(); ++i) {
        if (slots.at(i).get()->name == name) {
            slot = slots.at(i).get();
            return true;
        }
    }
    return false;
}

// NONMATCHING: 593 bytes for 591 in a mini with func_00503fb0.cpp (isKindOf is the link's inline; round
// 1342C, 3 compiles): the blocks and the branches are the base's (the second search runs only when the
// first finds nothing, the found slot then tested); left: register assignment (this in r12 for r15, the
// loops' counters and arrays swapped) and the reader count's address kept in r15 across FUN_01331c10 where
// the base forms it again (`lock dec dword ptr [r12+0x30]`, 0x8044f8). Next: the node's live range over the
// lock call (the base keeps the node, here the count's address)
void Object016ae1c0::FUN_008043f0(int index) /* derived name */
{
    if (Reference008043f0 *reference =
            static_cast<Reference008043f0 *>(references348.at(index).get())) {
        Object016b9108 *found;
        if ((findSlot(table260->slotsd8, reference->slotName, found) ||
             findSlot(slots298, reference->slotName, found)) &&
            found) {
            Slot016ae1c0 *slot = Slot016ae1c0::of(found);
            if (Object016b85e0 *node = static_cast<Object016b85e0 *>(slot->unknown80.get())) {
                Component008043f0 *component = static_cast<Component008043f0 *>(
                    static_cast<Object016b9108 *>(node->component(D_57db090)));
                if (component) {
                    const int at = table260->entries550.find(component);
                    if (at != -1) {
                        component->flags4d &= ~4;
                        table260->entries550.removeAt(at);
                    }
                }
            }
        }
    }
    references348.removeAt(index);
}

/* FUN_007f4cd0: the node's component of the type D_57db090 points to looked
 * for in the table's list (null or not); with no entry there, its name and
 * the name of the node's component of the type D_58143e0 points to are
 * emptied (the node read again for the second search) */
// NONMATCHING: 641 bytes for 657 in a mini with func_00503fb0.cpp (round 1347C, 2 compiles): the blocks,
// both searches, the list's find and the two names' emptying are the base's; left FUN_008043f0's residual:
// the first search's reader count address is kept across FUN_01331c10 and spilled (`mov [rbp-0x38],
// rdi`, frame 0x18 for the base's 8) where the base keeps the node and forms `lock dec [r13+0x30]`
// again (0x7f4d58; the second search does fold here), so every register after it is renamed. Next: why
// the first unlock's address is the lock's value here (CodeGenPrepare does not sink an atomicrmw's
// address in 3.7.1; the per-unit IR of the two searches compared)
void Slot016ae1c0::FUN_007f4cd0(Table016ae1c0 *table)
{
    if (Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown80.get())) {
        if (table) {
            Component008043f0 *component = static_cast<Component008043f0 *>(
                static_cast<Object016b9108 *>(node->component(D_57db090)));
            if (table->entries550.find(component) == -1) {
                if (component)
                    component->name88 = Name();
                Component007f4cd0 *other =
                    static_cast<Component007f4cd0 *>(static_cast<Object016b9108 *>(
                        static_cast<Object016b85e0 *>(unknown80.get())->component(D_58143e0)));
                if (other)
                    other->namea8 = Name();
            }
        }
        unknown80.clear();
    }
    slotsa0.clear();
}
