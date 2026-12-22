/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_charactercontrollerext.h"
#include "tlg_game_object016ae1c0.h"

extern Type00503fb0 *D_57db090; /* derived name: the component's type (leaf_0045e3a0.cpp) */

/* derived names: what the references of the array at +0x348 point to, as
 * far as FUN_008043f0 reads them: the name of the slot it goes with */
struct Reference008043f0 : public Object016b9108 { /* derived name */
    Name slotName;                                 /* +0x24 */
};

/* derived names: the component of the type D_57db090 points to, as far as
 * FUN_008043f0 writes it (bit 2 of the byte at +0x4d; declared in
 * tlg_game_object016ae1c0.h) */
struct Component008043f0 : public Object016b9108 { /* derived name */
    u8 unknown24[0x29];
    u8 flags4d; /* +0x4d */
    u8 unknown4e[0x3a];
    Name name88; /* +0x88: emptied by FUN_007f4cd0 */
};

extern const Type00503fb0 *D_58143e0; /* the type of CharacterControllerExt */

/* derived name: whether a slot of `slots` is named `name`; the first such
 * slot is left in `slot` */
static inline bool findSlot(const Array05943280<Ref00503fb0<Object016b9108>> &slots,
                            const Name &name, Slot016ae1c0 *&slot) /* derived name */
{
    for (unsigned i = 0; i < slots.size(); ++i) {
        if (slots.at(i).get()->name == name) {
            slot = Slot016ae1c0::of(slots.at(i).get());
            return true;
        }
    }
    return false;
}

// NONMATCHING: 138/155 at size (591 bytes) in a mini with func_00503fb0.cpp and func_00c14bc0.cpp: left,
// the two searches' registers only: the base finds the slot in rbx with the array in rdx and the counter in
// edi / esi, the build finds it in rdx with the array in rsi and the counter in ebx / edi. The slot found as
// its own class or as the root class gives the same code.
void Object016ae1c0::FUN_008043f0(int index) /* derived name */
{
    if (Reference008043f0 *reference = references348.at(index)) {
        Slot016ae1c0 *slot;
        if ((findSlot(table260->DemoUseChara, reference->slotName, slot) ||
             findSlot(slots298, reference->slotName, slot)) &&
            slot) {
            if (Object016b85e0 *node = slot->unknown80.get()) {
                Component008043f0 *component = static_cast<Component008043f0 *>(
                    static_cast<Object016b9108 *>(node->component(D_57db090)));
                if (component) {
                    Object016ae088 *table = table260;
                    const int at = table->entries550.find(component);
                    if (at != -1) {
                        component->flags4d &= ~4;
                        table->entries550.removeAt(at);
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
void Slot016ae1c0::FUN_007f4cd0(Object016ae088 *table)
{
    if (Object016b85e0 *node = unknown80.get()) {
        if (table) {
            Component008043f0 *component = static_cast<Component008043f0 *>(
                static_cast<Object016b9108 *>(node->component(D_57db090)));
            if (table->entries550.find(component) == -1) {
                if (component)
                    component->name88 = Name();
                CharacterControllerExt *other =
                    static_cast<CharacterControllerExt *>(unknown80.get()->component(D_58143e0));
                if (other)
                    other->demoGraphName = Name();
            }
        }
        unknown80.clear();
    }
    slotsa0.clear();
}
