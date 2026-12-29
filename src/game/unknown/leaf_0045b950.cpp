/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_children0045b950.h"
#include "tlg_game_component002a45c0.h"
#include "tlg_game_component0045b950.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_simplesoldierai2ext.h"

extern const Name D_57d548c; /* derived name: the joint's name */
extern const Name D_57d52a0; /* derived name: the key of a child's record */
extern const Name D_57d5490; /* derived name: the record's name looked for */

/* derived name: the child of the joint the name at 0x57d548c names whose
 * record under the key at 0x57d52a0 carries the name at 0x57d5490, or null */
// NONMATCHING: the way out (97 of 100 with jointIndex inlined, 378 bytes of 383): the base keeps
// the exit's number after the lock is given back (`cmp r15d, 2; jne; xor r15d, r15d` then
// `test r15d, r15d; cmovne rax, rbx`): the first number (1 the return, 2 the loop's end) is a phi of constants here when
// the unit's last Value Propagation runs, which then folds the second one (0 or the first) away. A
// third number that lives until the link would keep it (inferred). Measured (round 2312S, a diagnostic and no text of
// the developers'): a local in the loop's body whose destructor is a call at the unit's stage and
// empty at the link, left by `continue`, keeps the second number here too (and
// makes FUN_0045f4e0 equal); the child then becomes a select ahead of the return (`cmove r15, rbx`),
// which the base does not have. What that local was is not known: the base shows no trace of it.
Object016b85e0 *FUN_0045b950(const SimpleSoldierAi2Ext *component) /* derived name */
{
    if (component->skeleton.model) {
        const s16 index = component->skeleton.jointIndex(D_57d548c);
        if (index >= 0) {
            if (const Joint0148a5e0 *joint = component->skeleton.model->joints.at(index).get()) {
                for (ChildIterator0045b950<Joint0148a5e0> child(joint); !child.done();
                     child.next()) {
                    Object016b85e0 *node = child.get();
                    const GameObjectExt *record = FUN_002a45c0(node, &D_57d52a0, 0);
                    if (record && record->name58 == D_57d5490)
                        return node;
                }
            }
        }
    }
    return 0;
}
