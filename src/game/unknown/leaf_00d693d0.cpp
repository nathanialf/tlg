/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* _ZN14Object016c8208C2Ev (tlg_game_object016c8208.h): the root made under
 * the name "_tasks" (its temporary released before the vtable's store), the
 * members in their order, then the flag 8 at +0x100 set (0xd693ab: `or byte
 * [rbx+0x100], 8`, after the members' stores) */
// NONMATCHING: not shown equal: the clear of +0xe8 ends at +0x110 as the base's (+0x110 and +0x114 volatile,
// each from its lock-prefixed update; +0x118 plain, round 1518D: ymm at +0xe8, qword at +0x108, then the dwords
// in place, every store from the vptr to +0x1b8 as the base in a mini with leaf_0139e0d0.cpp); the mini differs
// only before and around them:
// the name's temporary reloaded from its slot where the base keeps it in r14, and the thread's heap read through
// __tls_get_addr (the mini's form; the module's is initial-exec); the whole module not measured this round
Object016c8208::Object016c8208()
    : Object016b9108(Name("_tasks")), mainThread(0), threadStarted(0), threadEnded(0), flags(0),
      unknown101(), unknown104(0), unknown108(0), unknown10c(0), waits(0), workers(0), stopping(0),
      workerThreads(0), signals(0), sema1a8(0), sema(0), unknown1b8(0)
{
    flags |= 8;
}

/* _ZN14Object016c8208D1Ev, the complete destructor (tlg_game_object016c8208.h):
 * the five queues emptied under their locks, the semaphores at +0x1b0 and
 * +0x1a8 deleted and cleared; the members' destructors and the root's
 * follow. FUN_00d69ca0, slot 1, is the deleting one. */
// NONMATCHING: the queues' lock waits: the base copies the exchange's flags (`pushfq; pop rax; push rax;
// popfq`), as FUN_00c9aac0's (leaf_00c9aac0.cpp); single-unit 1965 bytes against 2241 since the queues' clear()
// is declared inline (round 1844C; 710 before), the difference not worked
Object016c8208::~Object016c8208()
{
    queueb8.clear();
    queued0.clear();
    queue148.clear();
    queue160.clear();
    queue190.clear();
    if (sema) {
        sceKernelDeleteSema(sema);
        sema = 0;
    }
    if (sema1a8) {
        sceKernelDeleteSema(sema1a8);
        sema1a8 = 0;
    }
}
