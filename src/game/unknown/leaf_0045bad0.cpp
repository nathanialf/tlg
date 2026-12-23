/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_children0045b950.h"
#include "tlg_game_component002a45c0.h"
#include "tlg_game_simplesoldierai2ext.h"

extern const Name D_57d5368; /* derived name: the joint's name */
extern const Name D_57d52a0; /* derived name: the key of a child's record */
extern const Name D_57d5494; /* derived name: the record's name looked for */

/* derived name: the child of the soldier's joint the name at 0x57d5368 names
 * whose record under the key at 0x57d52a0 carries the name at 0x57d5494, or
 * null (FUN_00469830 and FUN_004702d0 pass the soldier's component) */
// NONMATCHING: the way out (97 of 100 with jointIndex inlined, 378 bytes of 383): the base keeps
// the exit's number after the lock is given back (`cmp r15d, 2; jne; xor r15d, r15d` then
// `test r15d, r15d; cmovne rax, rbx`: the number of an enclosing scope's exit, 0 or the loop's),
// where this build returns the child on the loop's number alone (`cmp r15d, 2; jne; xor ebx, ebx;
// mov rax, rbx`) and so counts in r15 and keeps the key's address in r14
// Measured at the unit stage (round 1702E, IR after every pass, FUN_0045f4e0's body): a scope
// around the whole body that holds a local (its end falling out to the `return 0`) forms the
// second number as the base has it (phi [0: the scope's end and the null test], [the first
// number]) at the first SROA; the unit's first Value Propagation then knows the first number is
// 1 where it is not 2 and InstCombine folds the select. A destructor call in the loop's body
// does not keep it. What keeps the range from that pass in the base is not found.
Object016b85e0 *FUN_0045bad0(SimpleSoldierAi2Ext *soldier) /* derived name */
{
    if (soldier->skeleton.model) {
        const s16 index = soldier->skeleton.jointIndex(D_57d5368);
        if (index >= 0) {
            if (const Joint0148a5e0 *joint = soldier->skeleton.model->joints.at(index)) {
                for (ChildIterator0045b950<Joint0148a5e0> child(joint); !child.done();
                     child.next()) {
                    Object016b85e0 *node = child.get();
                    const GameObjectExt *record = FUN_002a45c0(node, &D_57d52a0, 0);
                    if (record && record->name58 == D_57d5494)
                        return node;
                }
            }
        }
    }
    return 0;
}
