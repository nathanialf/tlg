/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_node0082f070.h"
#include "tlg_sce_kernel.h"

void FUN_0082e490(Node0082f070 *node); /* derived name: not traced */

/* derived names: a callback the game polls with its context: FUN_0082ee90
 * with the node it is to bring to state 3 */
struct Callback05938c40 { /* derived name */
    int (*callback)(Node0082f070 *node);
    Node0082f070 *node;
};

/* derived names: what the game holds at +0x38, as read here: flags at
 * +0x10c other threads read, changed only by atomic and and or */
struct Waiting05938c40_38 { /* derived name */
    u8 unknown0[0x10c];
    int flags10c; /* +0x10c */
};

/* derived names: the object the pointer at 0x5938c40 holds, as read here:
 * the callbacks it polls at +0x8, the object at +0x38 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Callback05938c40> callbacks; /* +0x8 */
    u8 unknown20[0x18];
    Waiting05938c40_38 *unknown38; /* +0x38 */

    /* marks the object at +0x38 waiting: bit 0 cleared, bit 3 set */
    void markWaiting() /* derived name */
    {
        __sync_fetch_and_and(&unknown38->flags10c, ~1);
        __sync_fetch_and_or(&unknown38->flags10c, 8);
    }
};

extern Object05938c40 *D_5938c40;
extern int D_581c5e4; /* derived name: while it is set the wait goes on */

/* derived names: asks a node and its children (first) for state 2, for a
 * node whose stage text does not rule the current stage out: one in state 3
 * hands its tree on (FUN_0082de00), one in state 2 is stepped toward state 3
 * at once (FUN_0082e290 as a root); any other goes to FUN_0082e490 and then,
 * with `poll`, the game is left a callback that steps it when it gets
 * there (FUN_0082ee90), or, without, the thread waits for it a frame
 * (33000 microseconds) at a time, the flags at +0x10c of the game's object
 * at +0x38 marked (bit 3 set, bit 0 cleared) while it waits, and steps it */
void FUN_0082eba0(Node0082f070 *node, int poll)
{
    if (node->outOfStage())
        return;
    for (Node0082f070 *const *child = node->children.begin(), *const *end = node->children.end();
         child != end; ++child)
        FUN_0082eba0(*child, poll);
    node->request = 2;
    if (node->state == 3) {
        FUN_0082de00(node);
        return;
    }
    if (node->state == 2) {
        FUN_0082e290(node, 0, poll);
        return;
    }
    FUN_0082e490(node);
    if (poll) {
        Callback05938c40 *entry = D_5938c40->callbacks.append();
        entry->callback = FUN_0082ee90;
        entry->node = node;
        return;
    }
    while (D_581c5e4 != 0 || node->state != 2) {
        SceKernelTimespec time;
        SceKernelUseconds timeout = 33000;
        time.tv_sec = 0;
        time.tv_nsec = 33000000;
        SceKernelEqueue queue = D_16dc0a8;
        if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
            SceKernelEvent event;
            int count = 0;
            sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
        } else {
            sceKernelUsleep(33000);
        }
        D_5938c40->markWaiting();
    }
    __sync_fetch_and_and(&D_5938c40->unknown38->flags10c, ~8);
    FUN_0082e290(node, 0, 0);
}
