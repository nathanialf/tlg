/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object016a88c8.h"

/* derived name: the type the destructor looks for among each node's
 * components (`mov rbx, [0x5945fa0]` at each node) */
extern Type00503fb0 *D_5945fa0;

/* the type name the constructor gives the object */
extern const char D_1570b4e[10]; /* derived name */

/* derived name: FUN_00351be0, the constructor: the root's, the members made
 * empty; in the body the held object a new object of links with room for
 * 64, the name set, the words at +0x2c and +0x28 and both blocks of records
 * cleared and released, the word at +0x90 cleared and the names emptied,
 * then 3 and 0.5, the value at +0x40 and the four words from +0xf0 cleared */
// NONMATCHING: 891 bytes for 883 in a mini with leaf_0139e0d0.cpp and func_00503fb0.cpp (round
// 1406B): every store and call in the base's order; the mini reads the heap index and the flag
// through __tls_get_addr (calls), and with them the names' address at +0x78 is kept in r15 across
// the body (one more saved register, `push r13; push rax`). Next: the module (--module).
Object016a88c8::Object016a88c8(const Name &name) : Object016b9108(name)
{
    held30.set(FUN_00c63220(0x40));
    name24 = Name(D_1570b4e);
    unknown2c = 0;
    unknown28 = 0;
    entries68 = 0;
    entries70 = 0;
    releaseEntries();
    unknown90 = 0;
    names78.removeAll();
    unknownb4 = 3;
    unknownb0 = 0.5f;
    unknown40 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    unknownf0 = 0;
    unknownf8 = 0;
    unknown100 = 0;
    unknown108 = 0;
}

/* derived name: the complete destructor: the blocks of records released,
 * then for each node that has a component of the type at 0x5945fa0 the
 * held object's links taken out (the count read once before the loop,
 * `mov [rbp-0x44], eax`; the index signed, `cdqe`), then the members
 * released, last first, and Object016b9108's body. FUN_00352840 is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
// NONMATCHING: 414 of 424 equal, same size: in the component search the
// found pointer, the components' block and the index take rsi, rcx and rdx
// where the base has rcx, rdx and rsi (the greedy allocator's order over
// three ranges of one loop); the rest equal.
Object016a88c8::~Object016a88c8()
{
    releaseEntries();
    const unsigned count = nodes50.size();
    for (unsigned i = 0; i < count; ++i) {
        if (nodes50.at(i).get()->component(D_5945fa0))
            unlinkAll(held30);
    }
}
