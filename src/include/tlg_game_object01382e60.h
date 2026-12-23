/* src/include/tlg_game_object01382e60.h: the record FUN_01382e60 destroys
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01382E60_H
#define TLG_GAME_OBJECT01382E60_H

#include "tlg_game_node.h"

/* derived names: a record without a vtable, 0x18 bytes: a word at +0x0
 * and two counted references, destroyed from the last to the first, each
 * dropped with its pointer cleared first. The callers show a destructor
 * (0x1382e60 runs where a member, a local or an array's element is
 * destroyed). It is the result slot 6 of Object016b1928 returns
 * (FUN_009f37a0: a word not zero ends the walk over the children); the
 * referenced objects' classes are not traced. */
struct Object01382e60 /* derived name */
{
    /* a result over an object held by pointer: the word, the first
     * reference made from the pointer, the second empty (0x9f3822 to
     * 0x9f383c: `mov dword [r13], 0; mov [r13+8], r14`, the count raised,
     * `mov qword [r13+0x10], 0`; the same with 1 at 0xf51d25). The caller's
     * null way stores the zero it tested (0x9f38a8, 0xf51dab), so the
     * reference is made from the caller's pointer, not copied from the
     * memory of another reference */
    Object01382e60(int status, Object016b9108 *object) : status(status), unknown8(object) {}

    /* a result made whole: the word and the two references, each made from
     * its argument's pointer (FUN_01384830: the second one's raise and the
     * argument's release share the count's address, `lea rbx, [r13+8]; lock
     * inc [rbx]; cmp [rbx]` at 0x13848e0, where a copy forms it again) */
    Object01382e60(int status, Ref00503fb0<Object016b9108> first,
                   Ref00503fb0<Object016b9108> second)
        : status(status), unknown8(first.get()), unknown10(second.get())
    {
    }

    ~Object01382e60();

    /* FUN_00f54b50 (leaf_00f54b50.cpp): member by member, the word stored,
     * then the references at +0x8 and +0x10 exchanged; nothing handed back */
    void operator=(const Object01382e60 &other);

    int status; /* +0x0: not zero ends FUN_009f37a0's walk (derived name) */
    Ref00503fb0<Object016b9108> unknown8;  /* +0x8 */
    Ref00503fb0<Object016b9108> unknown10; /* +0x10 */
};

#endif
