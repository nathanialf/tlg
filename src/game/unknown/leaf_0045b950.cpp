/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_children0045b950.h"
#include "tlg_game_component0045b950.h"
#include "tlg_game_joints0148a5e0.h"

extern const Name D_57d548c; /* derived name: the joint's name */
extern const Name D_57d52a0; /* derived name: the key of a child's record */
extern const Name D_57d5490; /* derived name: the record's name looked for */

struct Record002a45c0 { /* derived name */
    u8 unknown0[0x58];
    Name name; /* +0x58 */
};

Record002a45c0 *FUN_002a45c0(Object016b85e0 *node, const Name *key,
                             int unknown2); /* derived name */

/* derived name: the child of the joint the name at 0x57d548c names whose
 * record under the key at 0x57d52a0 carries the name at 0x57d5490, or null */
// NONMATCHING: the way out (97 of 100 with jointIndex inlined, 378 bytes of 383): the base keeps
// the exit's number after the lock is given back (`cmp r15d, 2; jne; xor r15d, r15d` then
// `test r15d, r15d; cmovne rax, rbx`: the number of an enclosing scope's exit, 0 or the loop's),
// where this build returns the child on the loop's number alone (`cmp r15d, 2; jne; xor ebx, ebx;
// mov rax, rbx`) and so counts in r15 and keeps the key's address in r14
Object016b85e0 *FUN_0045b950(const Component0045b950 *component) /* derived name */
{
    if (component->skeleton.model) {
        const s16 index = component->skeleton.jointIndex(D_57d548c);
        if (index >= 0) {
            if (const Joint0148a5e0 *joint = component->skeleton.model->joints.at(index)) {
                for (ChildIterator0045b950<Joint0148a5e0> child(joint); !child.done();
                     child.next()) {
                    Object016b85e0 *node = child.get();
                    const Record002a45c0 *record = FUN_002a45c0(node, &D_57d52a0, 0);
                    if (record && record->name == D_57d5490)
                        return node;
                }
            }
        }
    }
    return 0;
}
