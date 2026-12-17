/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc6c0.h"
#include "tlg_game_holder009530f0.h"

/* derived names: slot 5 of the vtable at 0x16c7ae8 (and of the twelve
 * other classes' vtables that hold it), the first of RefHolder013974c0's
 * functions: with no session held, this object's session in the pool at
 * +0x20 (its entry's, else a new one) opened with a block of the size and
 * kind slots 4 and 3 give; opened, it is put in the pool's table for this
 * object, else it is deleted and the pool emptied; held at +0x30 either
 * way. Whether a session is held. */
// NONMATCHING: 1339 B for 1371 (mini with func_00c14bc0.cpp): the base stores the new entry's
// next through a phi of addresses (`lea rdx, [rcx+0x18]` on the free list's path, `mov rdx,
// rax; add rdx, 0x28` on both of addBlock()'s, as FUN_00c7abc0 does), here through the entry;
// the bucket index then stays in esi, spilled in each arm, where here it takes r15.
int Object016c7ae8::FUN_009531c0(Target01395de0 *)
{
    if (held.get())
        return 1;
    Object016ccc70 *pool = static_cast<Object016ccc70 *>(unknown20.get());
    const unsigned size = slot4();
    const unsigned kind = slot3();
    Object0137cf20 *session;
    if (Entry016ccc70 *entry = pool->table.find(this, this))
        session = entry->value.get();
    else
        session = new Object0137cf20;
    if (session && session->open(size * pool->unknownc, kind)) {
        pool->table.put(this, this, Ref00503fb0<Object0137cf20>(session));
    } else {
        delete session;
        pool->table.clear();
        FUN_009530f0(pool);
        session = 0;
    }
    held.set(session);
    return held.get() != 0;
}

/* derived names: slot 6 of the vtable at 0x16c7ae8 (and of the twelve
 * other classes' vtables that hold it), the second of RefHolder013974c0's
 * functions: this object's session in the pool at +0x20 closed, then the
 * reference at +0x30 emptied */
void Object016c7ae8::slot1()
{
    const Object016ccc70 *pool = static_cast<Object016ccc70 *>(unknown20.get());
    if (Entry016ccc70 *entry = pool->table.find(this, this))
        entry->value.get()->close();
    held.set(0);
}
