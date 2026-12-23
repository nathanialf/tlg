/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00481ec0.h"

/* FUN_00481c10: the soldier put in the group of the name. Nothing is done
 * when its group has that name already; out of a named group the soldier's
 * bit is taken (when it has a name of its own) and the group, left with no
 * soldier, is taken off the holder's list and deleted. The empty name gives
 * the soldier the holder's group at +0xa8; another name the group of that
 * name on the list, made (0x10 bytes) and appended when there is none, and
 * the soldier's bit set in it (when it has a name of its own). */
// NONMATCHING: 169/176, 685 bytes for 685 (also in a mini with leaf_00458fe0.cpp). Left: after
// the new group's allocation the base copies the pointer to rbx after `lea rcx, D_17ac870`
// (the build copies first and takes rax for the table), and the bit set at the end is `or
// rdx, rax` (the mask's register) where the build ties the bit's (`or rax, rdx`); `bit |
// mask` compiles the same as `mask |= bit`.
void FUN_00481c10(Object00481ec0 *holder, SimpleSoldierAi2Ext *soldier,
                  const Name &name) /* derived name */
{
    Record00458fe0 *group = soldier->record;
    if (group) {
        if (name == group->name)
            return;
        if (group->name.index != 0) {
            if (soldier->name3e4.index != 0) {
                const u64 bit = 1ull << (soldier->number3a0 & 31);
                if (group->mask8 & bit) {
                    group->mask8 &= ~bit;
                    --group->count4;
                }
            }
            if (group->count4 == 0) {
                int index = -1;
                for (unsigned i = 0; i < holder->groups.size(); ++i) {
                    if (holder->groups[i] == group) {
                        index = i;
                        break;
                    }
                }
                if (index >= 0) {
                    holder->groups.at(index) = 0;
                    holder->groups.removeAt(index);
                }
                delete group;
            }
        }
    }
    if (name.index == 0) {
        soldier->setRecord(holder->record);
        return;
    }
    Record00458fe0 *found = 0;
    for (s64 i = 0; i < (int)holder->groups.size(); ++i) {
        if (holder->groups[i]->name == name) {
            found = holder->groups[i];
            break;
        }
    }
    if (!found) {
        found = new Record00458fe0(name);
        holder->groups.push(found);
    }
    soldier->setRecord(found);
    if (soldier->name3e4.index != 0) {
        const u64 bit = 1ull << (soldier->number3a0 & 31);
        if (!(found->mask8 & bit)) {
            found->mask8 |= bit;
            ++found->count4;
        }
    }
}
