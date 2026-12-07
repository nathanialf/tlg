/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8fd0.h"

/* derived names: the object an Object016b8828 holds at +0x280, as its
 * group is read here: an owner at +0x68 whose second name is the group,
 * else its own name at +0x84 */
class Group00c829b0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x44];
    Object016b9108 *owner; /* +0x68 */
    u8 unknown70[0x14];
    Name name84; /* +0x84 */
};

/* derived name: the name index of the group the object's +0x280 holds */
inline unsigned groupOf(const Object016b8828 *object)
{
    const Group00c829b0 *group = static_cast<const Group00c829b0 *>(object->unknown280.get());
    return group->owner ? group->owner->name10.index : group->name84.index;
}

/* derived name: the object put at the end of the list of its group, under
 * the registry's mutex, and given its place there; -1 when no list is its
 * group's or the list is full */
inline void addToList(Registry0593a938 *registry, Object016b8828 *object)
{
    registry->mutex.lock();
    const unsigned group = groupOf(object);
    int slot = -1;
    for (unsigned k = 0; k < 2; ++k) {
        if (registry->listGroups[k] == group) {
            const unsigned count = registry->listCounts[k];
            if (count < registry->listCapacities[k]) {
                registry->listCounts[k] = count + 1;
                registry->lists[k][count] = object;
                slot = count;
            }
            break;
        }
    }
    object->slot = slot;
    registry->mutex.unlock();
}

/* derived names: under the registry's mutex, each held object with bit 0
 * of +0x24 set moved into the list of its group and out of the objects;
 * then each object of either list with that bit set whose group is not the
 * list's taken out (FUN_00c822d0) and put into its group's list */
// NONMATCHING: 933/946 bytes single-unit (2 compiles): every block and instruction class is the base's;
// left: registers (the registry in r13 here, r15 in the base) and the second list's group, read through
// [r13 + 0x74] here, through the address &listGroups[1] the base keeps in a stack slot ([rbp - 0x30],
// set at 0xc829f5) as it keeps the mutex's
void FUN_00c829b0(Registry0593a938 *registry)
{
    registry->mutex.lock();
    for (int i = 0; i < int(registry->objects.size()); ++i) {
        Object016b8828 *object = registry->objects.at(i);
        if (object->unknown24 & 1) {
            addToList(registry, object);
            registry->objects.removeAt(i);
            --i;
        }
    }
    Object016b8828 **list = registry->lists[0];
    for (unsigned i = 0; i < registry->listCounts[0]; ++i) {
        Object016b8828 *object = list[i];
        if ((object->unknown24 & 1) && groupOf(object) != registry->listGroups[0]) {
            FUN_00c822d0(registry, object);
            addToList(registry, object);
        }
    }
    list = registry->lists[1];
    for (unsigned i = 0; i < registry->listCounts[1]; ++i) {
        Object016b8828 *object = list[i];
        if ((object->unknown24 & 1) && groupOf(object) != registry->listGroups[1]) {
            FUN_00c822d0(registry, object);
            addToList(registry, object);
        }
    }
    registry->mutex.unlock();
}
