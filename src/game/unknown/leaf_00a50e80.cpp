/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b1d98.h"

/* derived names: FUN_00a51a40 appends a reference to an array of references
 * to Object016b1d98 (tlg_game_array.h's push; the growth is the header's);
 * the body is FUN_001b59d0's byte for byte. Called from 5 sites in 3
 * functions (FUN_00a4a4e0, FUN_00a50e80, FUN_00a51060), on the arrays at
 * +0x358 and +0x370 of tlg_game_member057c9390_78.h. Never inlined (D106):
 * every reference is a call. The two below see its body: the release after
 * the call reads the counter through the raise's address (`cmp dword ptr
 * [rbx], 0xdeadc0de`, rbx = the object + 8), as only a callee known not to
 * keep the reference allows */
NOINLINE void FUN_00a51a40(Array05943280<Ref00503fb0<Object016b1d98>> *array,
                           const Ref00503fb0<Object016b1d98> &value) /* derived name */
{
    array->push(value);
}

/* derived name: adds a reference to the object to the member's array at
 * +0x358 under the array's lock at +0x36c (`lock cmpxchg [r15+0x36c]` at
 * 0xa50eb1, the array at `add r15, 0x358` 0xa50f75); called by FUN_00a2fca0
 * (0xa301d7) */
void FUN_00a50e80(Member057c9390_78 *member, Object016b1d98 *object)
{
    member->objects358.lock.lock();
    FUN_00a51a40(&member->objects358, Ref00503fb0<Object016b1d98>(object));
    member->objects358.lock.unlock();
}

/* derived name: the same on the array at +0x370 (its lock at +0x384,
 * 0xa51091); FUN_00a2fc50 (slot of Object016b1d98's vtable at 0x16b1df0)
 * hands it the node when +0x254 is set and its type is 1 */
void FUN_00a51060(Member057c9390_78 *member, Object016b1d98 *object)
{
    member->objects370.lock.lock();
    FUN_00a51a40(&member->objects370, Ref00503fb0<Object016b1d98>(object));
    member->objects370.lock.unlock();
}
