/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeb28.h"

/* FUN_00826c90, the complete destructor. The reference at +0xc8 is tested
 * before its exchange (`mov rbx, [rdi+0xc8]; test rbx, rbx; je` past the
 * exchange's loop); each node of the array is read at a signed index
 * (`movsxd r14, r12d`) against the unsigned count (`jb`), passed on, and its
 * reference emptied by exchange at the array read again. FUN_008271c0, the
 * deleting destructor, calls it and frees the object.
 * NONMATCHING FUN_00826c90: the array lock's wait loop: the base copies the
 * exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no
 * source form gives it (docs/DECISIONS.md D88). */
Object016aeb28::~Object016aeb28()
{
    if (heldc8.get())
        heldc8.clear();
    nodes.lock.lock();
    for (int i = 0; i < nodes.size(); ++i) {
        FUN_00822b10(nodes.begin()[i].get());
        nodes.begin()[i].clear();
    }
    nodes.lock.unlock();
}
