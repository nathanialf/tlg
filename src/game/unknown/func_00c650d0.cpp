/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_vector.h"
#include "tlg_game_creation.h"
#include "tlg_game_object016b86a0.h"

/* derived names: FUN_00c650d0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then makes the spin lock at 0x593a040
 * (taken by `lock cmpxchg` at 0xb99891) free (its constructor's store of 0,
 * last). */

Lock059458a4 D_593a040; /* derived name */

/* derived names: the registry of Object016b86a0's objects: each constructor
 * appends its object under the lock while fewer than 256 are held and keeps
 * its index at +0x24; the destructor (0xc64ed0) moves the last into its
 * place */
static Object016b86a0 *D_5939840[256]; /* derived name */
static unsigned D_593a044;             /* derived name: the count */

/* FUN_00c64d20: the fields set, then under the registry's lock cleared again
 * and the object appended while there is room */
// NONMATCHING: D88: the registry lock's wait keeps `pushfq; pop rax; push rax; popfq` after the exchange in the base.
// Also open: reset()'s stores (the base: +0x3c alone, then `vmovdqu [+0x40]` and a qword at +0x50, as three 8-byte
// units after a word; the build merges +0x3c..+0x57 into two 16-byte stores) and the append's order (the base
// stores the table entry before the count)
Object016b86a0::Object016b86a0(const Name &name)
    : Object016b9108(name), index(-1), unknown28(0.0f), fogCanceller(0.0f), saoCanceller(0.0f),
      blue(0xff), green(0xff), red(0xff), alpha(0xff), intensity(1.0f)
{
    D_593a040.lock();
    reset();
    if (D_593a044 < sizeof(D_5939840) / sizeof(D_5939840[0])) {
        index = D_593a044;
        D_5939840[D_593a044++] = this;
    }
    D_593a040.unlock();
}

/* FUN_00c64ed0: under the registry's lock, a held object leaves the registry,
 * the last one moved into its place (its index set) and the last entry
 * cleared; then the root's destructor drops the names. FUN_00c650b0, slot 1,
 * is the deleting one. */
// NONMATCHING: D88's `pushfq; pop rax; push rax; popfq` after each exchange of the lock's wait, as the
// constructor's; the root's destructor (leaf_00cb65f0.cpp) is a call single-unit and inline in the module.
Object016b86a0::~Object016b86a0()
{
    D_593a040.lock();
    if (index != -1) {
        unsigned last = D_593a044 - 1;
        if (index < int(last)) {
            Object016b86a0 *moved = D_5939840[last];
            D_5939840[index] = moved;
            moved->index = index;
        }
        D_593a044 = last;
        D_5939840[last] = 0;
    }
    D_593a040.unlock();
}
