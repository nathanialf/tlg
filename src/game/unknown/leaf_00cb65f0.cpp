/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"

/* derived names: the constructor of Object016b9108 (vtable 0x16b9108), called
 * by the creators of every derived class after they allocate the object, take
 * the lock at 0x59458a4 and leave the type at 0x59458a8 (FUN_002188b0): the
 * fields cleared in their order (the flags at +0x16 keep bit 6 and their high
 * byte: `and byte [rbx+0x16], 0x40`), the creator's type taken and its slot
 * and the lock cleared, the name assigned, the type stored. While the
 * registry's word at +0x1024 is set a reference to the object is kept: in the
 * thread's own list on a thread whose flag is set (FUN_00cbd1a0, a tail
 * call), else in the registry's list under its lock. */
// NONMATCHING: 702 bytes for 731, the first 48 instructions equal: D88's pushfq after the list lock's two exchanges
// (0xcb644f, 0xcb6508); the word at +0x1024 is loaded once before the thread flag's branch (`mov edi, [r15+0x1024]`)
// where the base reads it in each arm (0xcb6400, `cmp [rcx+0x1024], 0` at 0xcb642a); after the append the build
// reads the reference's pointer back from its slot and tests it, where the base keeps the object in rbx and tests
// it once before the append (0xcb6519; the lock's fast path jumps past the test, 0xcb6460)
Object016b9108::Object016b9108(const Name &name) : name10(), unknown14(0)
{
    /* bit 6 and the high byte survive the construction, the other bits are
     * cleared before the type and the flags (0xcb6362) */
    flags16 &= ~0xbf;
    type = 0;
    flags = 0;
    Type00503fb0 *made = D_59458a8;
    D_59458a8 = 0;
    D_59458a4.unlock();
    this->name = name;
    type = made;
    Object05945a38 *registry = D_5945a38;
    if (D_16dc098) {
        FUN_00cbd1a0(registry->keepMade, this);
        return;
    }
    if (registry->keepMade) {
        registry->released.lock.lock();
        registry->released.add(Ref00503fb0<Object016b9108>(this));
        registry->released.lock.unlock();
    }
}

/* derived names: the complete destructor of Object016b9108 (vtable
 * 0x16b9108): the body is empty and the two names are destroyed, +0x10 then
 * +0xc. FUN_00cb6670, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016b9108::~Object016b9108() {}
