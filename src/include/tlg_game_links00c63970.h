/* src/include/tlg_game_links00c63970.h: the links an object holds by name
 * and their removal through the links at +0xd0 of the object at 0x5938c40
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LINKS00C63970_H
#define TLG_GAME_LINKS00C63970_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016bdb18.h"

/* derived name: takes one link of the pair out of the object the reference
 * holds (1,186 bytes, not written: it reads the reference's object and its
 * count at +0x30 first; a draft in round 769B, with the removals written as
 * the array's removeSwap, made that instantiation a call and broke
 * FUN_00d68cf0's row, and left the destructor FUN_00b48ef0 unequal: the base
 * calls FUN_00c64690, Array0081aaf0's removeUnordered, for both removals);
 * the names and the reference are references: the body reads each through
 * its register with no null test (`mov rax, [rcx]`, `mov edx, [rsi]`,
 * `mov r14d, [rdx]` from 0xc63981), as FUN_00c633b0's */
void FUN_00c63970(Dispatcher00c644d0 *links, const Name &first, const Name &second,
                  AtomicRef0045c470<Object016bdb18> &reference);

/* derived name: puts one link of the pair in the object the reference
 * holds and the reference in the route of the pair's key; true when it is
 * linked, 1, else 0 (func_00c633b0.cpp; `mov eax, ebx` before the return, a
 * caller tests eax at 0xc5fcd0; Object016b6260's constructor links its object
 * under two names, each with an empty second name; FUN_00c32940 hands it a
 * temporary, 0xc34ddf) */
int FUN_00c633b0(Dispatcher00c644d0 *links, const Name &first, const Name &second,
                 const AtomicRef0045c470<Object016bdb18> &reference);

/* derived name: a new object to hold links (leaf_00c63220.cpp): the
 * object of 0x50 bytes made and its ring of `capacity` slots rounded up to a
 * power of two allocated, null for a capacity of 0 */
Object016bdb18 *FUN_00c63220(unsigned capacity);

/* derived name: the list of links the pointer at 0x59396d0 holds
 * (Object016acbe8's slot 15 takes its object's links out of it) */
extern Dispatcher00c644d0 *D_59396d0;

/* derived name: every link of the object a reference holds taken out, last
 * first, each as many times as it is counted: the links at +0xd0 of the
 * object at 0x5938c40 read once, after the tests (`mov rsi, [0x5938c40]`
 * after `dec ecx; js`: passed in as an argument, the two loads are sunk
 * there and take each other's registers with the object's), the held object
 * read again for each link (`mov rax, [r12]` at the top of the outer loop,
 * 0x2962e0 and 0xad5e20), the counter signed (`dec ecx; js`) */
inline void unlinkAll(AtomicRef0045c470<Object016bdb18> &reference) /* derived name */
{
    const Object016bdb18 *linked = reference.get();
    if (linked && linked->links.size() != 0) {
        Dispatcher00c644d0 *links = D_5938c40->links;
        for (int i = linked->links.size() - 1; i >= 0; --i) {
            const Link00c63970 &link = reference.get()->links.at(i);
            for (unsigned n = link.count; n != 0; --n)
                FUN_00c63970(links, link.first, link.second, reference);
        }
    }
}

/* derived name: three names posted to the dispatcher at +0xd0 of the object
 * at 0x5938c40, taken by value: the names are copied first, then the
 * dispatcher read, then the message made (0x4a6c0e to 0x4a6c54: the three
 * `lock inc`, the load of 0x5938c40 and +0xd0, the message's operator new;
 * Dispatcher00c644d0::post reads the dispatcher before the copies) */
inline void postMessage(Name a, Name b, Name c) /* derived name */
{
    D_5938c40->links->send(a, b, c);
}

#endif
