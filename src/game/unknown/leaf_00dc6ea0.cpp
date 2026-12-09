/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* derived name: a userdata's finalize (leaf_00dc6470.cpp) */
int FUN_00dc6470(HksCollector *collector, lua_State *s, HksUserdata *userdata);

class GarbageCollector
{
  public:
    static int luaWrapper_finalizeUserdata(lua_State *s);
};

/* GarbageCollector::luaWrapper_finalizeUserdata (the name its registration
 * in FUN_00dc6590 gives the VM): the userdata waiting for their finalizers
 * are finalized and freed, each one's weight taken from the collector's
 * budget; one found marked again is kept (back in the list). Returns 1 with
 * true (1) pushed as a number once the list is done, false (0) when the
 * budget ran out first. While the state is closed every one is finalized. */
// NONMATCHING: 604 bytes for 605, 39/142 in the whole module since round 1626E (608 before; round 1263B, 2 compiles; the collector's address made
// before the closing test, as the base's `lea rax, [r14+0x58]` spilled at 0xdc6ec5). Left: (1) the
// budget's floor is read through the collector's spilled address here (`cmp eax, [rcx]`), off the
// global in the base (`cmp eax, [r14+0x58]`): the base's collector is not the same expression as
// the floor's field (lead: the collector a member object of the global at +0x58, GarbageCollector
// itself, its floor and remaining its first fields); (2) the base keeps `next` in r15 in both loops,
// the build in r12/r13, and the base shares one assertion block between the two frees.
int GarbageCollector::luaWrapper_finalizeUserdata(lua_State *s)
{
    HksGlobal *global = s->global;
    HksCollector *collector = &global->collector;
    if (global->collector.errorJump == reinterpret_cast<jmp_buf *>(-1)) {
        global->collector.finalizingAll = 1;
        for (HksUserdata *userdata = global->collector.pendingUserdata; userdata;) {
            HksUserdata *next = userdata->next;
            global->collector.pendingUserdata = userdata;
            FUN_00dc6470(collector, s, userdata);
            freeBlock(global->collector.state, userdata, userdata->flags >> 10, 0x1b);
            userdata = next;
        }
        global->collector.finalizingAll = 0;
    } else {
        for (HksUserdata *userdata = global->collector.pendingUserdata; userdata;) {
            HksUserdata *next = userdata->next;
            int remaining;
            if (userdata->flags & 1) {
                global->collector.keptUserdata = userdata;
                userdata->flags &= ~1ull;
                global->collector.pendingUserdata = next;
                remaining =
                    global->collector.remaining - global->collector.weights.traverseUserdata;
            } else {
                global->collector.keptUserdata->next = next;
                global->collector.pendingUserdata = userdata;
                const int weight = FUN_00dc6470(collector, s, userdata);
                const size_t size = userdata->flags >> 10;
                next = userdata->next;
                freeBlock(global->collector.state, userdata, size, 0x1b);
                global->collector.pendingUserdata = next;
                remaining = global->collector.remaining - weight;
            }
            if (remaining < global->collector.floor) {
                pushNumber(s, 0);
                return 1;
            }
            global->collector.remaining = remaining;
            userdata = next;
        }
        global->collector.keptUserdata = reinterpret_cast<HksUserdata *>(s->global->userdataHead);
    }
    pushNumber(s, 1);
    return 1;
}
