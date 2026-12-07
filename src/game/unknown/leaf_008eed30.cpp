/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ae7e0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the map of names under a lock at +0x30 of the record at
 * +0x108 of the object the pointer at 0x57c9390 holds (leaf_001b3c60.cpp) */
struct Object00a1c420;

struct Member057c9390_108 { /* derived name */
    u8 unknown0[0x30];
    Object00a1c420 *unknown30; /* +0x30 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Member057c9390_108 *unknown108;
};

extern Object057c9390 *D_57c9390;
extern Type00503fb0 *D_581b510; /* derived name: the components' type */
extern Name D_581f904;          /* func_008eefd0.cpp */
extern Name D_581f908;          /* func_008eefd0.cpp */

Name FUN_00a1c590(Object00a1c420 *self, const Name &key); /* derived name */
void FUN_00818e60(Object016ae7e0 *self);                  /* derived name */

/* derived name: slot 7 of the vtable at 0x16b0658 (the class whose
 * destructors are leaf_008eed00.cpp's): the slot 7 of 0x16ae7e0 first
 * (FUN_00818e60, in line), then, when the object has a name at +0x58, that
 * name is looked up in the map of names (FUN_00a1c590) and the answer
 * compared with D_581f904; every component of the node of the type
 * D_581b510 points to named D_581f908 gets its flags at +0x5c set to that
 * answer (1 or 0: the loop unswitched on it). */
// NONMATCHING: in a probe with leaf_00818e60.cpp, func_00503fb0.cpp and leaf_0139e0d0.cpp, 133/170,
// 659 bytes for 659 (round 1320C: the answer an int, `sete; movzx r12d` as the base): left the
// looked-up name's index read once for the compare and the release call (`mov edi, [rbp-0x38]`,
// `mov rax, rdi` before the `lock xadd`) where Name::release reads it again after (eax, then edi).
void FUN_008eed30(Object016ae7e0 *self)
{
    FUN_00818e60(self);
    if (!self->name58.index)
        return;
    int matched = 0;
    if (Object00a1c420 *map = D_57c9390->unknown108->unknown30)
        matched = FUN_00a1c590(map, self->name58) == D_581f904;
    unsigned next = 0;
    for (Component00503fb0 *found = self->node->nextComponent(D_581b510, next); found;
         found = self->node->nextComponent(D_581b510, next)) {
        GameObjectExt *component = static_cast<GameObjectExt *>(found);
        if (component->name == D_581f908) {
            if (matched)
                component->flags5c = 1;
            else
                component->flags5c = 0;
        }
    }
}
